// Copyright (c) 2026 Grimsfrost. All rights reserved. No copying, editing or additions, by people or AI tools, without
// the author's written consent. See AI-POLICY.md.
//
// Play as Ganondorf (2S2H): his sounds, played from Ocarina of Time's banks (GanondorfOotSfx.cpp). His code's sound
// calls come here (gdf_compat.h): his sound ids (gdf_oot_sfx.h) play the Ocarina of Time sound, any other id is
// Majora's Mask's own and passed on.

#include "global.h"
#include "2s2h/Enhancements/Modes/GanondorfOotSfx.h"

// (his header's names, Majora's Mask's sounds for them, and the tables: not its sound function names)
#define GDF_SFX_ROUTE
#define GDF_OOT_SFX_TABLE
#include "overlays/actors/ovl_Player_Gdf/z_player_gdf.h"
#include "overlays/actors/ovl_Player_Gdf/gdf_compat.h"

// His id: base + n, or (asked for every frame) base + n - SFX_FLAG
static s32 GdfSfx_Index(u16 sfxId, s32* continuous) {
    if (((sfxId & 0xF700) != (GDF_OOT_SFX_BASE & 0xF700)) || ((sfxId & 0xFF) >= GDF_OOT_SFX_COUNT)) {
        return -1;
    }
    *continuous = !(sfxId & SFX_FLAG);
    return sfxId & 0xFF;
}

s32 GdfSfx_Route(u16 sfxId, Vec3f* pos, f32 freq, f32 volume) {
    s32 continuous;
    s32 n = GdfSfx_Index(sfxId, &continuous);

    if (n < 0) {
        return false;
    }
    if (!GanondorfOotSfx_Play(gGdfOotSfxIds[n], pos, continuous, freq, volume) && (gGdfOotSfxFallback[n] != 0)) {
        // (no oot.o2r sound: Majora's Mask's stand-in)
        if (pos != NULL) {
            Audio_PlaySfx_AtPos(pos, continuous ? (gGdfOotSfxFallback[n] - SFX_FLAG) : gGdfOotSfxFallback[n]);
        } else {
            Audio_PlaySfx(gGdfOotSfxFallback[n]);
        }
    }
    return true;
}

void GdfSfx_General(u16 sfxId, Vec3f* pos, u8 token, f32* freqScale, f32* volume, s8* reverbAdd) {
    if (!GdfSfx_Route(sfxId, pos, (freqScale != NULL) ? *freqScale : 1.0f, (volume != NULL) ? *volume : 1.0f)) {
        AudioSfx_PlaySfx(sfxId, pos, token, freqScale, volume, reverbAdd);
    }
}

void GdfSfx_AtPos(Vec3f* pos, u16 sfxId) {
    if (!GdfSfx_Route(sfxId, pos, 1.0f, 1.0f)) {
        Audio_PlaySfx_AtPos(pos, sfxId);
    }
}

void GdfSfx_Centered(u16 sfxId) {
    if (!GdfSfx_Route(sfxId, NULL, 1.0f, 1.0f)) {
        Audio_PlaySfx(sfxId);
    }
}

void GdfSfx_StopByPosAndId(Vec3f* pos, u16 sfxId) {
    s32 continuous;
    s32 n = GdfSfx_Index(sfxId, &continuous);

    if (n < 0) {
        AudioSfx_StopByPosAndId(pos, sfxId);
        return;
    }
    GanondorfOotSfx_Stop(gGdfOotSfxIds[n], pos);
    if (gGdfOotSfxFallback[n] != 0) {
        AudioSfx_StopByPosAndId(pos, gGdfOotSfxFallback[n]);
    }
}

// A sound at a place in the world (no actor): where that place is on screen now
void GdfSfx_AtWorldPos(PlayState* play, Vec3f* worldPos, u32 duration, u16 sfxId) {
    static Vec3f sProjected[4];
    static s32 sNext = 0;
    s32 continuous;

    if (GdfSfx_Index(sfxId, &continuous) < 0) {
        SoundSource_PlaySfxAtFixedWorldPos(play, worldPos, duration, sfxId);
        return;
    }
    // (kept for as long as the sound might ask for it: a few slots in turn)
    sNext = (sNext + 1) % ARRAY_COUNT(sProjected);
    SkinMatrix_Vec3fMtxFMultXYZ(&play->viewProjectionMtxF, worldPos, &sProjected[sNext]);
    GdfSfx_Route(sfxId, &sProjected[sNext], 1.0f, 1.0f);
}
