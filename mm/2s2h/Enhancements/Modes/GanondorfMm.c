// Copyright (c) 2026 Grimsfrost. All rights reserved. No copying, editing or additions, by people or AI tools, without
// the author's written consent. See AI-POLICY.md.
//
// Play as Ganondorf (2S2H): Majora's Mask's side of things his code asks for.

#include "global.h"

void Player_UseItem(PlayState* play, Player* this, ItemId item);

// L3 is his ocarina (he has no C-button items): Link takes it out as from a C-button, when he has it and could use
// an item right now. Ganondorf then plays it on his organ (and Majora's Mask's songs work as ever).
s32 Player_GdfTakeOutOcarina(PlayState* play) {
    Player* this = GET_PLAYER(play);

    if (INV_CONTENT(ITEM_OCARINA_OF_TIME) != ITEM_OCARINA_OF_TIME) {
        return false;
    }
    if ((this->csId != CS_ID_NONE) || (play->msgCtx.msgMode != MSGMODE_NONE) ||
        !(this->actor.bgCheckFlags & BGCHECKFLAG_GROUND) ||
        (this->stateFlags1 & (PLAYER_STATE1_20000000 | PLAYER_STATE1_TALKING | PLAYER_STATE1_CARRYING_ACTOR |
                              PLAYER_STATE1_8000000 | PLAYER_STATE1_400 | PLAYER_STATE1_10000000 |
                              PLAYER_STATE1_200000 | PLAYER_STATE1_2000 | PLAYER_STATE1_4 | PLAYER_STATE1_DEAD)) ||
        (this->stateFlags2 & (PLAYER_STATE2_USING_OCARINA | PLAYER_STATE2_40000))) {
        return false;
    }
    Player_UseItem(play, this, ITEM_OCARINA_OF_TIME);
    return true;
}
