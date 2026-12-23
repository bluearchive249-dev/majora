// Copyright (c) 2026 Grimsfrost. All rights reserved. No copying, editing or additions, by people or AI tools, without
// the author's written consent. See AI-POLICY.md.
#ifndef GANONDORF_OOT_SFX_H
#define GANONDORF_OOT_SFX_H

// Play as Ganondorf: his sounds from Ocarina of Time's own sound banks, read from oot.o2r (GanondorfOotSfx.cpp)

#ifdef __cplusplus
#include <functional>
#include <memory>
#include <string>
#include <vector>
extern "C" {
#endif

#include "z64math.h"

// Plays an Ocarina of Time sound effect (its id as in Ocarina of Time) from where `pos` is on screen (a projected
// position; NULL: centered). Continuous: asked for every frame, it plays on until it isn't. False if it can't.
s32 GanondorfOotSfx_Play(u16 ootId, Vec3f* pos, s32 continuous, f32 freq, f32 volume);
void GanondorfOotSfx_Stop(u16 ootId, Vec3f* pos);
s32 GanondorfOotSfx_IsReady(void);
// Once a game frame (continuous sounds no longer asked for stop)
void GanondorfOotSfx_Frame(void);
// Mixes them into the game's audio (stereo, 32 kHz): BenPort.cpp
void GanondorfOotSfx_Mix(s16* buf, u32 frames);

#ifdef __cplusplus
}
bool GanondorfOotSfx_Load(const std::function<std::shared_ptr<std::vector<char>>(const std::string&)>& loadFile);
#endif

#endif
