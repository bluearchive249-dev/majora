// Copyright (c) 2026 Grimsfrost. All rights reserved. No copying, editing or additions, by people or AI tools, without
// the author's written consent. See AI-POLICY.md.
//
// Play as Ganondorf (2S2H): the parts of the Ship of Harkinian mod his code calls into that belong to Ocarina of Time's
// own places and people (the Hero Link fights, Invasion mode, the black horse, the dance), not in Majora's Mask. Here
// they answer that they aren't there.

#include "global.h"

struct EnGanonMant;

// The Hero Link fights (GanondorfHeroLink.cpp)
s32 GdfHero_Is(Actor* actor) {
    return false;
}
void GdfHero_StunGanondorf(PlayState* play) {
}
s32 GdfHero_CapeKept(struct EnGanonMant* cape, PlayState* play) {
    return false;
}
s32 GdfHero_CapePrepare(struct EnGanonMant* cape, PlayState* play) {
    return false;
}

// Invasion mode (online)
s32 GdfInvasion_Role(void) {
    return 0;
}
void GdfInvasion_NetGrabEnd(u32 clientId, s32 thrown, s16 yaw) {
}

// His black horse (Ocarina of Time's En_Horse, changed for him)
s32 EnHorse_GetGanondorfTail(Actor* horse, Vec3f* tail) {
    return false;
}

// The dance (an MMD clip kept on the player's computer) and the song player
void GanondorfDance_Start(void) {
}
s32 GanondorfSongs_IsSongPlaying(void) {
    return false;
}
