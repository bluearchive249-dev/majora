// Copyright (c) 2026 Grimsfrost. All rights reserved. No copying, editing or additions, by people or AI tools, without
// the author's written consent. See AI-POLICY.md.
//
// Play as Ganondorf: his sounds are Ocarina of Time's own.
//
// Majora's Mask's sound banks have other sounds under many of the same names (and some of its stand-ins loop until
// stopped), so every sound his code makes is played from Ocarina of Time's banks instead, read from the player's own
// oot.o2r (nothing of it is in this repository). Ocarina of Time plays a sound effect by running a small script in
// its sound effect sequence (sequence 0): the script picks an instrument from a sound font and plays notes on it.
// This file reads that sequence and the two sound effect fonts when the archive is mounted, and when one of his
// sounds is asked for, it follows the sound's script (its instruments, transpositions and notes, with their
// timing) and plays the notes' samples through a small mixer of its own, placed by where the sound is, like his
// voice (GanondorfVoice.cpp). Vibrato, pitch bends and envelopes aren't followed: the notes play as written.
//
// A sound asked for every frame ("id - SFX_FLAG") plays on while it's asked for and stops soon after it isn't, as
// in the game; any other sound plays once and ends on its own.

#include <algorithm>
#include <cmath>
#include <functional>
#include <cstring>
#include <deque>
#include <map>
#include <memory>
#include <mutex>
#include <string>
#include <vector>
#include <spdlog/spdlog.h>
#include <libultraship/bridge/consolevariablebridge.h>
#include "GanondorfOotSfx.h"
#include "GanondorfTuning.h"

namespace {

#define GDF_SFX_OUTPUT_RATE 32000.0f
#define GDF_SFX_TICKS_PER_SEC 96.0f // the sequence's tempo, 120 beats a minute of 48 ticks
#define GDF_SFX_MAX_PLAYING 16
#define GDF_SFX_MAX_ONESHOT_TICKS 288 // a sound that plays once is cut off after 3 seconds at most

struct SfxSample {
    std::vector<int16_t> pcm;
    uint32_t loopStart = 0;
    uint32_t loopEnd = 0;
    bool loops = false;
};

struct SfxFontSound {
    int sample = -1; // into sSamples
    float tuning = 1.0f;
};

struct SfxInstrument {
    int lo = 0;
    int hi = 127;
    SfxFontSound sounds[3]; // below lo, normal, above hi
};

struct SfxFont {
    std::vector<SfxFontSound> drums;
    std::vector<SfxInstrument> instruments;
    std::vector<SfxFontSound> sfx;
};

struct SfxNote {
    SfxFontSound sound;
    float ratio = 1.0f; // playback rate, times the sample's tuning
    int start = 0;      // ticks
    int length = 0;     // ticks (0: as long as the sample)
    float gain = 1.0f;
    int layer = 0;       // which of the script's layers plays it
    bool tie = false;    // legato: the layer's sounding note goes on at this pitch instead of a new one starting
    int glideTicks = 0;  // portamento: how long it slides there
};

struct SfxPlan {
    std::vector<SfxNote> notes;
    int length = 0; // ticks, the last note's end
};

struct SfxVoice {
    const SfxSample* sample = nullptr;
    double pos = 0.0;
    double step = 1.0;
    int64_t endFrame = -1; // output frame where its note ends (-1: the sample's end)
    float gain = 1.0f;
    float release = 1.0f;
    int layer = 0;
    double targetStep = 0.0; // sliding to this (portamento)
    double stepPerFrame = 0.0;
    float targetGain = 1.0f;
};

struct SfxPlaying {
    uint16_t id = 0;
    const void* source = nullptr; // who's making it (its projected position)
    const SfxPlan* plan = nullptr;
    int64_t frame = 0; // output frames since it started
    size_t nextNote = 0;
    bool continuous = false;
    int framesUnasked = 0; // game frames since a continuous sound was last asked for
    float gainL = 1.0f;
    float gainR = 1.0f;
    float freq = 1.0f;
    std::vector<SfxVoice> voices;
    bool done = false;
};

std::vector<uint8_t> sSeq;
std::deque<SfxSample> sSamples; // (a deque: new samples never move the ones playing)
std::map<std::string, int> sSampleIndex;
SfxFont sFonts[2];
std::map<uint16_t, SfxPlan> sPlans;
std::vector<SfxPlaying> sPlaying;
std::mutex sMutex;
bool sLoaded = false;
std::function<std::shared_ptr<std::vector<char>>(const std::string&)> sLoadFile;

int16_t Clamp16(int32_t v) {
    return (int16_t)((v < -32768) ? -32768 : ((v > 32767) ? 32767 : v));
}

uint32_t ReadU32(const uint8_t* b, size_t at) {
    uint32_t v;
    memcpy(&v, b + at, 4);
    return v;
}

// ---- Samples --------------------------------------------------------------------------------------------------------

// The N64's ADPCM (as in GanondorfVoice.cpp): 9-byte frames of 16 4-bit samples (codec 0) or 5-byte ones of 2-bit
// samples (codec 3), predicted from the two before by the codebook's order-2 predictors
std::vector<int16_t> DecodeAdpcm(const uint8_t* data, uint32_t size, int codec, const std::vector<int16_t>& book,
                                 int order, int npredictors) {
    std::vector<int16_t> out;
    const uint32_t frameSize = (codec == 0) ? 9 : 5;
    int32_t prev1 = 0;
    int32_t prev2 = 0;

    if ((order != 2) || (npredictors <= 0) || (book.size() < (size_t)(npredictors * order * 8))) {
        return out;
    }
    out.reserve((size / frameSize) * 16);
    for (uint32_t f = 0; f + frameSize <= size; f += frameSize) {
        const uint8_t* frame = data + f;
        int32_t scale = 1 << (frame[0] >> 4);
        int pred = frame[0] & 0xF;
        int32_t ins[16];

        if (pred >= npredictors) {
            pred = 0;
        }
        const int16_t* c0 = &book[pred * order * 8];
        const int16_t* c1 = c0 + 8;

        for (int i = 0; i < 16; i++) {
            int32_t v;

            if (codec == 0) {
                v = (frame[1 + i / 2] >> ((i % 2 == 0) ? 4 : 0)) & 0xF;
                if (v >= 8) {
                    v -= 16;
                }
            } else {
                v = (frame[1 + i / 4] >> (6 - 2 * (i % 4))) & 3;
                if (v >= 2) {
                    v -= 4;
                }
            }
            ins[i] = v * scale;
        }
        for (int g = 0; g < 2; g++) {
            int32_t* ix = &ins[g * 8];
            int16_t group[8];

            for (int j = 0; j < 8; j++) {
                int32_t acc = c0[j] * prev2 + c1[j] * prev1;

                for (int k = 0; k < j; k++) {
                    acc += c1[j - k - 1] * ix[k];
                }
                acc += ix[j] << 11;
                group[j] = Clamp16(acc >> 11);
                out.push_back(group[j]);
            }
            prev2 = group[6];
            prev1 = group[7];
        }
    }
    return out;
}

// A sample resource (Ship of Harkinian's version 2): header, codec, medium, flags, data size and data, the loop
// (start, end, count, state) and the codebook
bool ParseSample(const std::vector<char>& file, SfxSample& sample) {
    const uint8_t* b = (const uint8_t*)file.data();
    size_t n = file.size();
    size_t o = 0x40;

    if (n < o + 8) {
        return false;
    }
    int codec = b[o];
    uint32_t size = ReadU32(b, o + 4);
    o += 8;
    if ((codec != 0 && codec != 3) || (o + size > n)) {
        return false;
    }
    const uint8_t* data = b + o;
    o += size;
    if (o + 16 > n) {
        return false;
    }
    uint32_t loopStart = ReadU32(b, o);
    uint32_t loopEnd = ReadU32(b, o + 4);
    int32_t loopCount = (int32_t)ReadU32(b, o + 8);
    o += 12;
    o += 4 + 2 * (size_t)ReadU32(b, o);
    if (o + 12 > n) {
        return false;
    }
    int order = (int32_t)ReadU32(b, o);
    int npredictors = (int32_t)ReadU32(b, o + 4);
    uint32_t bookCount = ReadU32(b, o + 8);
    o += 12;
    if (o + 2 * (size_t)bookCount > n) {
        return false;
    }
    std::vector<int16_t> book(bookCount);
    memcpy(book.data(), b + o, 2 * (size_t)bookCount);

    sample.pcm = DecodeAdpcm(data, size, codec, book, order, npredictors);
    sample.loops = (loopCount != 0) && (loopEnd > loopStart) && (loopEnd <= sample.pcm.size());
    sample.loopStart = loopStart;
    sample.loopEnd = loopEnd;
    return !sample.pcm.empty();
}

// Samples are decoded the first time a sound needs them
int SampleIndex(const std::string& name) {
    auto it = sSampleIndex.find(name);

    if (it != sSampleIndex.end()) {
        return it->second;
    }
    int index = -1;
    auto file = sLoadFile ? sLoadFile("audio/samples/" + name + "_META") : nullptr;
    SfxSample sample;

    if ((file != nullptr) && ParseSample(*file, sample)) {
        index = (int)sSamples.size();
        sSamples.push_back(std::move(sample));
    } else {
        SPDLOG_WARN("Play as Ganondorf: couldn't read the sample {}", name);
    }
    sSampleIndex[name] = index;
    return index;
}

// ---- Sound fonts ----------------------------------------------------------------------------------------------------

struct SfxReader {
    const uint8_t* b;
    size_t n;
    size_t o;
    bool ok = true;

    uint8_t Byte() {
        if (o + 1 > n) {
            ok = false;
            return 0;
        }
        return b[o++];
    }
    uint32_t Word() {
        if (o + 4 > n) {
            ok = false;
            return 0;
        }
        uint32_t v = ReadU32(b, o);
        o += 4;
        return v;
    }
    float Float() {
        uint32_t v = Word();
        float f;
        memcpy(&f, &v, 4);
        return f;
    }
    void Skip(size_t k) {
        if (o + k > n) {
            ok = false;
            return;
        }
        o += k;
    }
};

// A sound: whether there is one, (in instruments, one more byte,) the sample's path and its tuning
SfxFontSound ReadSound(SfxReader& r, bool extra, std::vector<std::string>& names) {
    SfxFontSound s;

    if (r.Byte() == 0) {
        return s;
    }
    if (extra) {
        r.Byte();
    }
    uint32_t len = r.Word();
    if (!r.ok || (r.o + len > r.n) || (len > 512)) {
        r.ok = false;
        return s;
    }
    std::string path((const char*)r.b + r.o, len);
    r.o += len;
    s.tuning = r.Float();
    // "audio/samples/<name>_META"
    if (path.rfind("audio/samples/", 0) == 0) {
        path = path.substr(14);
    }
    if ((path.size() > 5) && (path.compare(path.size() - 5, 5, "_META") == 0)) {
        path.resize(path.size() - 5);
    }
    names.push_back(path);
    s.sample = -2 - (int)(names.size() - 1); // resolved to a sample when first played
    return s;
}

std::vector<std::string> sSoundNames;

bool ParseFont(const std::vector<char>& file, SfxFont& font, size_t drumsAt) {
    SfxReader r{ (const uint8_t*)file.data(), file.size(), 0x4C };
    uint32_t numDrums = r.Word();
    uint32_t numInstruments = r.Word();
    uint32_t numSfx = r.Word();

    if (!r.ok || (numDrums > 128) || (numInstruments > 128) || (numSfx > 1024)) {
        return false;
    }
    r.o = drumsAt;
    if (drumsAt == 0x58) {
        for (uint32_t i = 0; i < numDrums; i++) {
            r.Skip(3); // release rate, pan, loaded
            r.Skip(4 * (size_t)r.Word());
            font.drums.push_back(ReadSound(r, false, sSoundNames));
        }
    }
    for (uint32_t i = 0; (i < numInstruments) && r.ok; i++) {
        SfxInstrument inst;

        r.Byte(); // valid
        r.Byte(); // loaded
        inst.lo = r.Byte();
        inst.hi = r.Byte();
        r.Byte(); // release rate
        r.Skip(4 * (size_t)r.Word());
        for (int k = 0; k < 3; k++) {
            inst.sounds[k] = ReadSound(r, true, sSoundNames);
        }
        font.instruments.push_back(inst);
    }
    for (uint32_t i = 0; (i < numSfx) && r.ok; i++) {
        font.sfx.push_back(ReadSound(r, true, sSoundNames));
    }
    return r.ok && (r.o == r.n);
}

// ---- The sound effect sequence --------------------------------------------------------------------------------------

uint8_t SeqU8(size_t o);
uint16_t SeqU16(size_t o) {
    return (o + 1 < sSeq.size()) ? (uint16_t)((SeqU8(o) << 8) | SeqU8(o + 1)) : 0;
}

// A sound's script writes into itself (a voice line's note: the sound's index less a base, picked by its own little
// program): those bytes, as it writes them, are kept here while its plan is made
std::map<size_t, uint8_t> sPatch;

uint8_t SeqU8(size_t o) {
    auto it = sPatch.find(o);

    if (it != sPatch.end()) {
        return it->second;
    }
    return (o < sSeq.size()) ? sSeq[o] : 0xFF;
}

// Where a sound's own script starts: each bank's channel picks it from tables by the sound's index (seq 0's banks:
// player, item, environment, enemy, system, ocarina, voice)
int32_t ScriptFor(uint16_t id) {
    uint32_t bank = (id >> 12) & 0xF;
    uint32_t index = id & 0x3FF;
    uint32_t hi = index >> 8;
    uint32_t lo = index & 0xFF;
    uint16_t table;

    switch (bank) {
        case 0:
            table = (lo < 0x80) ? 0x00E1 : 0x01E1;
            break;
        case 1:
            return SeqU16(0x0EE3 + 2 * index);
        case 2:
            table = (lo < 0x80) ? 0x16D5 : 0x17D5;
            break;
        case 3:
            if (hi > 1) {
                return -1;
            }
            table = (hi == 0) ? ((lo < 0x80) ? 0x315E : 0x325E) : ((lo < 0x80) ? 0x335E : 0x345E);
            break;
        case 4:
            return SeqU16(0x5729 + 2 * index);
        case 5:
            return SeqU16(0x5EE5 + 2 * index);
        case 6:
            table = (lo < 0x80) ? 0x5FF2 : 0x60F2;
            break;
        default:
            return -1;
    }
    if (hi != 0 && bank != 3) {
        return -1;
    }
    return SeqU16(table + 2 * (lo & 0x7F));
}

// A channel command's length (0: one this reader doesn't follow)
int ChannelCmdLength(size_t o) {
    uint8_t c = SeqU8(o);

    if (c <= 0x0F) return 1; // cdelay
    if ((c >= 0x20) && (c <= 0x2F)) return 3;
    if ((c >= 0x30) && (c <= 0x4F)) return 2;
    if ((c >= 0x50) && (c <= 0x77)) return 1;
    if ((c >= 0x78) && (c <= 0x7B)) return 3; // rldlayer
    if ((c >= 0x80) && (c <= 0x83)) return 1;
    if ((c >= 0x88) && (c <= 0x8B)) return 3; // ldlayer
    if ((c >= 0x90) && (c <= 0x9B)) return 1;
    switch (c) {
        case 0xB0: case 0xB2: case 0xB7: case 0xBC: case 0xC2: case 0xCB: case 0xCE: case 0xCF: case 0xDA:
        case 0xDE: case 0xE7: case 0xEB: case 0xF5: case 0xF9: case 0xFA: case 0xFB: case 0xFC:
            return 3;
        case 0xB1: case 0xB4: case 0xB5: case 0xB6: case 0xC3: case 0xC4: case 0xC5: case 0xE4: case 0xEA:
        case 0xEC: case 0xF0: case 0xF6: case 0xF7: case 0xFE: case 0xFF:
            return 1;
        case 0xB3: case 0xB8: case 0xB9: case 0xBA: case 0xC1: case 0xC6: case 0xC8: case 0xC9: case 0xCA:
        case 0xCC: case 0xCD: case 0xD0: case 0xD1: case 0xD2: case 0xD3: case 0xD4: case 0xD7: case 0xD8:
        case 0xD9: case 0xDB: case 0xDC: case 0xDD: case 0xDF: case 0xE0: case 0xE3: case 0xE5: case 0xE6:
        case 0xE9: case 0xED: case 0xEE: case 0xF1: case 0xF2: case 0xF3: case 0xF4: case 0xF8:
            return 2;
        case 0xBB: case 0xC7: case 0xE1: case 0xE2:
            return 4;
        case 0xBD:
            return 5;
        case 0xE8:
            return 9;
        case 0xFD:
            return (SeqU8(o + 1) & 0x80) ? 3 : 2;
        default:
            return 0;
    }
}

int ReadVar(size_t& o) {
    int v = SeqU8(o++);

    if (v & 0x80) {
        v = ((v & 0x7F) << 8) | SeqU8(o++);
    }
    return v;
}

SfxFontSound SoundFor(int font, int instr, int note) {
    const SfxFont& f = sFonts[(font == 1) ? 1 : 0];

    if (instr == 0x7E) {
        return ((note >= 0) && (note < (int)f.sfx.size())) ? f.sfx[note] : SfxFontSound();
    }
    if (instr == 0x7F) {
        return ((note >= 0) && (note < (int)f.drums.size())) ? f.drums[note] : SfxFontSound();
    }
    if ((instr < 0) || (instr >= (int)f.instruments.size())) {
        return SfxFontSound();
    }
    const SfxInstrument& inst = f.instruments[instr];
    const SfxFontSound* s = &inst.sounds[1];

    if ((note < inst.lo) && (inst.sounds[0].sample != -1)) {
        s = &inst.sounds[0];
    } else if ((note > inst.hi) && (inst.sounds[2].sample != -1)) {
        s = &inst.sounds[2];
    }
    if (s->sample == -1) {
        for (int k = 0; k < 3; k++) {
            if (inst.sounds[k].sample != -1) {
                return inst.sounds[k];
            }
        }
    }
    return *s;
}

// Follows one layer: its instrument and transposition, and its notes with their timing
void ReadLayer(size_t o, int start, int font, int instr, int transpose, bool largeNotes, float chanGain, SfxPlan& plan,
               int layer) {
    bool legato = false;
    bool sounding = false;
    int glide = 0;
    int t = start;
    int delay = 0;
    int velocity = 127;
    int layerTranspose = 0;
    int gate = 0;
    int loopCount = 0;
    size_t loopStart = 0;
    std::vector<size_t> stack;

    for (int steps = 0; (steps < 256) && (plan.notes.size() < 96) && (t - start < GDF_SFX_MAX_ONESHOT_TICKS * 2);
         steps++) {
        uint8_t c = SeqU8(o++);

        if (c <= 0xBF) {
            int pitch = c & 0x3F;

            if (largeNotes) {
                if (c <= 0x3F) {
                    delay = ReadVar(o);
                    velocity = SeqU8(o++);
                    gate = SeqU8(o++);
                } else if (c <= 0x7F) {
                    delay = ReadVar(o);
                    velocity = SeqU8(o++);
                    gate = 0;
                } else {
                    velocity = SeqU8(o++);
                    gate = SeqU8(o++);
                }
            } else if (c <= 0x3F) {
                delay = ReadVar(o);
            }
            int note = pitch + transpose + layerTranspose;
            SfxNote n;

            n.sound = SoundFor(font, instr, note);
            n.ratio = ((instr == 0x7E) || (instr == 0x7F)) ? 1.0f : powf(2.0f, (note - 39) / 12.0f);
            n.start = t;
            n.length = (gate > 0) ? (delay * gate) / 256 : delay;
            n.gain = chanGain * (velocity & 0x7F) / 127.0f;
            n.layer = layer;
            n.tie = legato && sounding;
            n.glideTicks = n.tie ? glide : 0;
            if (n.sound.sample != -1) {
                plan.notes.push_back(n);
                sounding = true;
            }
            t += delay;
            plan.length = std::max(plan.length, t);
            continue;
        }
        switch (c) {
            case 0xC0: // ldelay
                t += ReadVar(o);
                break;
            case 0xC1: // shortvel
                velocity = SeqU8(o++);
                break;
            case 0xC2: // transpose
                layerTranspose = (int8_t)SeqU8(o++);
                break;
            case 0xC3: // shortdelay
                delay = ReadVar(o);
                break;
            case 0xC6: // instr
                instr = SeqU8(o++);
                break;
            case 0xC7: { // portamento: mode, target, time
                uint8_t mode = SeqU8(o);
                o += 2;
                glide = (mode & 0x80) ? SeqU8(o++) : ReadVar(o);
                legato = true; // (its notes slide into each other)
                break;
            }
            case 0xC4: // legato
                legato = true;
                break;
            case 0xC5: // nolegato
                legato = false;
                break;
            case 0xC8: // noportamento
                glide = 0;
                break;
            case 0xC9: case 0xCA: case 0xCD: case 0xCE: case 0xCF:
                o++;
                break;
            case 0xCB: // env
                o += 3;
                break;
            case 0xCC:
                break;
            case 0xF8: // loop
                loopCount = SeqU8(o++);
                loopStart = o;
                break;
            case 0xF7: // loopend
                if (--loopCount > 0) {
                    o = loopStart;
                }
                break;
            case 0xF4: // rjump
                o = o + 1 + (int8_t)SeqU8(o);
                break;
            case 0xFB: // jump
                o = SeqU16(o);
                break;
            case 0xFC: // call
                stack.push_back(o + 2);
                o = SeqU16(o);
                break;
            case 0xF2: case 0xF3: case 0xF5: case 0xF9: case 0xFA:
                // A branch on what the game tells the sound (still asked for, and the like): its notes so far are the
                // sound (one asked for every frame starts over from the top)
                return;
            case 0xFF: // end
                if (stack.empty()) {
                    return;
                }
                o = stack.back();
                stack.pop_back();
                break;
            default:
                if ((c >= 0xD0) && (c <= 0xEF)) {
                    break; // short velocity / gate from the tables
                }
                return; // not followed
        }
    }
}

SfxPlan MakePlan(uint16_t id) {
    SfxPlan plan;
    int32_t script = ScriptFor(id);
    uint32_t bank = (id >> 12) & 0xF;
    int font = (bank == 3) ? 1 : 0;
    int instr = (bank == 6) ? 0x7E : 0;
    int transpose = 0;
    bool largeNotes = true; // (the sound effect scripts write their notes long: pitch, length, velocity; "short" switches it)
    float gain = 1.0f;
    int t = 0;
    std::vector<size_t> stack;

    int q = 0; // the script's working value

    if ((script <= 0) || ((size_t)script >= sSeq.size())) {
        return plan;
    }
    sPatch.clear();
    size_t o = (size_t)script;
    for (int steps = 0; steps < 64; steps++) {
        uint8_t c = SeqU8(o);
        int len = ChannelCmdLength(o);

        if (len == 0) {
            break;
        }
        if (c <= 0x0F) {
            t += c; // cdelay
        } else if ((c >= 0x88) && (c <= 0x8B)) {
            ReadLayer(SeqU16(o + 1), t, font, instr, transpose, largeNotes, gain, plan, c & 3);
        } else if ((c >= 0x78) && (c <= 0x7B)) {
            int16_t rel = (int16_t)SeqU16(o + 1);
            ReadLayer(o + 3 + rel, t, font, instr, transpose, largeNotes, gain, plan, c & 3);
        } else {
            if ((c >= 0x60) && (c <= 0x6F)) {
                q = id & 0xFF; // (the game passes the sound's index in)
            }
            switch (c) {
                case 0xC8: // sub
                    q -= SeqU8(o + 1);
                    break;
                case 0xC9: // and
                    q &= SeqU8(o + 1);
                    break;
                case 0xCC: // ldi
                    q = SeqU8(o + 1);
                    break;
                case 0xC7: // stseq: writes into its own script
                    sPatch[SeqU16(o + 2)] = (uint8_t)(q + SeqU8(o + 1));
                    break;
                case 0xCB: // ldseq
                    q = SeqU8(SeqU16(o + 1));
                    break;
                case 0xC1:
                    instr = SeqU8(o + 1);
                    break;
                case 0xC6:
                    font = SeqU8(o + 1);
                    break;
                case 0xDB:
                    transpose = (int8_t)SeqU8(o + 1);
                    break;
                case 0xC3:
                    largeNotes = false;
                    break;
                case 0xC4:
                    largeNotes = true;
                    break;
                case 0xDF:
                    gain *= SeqU8(o + 1) / 127.0f;
                    break;
                case 0xFE:
                    t += 1;
                    break;
                case 0xFD: {
                    size_t p = o + 1;
                    t += ReadVar(p);
                    break;
                }
                case 0xFB:
                    o = SeqU16(o + 1);
                    continue;
                case 0xFC:
                    stack.push_back(o + 3);
                    o = SeqU16(o + 1);
                    continue;
                case 0xFF:
                    if (stack.empty()) {
                        steps = 1000;
                    } else {
                        o = stack.back();
                        stack.pop_back();
                        continue;
                    }
                    break;
                case 0xEA: case 0xF6:
                    steps = 1000;
                    break;
            }
        }
        o += len;
    }
    sPatch.clear();
    return plan;
}

const SfxPlan* PlanFor(uint16_t id) {
    auto it = sPlans.find(id);

    if (it == sPlans.end()) {
        it = sPlans.emplace(id, MakePlan(id)).first;
        // The samples its notes play
        for (SfxNote& n : it->second.notes) {
            if (n.sound.sample <= -2) {
                n.sound.sample = SampleIndex(sSoundNames[-2 - n.sound.sample]);
            }
        }
    }
    return it->second.notes.empty() ? nullptr : &it->second;
}

void PlaceSound(SfxPlaying& p, const Vec3f* pos, float volume) {
    float gain = volume;
    float pan = 0.0f;

    if (pos != nullptr) {
        float dist = sqrtf(pos->x * pos->x + pos->y * pos->y + pos->z * pos->z);
        gain *= 1.0f - fminf(fmaxf((dist - 300.0f) / 2200.0f, 0.0f), 0.85f);
        pan = fminf(fmaxf(pos->x / fmaxf(fabsf(pos->z), 100.0f), -1.0f), 1.0f) * 0.6f;
    }
    p.gainL = gain * (pan <= 0.0f ? 1.0f : 1.0f - pan);
    p.gainR = gain * (pan >= 0.0f ? 1.0f : 1.0f + pan);
}

} // namespace

bool GanondorfOotSfx_Load(const std::function<std::shared_ptr<std::vector<char>>(const std::string&)>& loadFile) {
    std::lock_guard<std::mutex> lock(sMutex);

    sLoadFile = loadFile;
    sLoaded = false;
    auto seq = loadFile("audio/sequences/000_Sound_Effects");
    auto font0 = loadFile("audio/fonts/00_Sound_Effects_1");
    auto font1 = loadFile("audio/fonts/01_Sound_Effects_2");

    if ((seq == nullptr) || (font0 == nullptr) || (font1 == nullptr) || (seq->size() < 0x44)) {
        SPDLOG_WARN("Play as Ganondorf: oot.o2r has no sound effect sequence or fonts, his sounds stay Majora's Mask's");
        return false;
    }
    uint32_t size = ReadU32((const uint8_t*)seq->data(), 0x40);
    if (0x44 + (size_t)size > seq->size()) {
        return false;
    }
    sSeq.assign((const uint8_t*)seq->data() + 0x44, (const uint8_t*)seq->data() + 0x44 + size);
    sFonts[0] = SfxFont();
    sFonts[1] = SfxFont();
    sSoundNames.clear();
    // (the second font's one drum slot is empty and has no entry: its instruments start right after the header)
    if (!ParseFont(*font0, sFonts[0], 0x58) || !ParseFont(*font1, sFonts[1], 0x68)) {
        SPDLOG_WARN("Play as Ganondorf: couldn't read Ocarina of Time's sound effect fonts");
        return false;
    }
    sPlans.clear();
    sLoaded = true;
    SPDLOG_INFO("Play as Ganondorf: Ocarina of Time's sound effects read from oot.o2r");
    return true;
}

extern "C" s32 GanondorfOotSfx_IsReady(void) {
    return sLoaded;
}

extern "C" s32 GanondorfOotSfx_Play(u16 ootId, Vec3f* pos, s32 continuous, f32 freq, f32 volume) {
    std::lock_guard<std::mutex> lock(sMutex);

    if (!sLoaded) {
        return false;
    }
    ootId |= 0x800; // (Ocarina of Time's ids carry the flag)
    // Asked for again this frame: it plays on
    for (SfxPlaying& p : sPlaying) {
        if (!p.done && (p.id == ootId) && (p.source == pos)) {
            if (continuous) {
                p.continuous = true;
                p.framesUnasked = 0;
                PlaceSound(p, pos, volume * GdfTune("sfx.oot_volume", 1.0f));
                return true;
            }
            if (p.frame < 6400) {
                return true; // (the same sound from the same place again within a fifth of a second: once)
            }
        }
    }
    {
        int same = 0;
        for (const SfxPlaying& p : sPlaying) {
            same += (!p.done && (p.id == ootId)) ? 1 : 0;
        }
        if (same >= 2) {
            return true; // (two of the same sound at once at most: more only piles up into noise)
        }
    }
    const SfxPlan* plan = PlanFor(ootId);
    if (plan == nullptr) {
        return false;
    }
    if (sPlaying.size() >= GDF_SFX_MAX_PLAYING) {
        sPlaying.erase(sPlaying.begin());
    }
    SfxPlaying p;
    p.id = ootId;
    p.source = pos;
    p.plan = plan;
    p.continuous = continuous;
    p.freq = (freq > 0.0f) ? freq : 1.0f;
    PlaceSound(p, pos, volume * GdfTune("sfx.oot_volume", 1.0f));
    sPlaying.push_back(std::move(p));
    return true;
}

extern "C" void GanondorfOotSfx_Stop(u16 ootId, Vec3f* pos) {
    std::lock_guard<std::mutex> lock(sMutex);

    ootId |= 0x800;
    for (SfxPlaying& p : sPlaying) {
        if ((p.id == ootId) && ((pos == nullptr) || (p.source == pos))) {
            p.done = true;
        }
    }
}

// Once a game frame: a continuous sound no longer asked for stops (with a moment's grace)
extern "C" void GanondorfOotSfx_Frame(void) {
    std::lock_guard<std::mutex> lock(sMutex);

    for (SfxPlaying& p : sPlaying) {
        if (p.continuous && (++p.framesUnasked > 2)) {
            p.done = true;
        }
    }
}

// Advances one sound by one output frame; returns its sample (before placing)
static float StepSound(SfxPlaying& p, double framesPerTick) {
    int tick = (int)(p.frame / framesPerTick);

    // Its notes as they come
    while ((p.nextNote < p.plan->notes.size()) && (p.plan->notes[p.nextNote].start <= tick)) {
        const SfxNote& n = p.plan->notes[p.nextNote++];

        if ((n.sound.sample < 0) || (n.sound.sample >= (int)sSamples.size())) {
            continue;
        }
        double step = n.sound.tuning * n.ratio * p.freq;
        int64_t end = (n.length > 0) ? p.frame + (int64_t)(n.length * framesPerTick) : -1;

        // Legato: the layer's note goes on (sliding to the new pitch, portamento), no new one
        if (n.tie) {
            SfxVoice* held = nullptr;
            for (SfxVoice& v : p.voices) {
                if ((v.sample != nullptr) && (v.layer == n.layer) && (v.sample == &sSamples[n.sound.sample])) {
                    held = &v;
                }
            }
            if (held != nullptr) {
                int64_t frames = (int64_t)(n.glideTicks * framesPerTick);
                held->targetStep = step;
                held->stepPerFrame = (frames > 0) ? (step - held->step) / frames : 0.0;
                if (frames <= 0) {
                    held->step = step;
                }
                held->targetGain = n.gain;
                held->endFrame = end;
                held->release = 1.0f;
                continue;
            }
        }
        SfxVoice v;
        v.sample = &sSamples[n.sound.sample];
        v.step = step;
        v.targetStep = step;
        v.gain = n.gain;
        v.targetGain = n.gain;
        v.layer = n.layer;
        v.endFrame = end;
        // (a looping sample with no length of its own: half a second)
        if ((v.endFrame < 0) && v.sample->loops) {
            v.endFrame = p.frame + (int64_t)(GDF_SFX_OUTPUT_RATE / 2);
        }
        p.voices.push_back(v);
    }
    float mix = 0.0f;
    for (SfxVoice& v : p.voices) {
        if (v.sample == nullptr) {
            continue;
        }
        const std::vector<int16_t>& pcm = v.sample->pcm;

        if (v.sample->loops && (v.pos >= v.sample->loopEnd)) {
            v.pos -= (v.sample->loopEnd - v.sample->loopStart);
        }
        size_t a = (size_t)v.pos;
        if (a + 1 >= pcm.size()) {
            v.sample = nullptr;
            continue;
        }
        // Its note over: a short fade (as its envelope's release)
        if ((v.endFrame >= 0) && (p.frame >= v.endFrame)) {
            v.release -= 1.0f / 640.0f;
            if (v.release <= 0.0f) {
                v.sample = nullptr;
                continue;
            }
        }
        // ...and a short fade in, so a note never starts with a click
        float attack = (v.pos < 64.0) ? (float)(v.pos / 64.0) : 1.0f;
        float frac = (float)(v.pos - (double)a);
        mix += (pcm[a] + (pcm[a + 1] - pcm[a]) * frac) * v.gain * v.release * attack;
        v.pos += v.step;
        // (a slide in progress; a tied note's loudness eased in)
        if (v.stepPerFrame != 0.0) {
            v.step += v.stepPerFrame;
            if (((v.stepPerFrame > 0.0) && (v.step >= v.targetStep)) || ((v.stepPerFrame < 0.0) && (v.step <= v.targetStep))) {
                v.step = v.targetStep;
                v.stepPerFrame = 0.0;
            }
        }
        v.gain += (v.targetGain - v.gain) * 0.002f;
    }
    p.frame++;
    return mix;
}

extern "C" void GanondorfOotSfx_Mix(s16* buf, u32 frames) {
    std::lock_guard<std::mutex> lock(sMutex);

    if (!sLoaded || sPlaying.empty()) {
        return;
    }
    // The game's own volume settings apply; his sounds sit under the game's, as its own sound effects do (they're
    // played at full scale here, where the game mixes its many voices at a fraction each)
    float volume = CVarGetFloat("gSettings.Audio.MasterVolume", 1.0f) *
                   CVarGetFloat("gSettings.Audio.SoundEffectsVolume", 1.0f) * 0.3f;
    const double framesPerTick = GDF_SFX_OUTPUT_RATE / GDF_SFX_TICKS_PER_SEC;
    const float limit = 20000.0f;

    for (u32 i = 0; i < frames; i++) {
        float left = 0.0f;
        float right = 0.0f;

        for (SfxPlaying& p : sPlaying) {
            if (p.done) {
                continue;
            }
            float s = StepSound(p, framesPerTick) * volume;
            left += s * p.gainL;
            right += s * p.gainR;
        }
        // Never past full scale: a soft limit on all of his sounds together, then into the game's mix
        left = limit * tanhf(left / limit);
        right = limit * tanhf(right / limit);
        buf[2 * i] = Clamp16(buf[2 * i] + (int32_t)left);
        buf[2 * i + 1] = Clamp16(buf[2 * i + 1] + (int32_t)right);
    }

    for (SfxPlaying& p : sPlaying) {
        if (p.done) {
            continue;
        }
        // Done: its notes all played out. A continuous one starts over while it's asked for; one that plays once is
        // cut off at its longest
        bool sounding = false;
        for (const SfxVoice& v : p.voices) {
            sounding = sounding || (v.sample != nullptr);
        }
        bool notesLeft = p.nextNote < p.plan->notes.size();
        if (!sounding && !notesLeft) {
            if (p.continuous) {
                p.frame = 0;
                p.nextNote = 0;
                p.voices.clear();
            } else {
                p.done = true;
            }
        } else if (!p.continuous && (p.frame > (int64_t)(GDF_SFX_MAX_ONESHOT_TICKS * framesPerTick))) {
            p.done = true;
        }
    }
    for (size_t i = 0; i < sPlaying.size();) {
        if (sPlaying[i].done) {
            sPlaying.erase(sPlaying.begin() + i);
        } else {
            i++;
        }
    }
}
