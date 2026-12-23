// Copyright (c) 2026 Grimsfrost. All rights reserved. No copying, editing or additions, by people or AI tools, without
// the author's written consent. See AI-POLICY.md.
//
// Play as Ganondorf (2S2H): his Ganon form (D-Pad Right), the Ship of Harkinian mod's z_boss_ganon2.c player mode.
// Generated from it by the port's tools: only the player's Ganon is here, not the boss.
#include "z_ganon_gdf.h"
#include "overlays/actors/ovl_Player_Gdf/z_player_gdf.h"
#include "overlays/actors/ovl_Player_Gdf/gdf_compat.h"
#include "oot/objects/object_ganon/object_ganon.h"
#include "assets/objects/gameplay_keep/gameplay_keep.h"
#include <libultraship/bridge/resourcebridge.h>
#include <libultraship/bridge/consolevariablebridge.h>
#include <string.h>

#define Audio_PlayActorSound2 PlayerGdf_PlaySfx
void PlayerGdf_PlaySfx(Actor* actor, u16 sfxId);

#define FLAGS                                                                                 \
    (ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE | ACTOR_FLAG_UPDATE_CULLING_DISABLED | \
     ACTOR_FLAG_DRAW_CULLING_DISABLED)
void BossGanon2_GenShadowTexture(void* shadowTexture, BossGanon2* this, PlayState* play);
void BossGanon2_DrawShadowTexture(void* shadowTexture, BossGanon2* this, PlayState* play);
static void BossGanon2_Player_Init(BossGanon2* this, PlayState* play);

static Vec3f D_80906D60 = { 0.0f, 0.0f, 0.0f };

static ColliderJntSphElementInit sJntSphItemsInit1[] = {
    {
        {
            ELEMTYPE_UNK0,
            { 0xFFCFFFFF, 0x00, 0x10 },
            { 0xFFCFFFFF, 0x00, 0x00 },
            TOUCH_ON | TOUCH_SFX_NORMAL,
            BUMP_ON,
            OCELEM_ON,
        },
        { 0, { { 0, 0, 0 }, 30 }, 100 },
    },
    {
        {
            ELEMTYPE_UNK0,
            { 0xFFCFFFFF, 0x00, 0x10 },
            { 0xFFCFFFFF, 0x00, 0x00 },
            TOUCH_ON | TOUCH_SFX_NORMAL,
            BUMP_ON,
            OCELEM_ON,
        },
        { 1, { { 0, 0, 0 }, 30 }, 100 },
    },
    {
        {
            ELEMTYPE_UNK0,
            { 0xFFCFFFFF, 0x00, 0x10 },
            { 0xFFCFFFFF, 0x00, 0x00 },
            TOUCH_ON | TOUCH_SFX_NORMAL,
            BUMP_ON,
            OCELEM_ON,
        },
        { 2, { { 0, 0, 0 }, 30 }, 100 },
    },
    {
        {
            ELEMTYPE_UNK0,
            { 0xFFCFFFFF, 0x00, 0x10 },
            { 0xFFCFFFFF, 0x00, 0x00 },
            TOUCH_ON | TOUCH_SFX_NORMAL,
            BUMP_ON,
            OCELEM_ON,
        },
        { 3, { { 0, 0, 0 }, 20 }, 100 },
    },
    {
        {
            ELEMTYPE_UNK0,
            { 0xFFCFFFFF, 0x00, 0x10 },
            { 0xFFCFFFFF, 0x00, 0x00 },
            TOUCH_ON | TOUCH_SFX_NORMAL,
            BUMP_ON,
            OCELEM_ON,
        },
        { 4, { { 0, 0, 0 }, 20 }, 100 },
    },
    {
        {
            ELEMTYPE_UNK0,
            { 0xFFCFFFFF, 0x00, 0x10 },
            { 0xFFCFFFFF, 0x00, 0x00 },
            TOUCH_ON | TOUCH_SFX_NORMAL,
            BUMP_ON,
            OCELEM_ON,
        },
        { 5, { { 0, 0, 0 }, 20 }, 100 },
    },
    {
        {
            ELEMTYPE_UNK0,
            { 0xFFCFFFFF, 0x00, 0x10 },
            { 0xFFCFFFFF, 0x00, 0x00 },
            TOUCH_ON | TOUCH_SFX_NORMAL,
            BUMP_ON,
            OCELEM_ON,
        },
        { 6, { { 0, 0, 0 }, 20 }, 100 },
    },
    {
        {
            ELEMTYPE_UNK0,
            { 0xFFCFFFFF, 0x00, 0x10 },
            { 0xFFCFFFFF, 0x00, 0x00 },
            TOUCH_ON | TOUCH_SFX_NORMAL,
            BUMP_ON,
            OCELEM_ON,
        },
        { 7, { { 0, 0, 0 }, 20 }, 100 },
    },
    {
        {
            ELEMTYPE_UNK0,
            { 0xFFCFFFFF, 0x00, 0x10 },
            { 0xFFCFFFFF, 0x00, 0x00 },
            TOUCH_ON | TOUCH_SFX_NORMAL,
            BUMP_ON,
            OCELEM_ON,
        },
        { 8, { { 0, 0, 0 }, 20 }, 100 },
    },
    {
        {
            ELEMTYPE_UNK0,
            { 0xFFCFFFFF, 0x00, 0x10 },
            { 0xFFCFFFFF, 0x00, 0x00 },
            TOUCH_ON | TOUCH_SFX_NORMAL,
            BUMP_ON,
            OCELEM_ON,
        },
        { 9, { { 0, 0, 0 }, 20 }, 100 },
    },
    {
        {
            ELEMTYPE_UNK0,
            { 0xFFCFFFFF, 0x00, 0x10 },
            { 0xFFCFFFFF, 0x00, 0x00 },
            TOUCH_ON | TOUCH_SFX_NORMAL,
            BUMP_ON,
            OCELEM_ON,
        },
        { 10, { { 0, 0, 0 }, 20 }, 100 },
    },
    {
        {
            ELEMTYPE_UNK0,
            { 0xFFCFFFFF, 0x00, 0x10 },
            { 0xFFCFFFFF, 0x00, 0x00 },
            TOUCH_ON | TOUCH_SFX_NORMAL,
            BUMP_ON,
            OCELEM_ON,
        },
        { 11, { { 0, 0, 0 }, 20 }, 100 },
    },
    {
        {
            ELEMTYPE_UNK0,
            { 0xFFCFFFFF, 0x00, 0x10 },
            { 0xFFCFFFFF, 0x00, 0x00 },
            TOUCH_ON | TOUCH_SFX_NORMAL,
            BUMP_ON,
            OCELEM_ON,
        },
        { 12, { { 0, 0, 0 }, 20 }, 100 },
    },
    {
        {
            ELEMTYPE_UNK0,
            { 0xFFCFFFFF, 0x00, 0x10 },
            { 0xFFCFFFFF, 0x00, 0x00 },
            TOUCH_ON | TOUCH_SFX_NORMAL,
            BUMP_ON,
            OCELEM_ON,
        },
        { 13, { { 0, 0, 0 }, 20 }, 100 },
    },
    {
        {
            ELEMTYPE_UNK0,
            { 0xFFCFFFFF, 0x00, 0x10 },
            { 0xFFCFFFFF, 0x00, 0x00 },
            TOUCH_ON | TOUCH_SFX_NORMAL,
            BUMP_ON,
            OCELEM_ON,
        },
        { 14, { { 0, 0, 0 }, 20 }, 100 },
    },
    {
        {
            ELEMTYPE_UNK0,
            { 0xFFCFFFFF, 0x00, 0x00 },
            { 0xFFCFFFFF, 0x00, 0x00 },
            TOUCH_ON | TOUCH_SFX_NORMAL,
            BUMP_ON,
            OCELEM_ON,
        },
        { 15, { { 0, 0, 0 }, 30 }, 100 },
    },
};

static ColliderJntSphInit sJntSphInit1 = {
    {
        COLTYPE_METAL,
        AT_ON | AT_TYPE_ENEMY,
        AC_ON | AC_TYPE_PLAYER,
        OC1_ON | OC1_TYPE_PLAYER,
        OC2_FIRST_ONLY | OC2_TYPE_1,
        COLSHAPE_JNTSPH,
    },
    ARRAY_COUNT(sJntSphItemsInit1),
    sJntSphItemsInit1,
};

static s16 D_80907074[] = { 0, 1, 2, 2, 1, 0 };

static s16 D_80907080 = 0;

static u8 D_80907084[] = { 0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20 };

static u8 D_80907090[] = { 1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 21 };

static s8 D_8090709C[] = {
    0xFF, 0xFF, 0x01, 0xFF, 0x03, 0x04, 0xFF, 0xFF, 0x05, 0xFF, 0x06, 0x07, 0xFF, 0xFF, 0x08, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0x00, 0xFF, 0xFF, 0x02, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0xFF, 0xFF, 0xFF, 0x0F, 0xFF, 0x00,
};

static s8 D_809070CC[] = {
    0xFF, 0xFF, 0x01, 0xFF, 0x03, 0x04, 0xFF, 0xFF, 0x05, 0xFF, 0x06, 0x07, 0xFF, 0xFF, 0x08, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0x00, 0xFF, 0xFF, 0x02, 0x0C, 0x0D, 0x0E, 0x09, 0x0A, 0x0B, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00,
};

static Vec3f D_809070FC = { 0.0f, 0.0f, 5000.0f };

static Vec3f D_80907108 = { 0.0f, 2000.0f, 0.0f };

static Vec3f D_80907114 = { 0.0f, 2000.0f, 0.0f };

static Vec3f D_80907120 = { 0.0f, 0.0f, 17000.0f };

static Vec3f D_8090712C = { 0.0f, 0.0f, 3000.0f };

static Vec3f D_80907138 = { 0.0f, 0.0f, 0.0f };

static s8 D_80907144[] = {
    0xFF, 0xFF, 0x01, 0xFF, 0x03, 0x04, 0x05, 0xFF, 0x06, 0x07, 0x08, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0x02, 0x0C, 0x0D, 0x0E, 0x09, 0x0A, 0x0B, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00,
};

static Vec3f D_80907164 = { 800.0f, 420.0f, 100.0f };

static void* sEyeTextures[] = {
    gGanonEyeOpenTex,
    gGanonEyeHalfTex,
    gGanonEyeClosedTex,
};

static Vec3f D_8090717C = { 0.0f, -2000.0f, 0.0f };

static s16 D_80907188[] = { 1, 2, 3, 3, 2, 1 };

static s16 D_80907194[] = { 2, 3, 4, 4, 4, 3, 2 };

static s16 D_809071A4[] = { 2, 3, 4, 4, 4, 4, 3, 2 };

static s16 D_809071B4[] = { 2, 4, 5, 5, 6, 6, 6, 6, 5, 5, 4, 2 };

static s16 D_809071CC[] = { 1, -1, 1, 1, 3, 4, 1, 6, 7, 2, 9, 10, 2, 12, 13 };

static u8 D_809071EC[] = { 3, 2, 2, 1, 3, 3, 1, 3, 3, 1, 0, 3, 1, 0, 3 };

static Vec3f D_809105D8[4];

static Vec3f D_80910608[4];

static s8 D_80910638;

#define BOSS_GANON2_SHIP_SAVESTATE_FIELDS(F) \
    F(D_8090EB20)                            \
    F(D_80910638)                            \
    F(sZelda)                                \
    F(D_8090EB30)                            \
    F(sSeed1)                                \
    F(sSeed2)                                \
    F(sSeed3)                                \
    F(D_809105D8)                            \
    F(D_80910608)                            \
    F(sEffects)

void func_808FD080(s32 idx, ColliderJntSph* collider, Vec3f* arg2) {
    collider->elements[idx].dim.worldSphere.center.x = arg2->x;
    collider->elements[idx].dim.worldSphere.center.y = arg2->y;
    collider->elements[idx].dim.worldSphere.center.z = arg2->z;

    collider->elements[idx].dim.worldSphere.radius =
        collider->elements[idx].dim.modelSphere.radius * collider->elements[idx].dim.scale;
}
static void BossGanon2_Player_Forget(BossGanon2* this);

void func_808FD4D4(BossGanon2* this, PlayState* play, s16 arg2, s16 arg3) {
    if ((arg2 == 0) || (arg2 == 1)) {
        Actor_SpawnFloorDustRing(play, &this->actor, &this->unk_1D0, 25.0f, arg3, 8.0f, 500, 10, true);
    }

    if ((arg2 == 0) || (arg2 == 2)) {
        Actor_SpawnFloorDustRing(play, &this->actor, &this->unk_1DC, 25.0f, arg3, 8.0f, 500, 10, true);
    }

    Audio_PlayActorSound2(&this->actor, NA_SE_EN_MGANON_WALK);
    Actor_RequestQuakeAndRumble(&this->actor, play, 2, 0xA);
}

// SoH: "Play as Ganondorf": the kick that ends the fight (z_boss_ganon.c), his foot meeting Ganon on its frame 13
#define GDF_FINISHER_IMPACT 13
#define GDF_FINISHER_SIDE_SHOT 14 // frames of the side shot after the kick, before the look straight up

void func_809034E4(Vec3f* arg0, Vec3f* arg1) {
    Vtx* vtx;
    Vec3f sp2D0;
    s16 temp_s1;
    s16 temp_a1;
    s16 sp2CA;
    s16 sp2C8;
    s16 i;
    u8 phi_s2;
    u8 temp_s4;
    u8 temp_s4_2;
    f32 temp_f12;
    Vec3f temp_f20;
    Vec3f temp_f2;
    Vec3f temp_f22;
    f32 sp294;
    f32 phi_f30;
    f32 temp_f28;
    f32 temp_f26;
    s32 pad[3];
    Vec3f sp18C[20];
    Vec3f sp9C[20];

    for (i = 0; i < 20; i++) {
        sp18C[i] = *arg0;
        sp9C[i] = *arg1;
    }

    temp_s4 = 0;

    D_809105D8[3] = D_809105D8[2];
    D_809105D8[2] = D_809105D8[1];
    D_809105D8[1] = D_809105D8[0];
    D_809105D8[0] = *arg0;

    sp2D0 = D_809105D8[0];

    temp_f20.x = D_809105D8[1].x - sp2D0.x;
    temp_f20.y = D_809105D8[1].y - sp2D0.y;
    temp_f20.z = D_809105D8[1].z - sp2D0.z;

    sp2CA = Math_Atan2S(temp_f20.z, temp_f20.x);
    sp2C8 = Math_Atan2S(sqrtf(SQXZ(temp_f20)), temp_f20.y);

    temp_f2.x = D_809105D8[2].x - D_809105D8[1].x;
    temp_f2.y = D_809105D8[2].y - D_809105D8[1].y;
    temp_f2.z = D_809105D8[2].z - D_809105D8[1].z;

    temp_f22.x = D_809105D8[3].x - D_809105D8[2].x;
    temp_f22.y = D_809105D8[3].y - D_809105D8[2].y;
    temp_f22.z = D_809105D8[3].z - D_809105D8[2].z;

    temp_f12 = sqrtf(SQXYZ(temp_f20)) + sqrtf(SQXYZ(temp_f2)) + sqrtf(SQXYZ(temp_f22));
    if (temp_f12 <= 1.0f) {
        temp_f12 = 1.0f;
    }

    temp_f28 = temp_f12 * 0.083f;
    phi_f30 = sqrtf(SQXYZ(temp_f20)) / 2.0f;
    sp294 = sqrtf(SQXYZ(temp_f2)) / 2.0f;

    phi_s2 = 1;

    while (true) {
        temp_f20.x = D_809105D8[phi_s2].x - sp2D0.x;
        temp_f20.y = D_809105D8[phi_s2].y - sp2D0.y;
        temp_f20.z = D_809105D8[phi_s2].z - sp2D0.z;

        temp_s1 = Math_Atan2S(temp_f20.z, temp_f20.x);
        temp_a1 = Math_Atan2S(sqrtf(SQXZ(temp_f20)), temp_f20.y);

        Math_ApproachS(&sp2C8, temp_a1, 1, 0x1000);
        Math_ApproachS(&sp2CA, temp_s1, 1, 0x1000);

        temp_f26 = temp_f28 * Math_CosS(sp2C8);

        sp18C[temp_s4] = sp2D0;

        sp2D0.x += temp_f26 * Math_SinS(sp2CA);
        sp2D0.y += temp_f28 * Math_SinS(sp2C8);
        sp2D0.z += temp_f26 * Math_CosS(sp2CA);

        temp_f20.x = D_809105D8[phi_s2].x - sp2D0.x;
        temp_f20.y = D_809105D8[phi_s2].y - sp2D0.y;
        temp_f20.z = D_809105D8[phi_s2].z - sp2D0.z;

        if (phi_s2 < 3) {
            if (sqrtf(SQXYZ(temp_f20)) <= phi_f30) {
                phi_f30 = sp294;
                phi_s2++;
            }
        } else {
            if (sqrtf(SQXYZ(temp_f20)) <= (temp_f28 + 1.0f)) {
                phi_s2++;
            }
        }

        temp_s4++;

        if ((temp_s4 >= 20) || (phi_s2 >= 4)) {
            break;
        }
    }

    temp_s4_2 = 0;

    D_80910608[3] = D_80910608[2];
    D_80910608[2] = D_80910608[1];
    D_80910608[1] = D_80910608[0];
    D_80910608[0] = *arg1;

    sp2D0 = D_80910608[0];

    temp_f20.x = D_80910608[1].x - sp2D0.x;
    temp_f20.y = D_80910608[1].y - sp2D0.y;
    temp_f20.z = D_80910608[1].z - sp2D0.z;

    sp2CA = Math_Atan2S(temp_f20.z, temp_f20.x);
    sp2C8 = Math_Atan2S(sqrtf(SQXZ(temp_f20)), temp_f20.y);

    temp_f2.x = D_80910608[2].x - D_80910608[1].x;
    temp_f2.y = D_80910608[2].y - D_80910608[1].y;
    temp_f2.z = D_80910608[2].z - D_80910608[1].z;

    temp_f22.x = D_80910608[3].x - D_80910608[2].x;
    temp_f22.y = D_80910608[3].y - D_80910608[2].y;
    temp_f22.z = D_80910608[3].z - D_80910608[2].z;

    temp_f12 = sqrtf(SQXYZ(temp_f20)) + sqrtf(SQXYZ(temp_f2)) + sqrtf(SQXYZ(temp_f22));
    if (temp_f12 <= 1.0f) {
        temp_f12 = 1.0f;
    }

    temp_f28 = temp_f12 * 0.083f;
    phi_f30 = sqrtf(SQXYZ(temp_f20)) / 2.0f;
    sp294 = sqrtf(SQXYZ(temp_f2)) / 2.0f;

    phi_s2 = 1;

    while (true) {
        temp_f20.x = D_80910608[phi_s2].x - sp2D0.x;
        temp_f20.y = D_80910608[phi_s2].y - sp2D0.y;
        temp_f20.z = D_80910608[phi_s2].z - sp2D0.z;

        temp_s1 = Math_Atan2S(temp_f20.z, temp_f20.x);
        temp_a1 = Math_Atan2S(sqrtf(SQXZ(temp_f20)), temp_f20.y);

        Math_ApproachS(&sp2C8, temp_a1, 1, 0x1000);
        Math_ApproachS(&sp2CA, temp_s1, 1, 0x1000);

        temp_f26 = temp_f28 * Math_CosS(sp2C8);

        sp9C[temp_s4_2] = sp2D0;

        sp2D0.x += temp_f26 * Math_SinS(sp2CA);
        sp2D0.y += temp_f28 * Math_SinS(sp2C8);
        sp2D0.z += temp_f26 * Math_CosS(sp2CA);

        temp_f20.x = D_80910608[phi_s2].x - sp2D0.x;
        temp_f20.y = D_80910608[phi_s2].y - sp2D0.y;
        temp_f20.z = D_80910608[phi_s2].z - sp2D0.z;

        if (phi_s2 < 3) {
            if (sqrtf(SQXYZ(temp_f20)) <= phi_f30) {
                phi_f30 = sp294;
                phi_s2++;
            }
        } else {
            if (sqrtf(SQXYZ(temp_f20)) <= (temp_f28 + 1.0f)) {
                phi_s2++;
            }
        }

        temp_s4_2++;

        if ((temp_s4_2 >= 20) || (phi_s2 >= 4)) {
            break;
        }
    }

    vtx = ResourceMgr_LoadVtxByName(SEGMENTED_TO_VIRTUAL(gGanonSwordTrailVtx));
    for (i = 0; i < 11; i++) {
        if ((temp_s4 - i) > 0) {
            vtx[D_80907084[i]].n.ob[0] = sp18C[temp_s4 - i - 1].x;
            vtx[D_80907084[i]].n.ob[1] = sp18C[temp_s4 - i - 1].y;
            vtx[D_80907084[i]].n.ob[2] = sp18C[temp_s4 - i - 1].z;
        }
        if ((temp_s4_2 - i) > 0) {
            vtx[D_80907090[i]].n.ob[0] = sp9C[temp_s4_2 - i - 1].x;
            vtx[D_80907090[i]].n.ob[1] = sp9C[temp_s4_2 - i - 1].y;
            vtx[D_80907090[i]].n.ob[2] = sp9C[temp_s4_2 - i - 1].z;
        }
    }
}

void func_80903F38(BossGanon2* this, PlayState* play) {
    OPEN_DISPS(play->state.gfxCtx);

    if (this->unk_312 != 0) {
        func_809034E4(&this->unk_200, &this->unk_20C);
        D_80907080 = 0xFF;
    }

    if (D_80910638 >= 4) {
        gSPSegment(POLY_XLU_DISP++, 0x08,
                   Gfx_TwoTexScrollEx(play->state.gfxCtx, 0, 0, 0, 32, 32, 1, play->gameplayFrames * 18, 0, 32, 32, 0,
                                      0, 18, 0));
        gDPPipeSync(POLY_XLU_DISP++);
        gDPSetPrimColor(POLY_XLU_DISP++, 0, 0, 255, 255, 255, D_80907080);
        Matrix_Translate(0.0f, 0.0f, 0.0f, MTXMODE_NEW);
        gSPMatrix(POLY_XLU_DISP++, MATRIX_NEWMTX(play->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPDisplayList(POLY_XLU_DISP++, gGanonSwordTrailDL);
    }

    CLOSE_DISPS(play->state.gfxCtx);
}

// SoH: "Play as Ganondorf", Ganon's sword throw (C-Right): one of his two great swords flung spinning at his target
// (or straight ahead), and back to his hand, as Ganondorf throws his trident. Its limb: 7 his left, 13 his right
static s8 sGanonThrown = -1; // the sword's limb while it's out, -1 none
static Vec3f sGanonSwordPos;
static Vec3f sGanonSwordVel;
static s16 sGanonSwordSpin = 0;
static u8 sGanonSwordBack = false;
static s16 sGanonSwordTimer = 0;
static f32 sGanonSwordTravel = 0.0f;
static Actor* sGanonSwordTarget = NULL;
static Vec3f sGanonHand[2];     // where each sword's grip is as he's drawn (7, 13)
static Gfx* sGanonSwordDL[2];   // and its model
static u8 sGanonHandSeen = false;

s32 BossGanon2_OverrideLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3f* pos, Vec3s* rot, void* thisx) {
    s32 pad;
    BossGanon2* this = (BossGanon2*)thisx;

    OPEN_DISPS(play->state.gfxCtx);

    if (limbIndex == 15) {
        rot->y += this->unk_31A;
        rot->z += this->unk_31C;
    }

    if (limbIndex >= 42) {
        rot->x += this->unk_2F4[limbIndex] + this->unk_346;
        rot->y += this->unk_2FE[limbIndex];

        if (this->unk_342 & 1) {
            gDPSetEnvColor(POLY_OPA_DISP++, 255, 0, 0, 255);
        } else {
            gDPSetEnvColor(POLY_OPA_DISP++, (s16)this->unk_1B0, (s16)this->unk_1B0, (s16)(*this).unk_1B0, 255);
        }
    }

    if ((limbIndex == 7) || (limbIndex == 13) || (limbIndex == 33) || (limbIndex == 34)) {
        *dList = NULL;
    }

    CLOSE_DISPS(play->state.gfxCtx);
    return 0;
}

void BossGanon2_PostLimbDraw(PlayState* play, s32 limbIndex, Gfx** dList, Vec3s* rot, void* thisx) {
    s8 pad;
    s8 temp_v0;
    BossGanon2* this = (BossGanon2*)thisx;
    Vec3f sp4C;

    OPEN_DISPS(play->state.gfxCtx);

    D_80907120.z = 17000.0f;
    D_8090712C.z = 3000.0f;

    if (D_809070CC[limbIndex] >= 0) {
        Matrix_MultVec3f(&D_80906D60, &this->unk_234[D_809070CC[limbIndex]]);
    }

    if (limbIndex == 15) {
        Matrix_MultVec3f(&D_80906D60, &this->unk_1B8);
    } else if (limbIndex == 3) {
        Matrix_MultVec3f(&D_80907108, &this->unk_1F4);
    } else if (limbIndex == 9) {
        Matrix_MultVec3f(&D_80907114, &this->unk_1E8);
    } else if (limbIndex == 38) {
        Matrix_MultVec3f(&D_80906D60, &this->unk_1DC);
    } else if (limbIndex == 41) {
        Matrix_MultVec3f(&D_80906D60, &this->unk_1D0);
    } else if (limbIndex == 45) {
        Matrix_MultVec3f(&D_80907138, &this->unk_1C4);
    }

    temp_v0 = D_8090709C[limbIndex];
    if (temp_v0 >= 0) {
        Matrix_MultVec3f(&D_80906D60, &sp4C);
        func_808FD080(temp_v0, &this->unk_424, &sp4C);
    }

    if ((limbIndex == 7) || (limbIndex == 13)) {
        s32 k = (limbIndex == 7) ? 0 : 1;

        if (this->actor.params == GANON2_PARAMS_PLAYER) {
            // (the player's Ganon: where each grip is and its sword's model, for the throw; the thrown one not drawn
            // in his hand)
            Matrix_MultVec3f(&D_80906D60, &sGanonHand[k]);
            sGanonSwordDL[k] = *dList;
            sGanonHandSeen = true;
        }
        if ((this->actor.params != GANON2_PARAMS_PLAYER) || (sGanonThrown != limbIndex)) {
            Matrix_Push();
            Matrix_Scale(this->unk_224, this->unk_224, this->unk_224, MTXMODE_APPLY);
            gSPMatrix(POLY_OPA_DISP++, MATRIX_NEWMTX(play->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gSPDisplayList(POLY_OPA_DISP++, *dList);
            Matrix_Pop();
        }
    } else if ((limbIndex == 33) || (limbIndex == 34)) {
        Matrix_Push();
        Matrix_Scale(this->unk_228, this->unk_228, this->unk_228, MTXMODE_APPLY);
        gSPMatrix(POLY_OPA_DISP++, MATRIX_NEWMTX(play->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPDisplayList(POLY_OPA_DISP++, *dList);
        Matrix_Pop();
    }

    if (*dList != NULL) {
        if ((limbIndex == 7) && (this->unk_312 == 1)) {
            Matrix_MultVec3f(&D_809070FC, &this->unk_218);
            func_808FD080(0, &this->unk_444, &this->unk_218);
            Matrix_MultVec3f(&D_80907120, &this->unk_200);
            Matrix_MultVec3f(&D_8090712C, &this->unk_20C);
        } else if ((limbIndex == 13) && (this->unk_312 == 2)) {
            Matrix_MultVec3f(&D_809070FC, &this->unk_218);
            func_808FD080(1, &this->unk_444, &this->unk_218);
            Matrix_MultVec3f(&D_80907120, &this->unk_200);
            Matrix_MultVec3f(&D_8090712C, &this->unk_20C);
        }
    }

    CLOSE_DISPS(play->state.gfxCtx);
}

void func_80904D88(BossGanon2* this, PlayState* play) {
    s32 pad;
    s16 i;

    OPEN_DISPS(play->state.gfxCtx);

    if (this->unk_30C > 0.0f) {
        Gfx_SetupDL_25Xlu(play->state.gfxCtx);
        if (this->unk_380 > 0.0f) {
            gDPSetPrimColor(POLY_XLU_DISP++, 0, 0, 255, 255, 170, 255);
            gDPSetEnvColor(POLY_XLU_DISP++, 255, 200, 0, 0);
        } else {
            gDPSetPrimColor(POLY_XLU_DISP++, 0, 0, 255, 255, 255, 255);
            gDPSetEnvColor(POLY_XLU_DISP++, 100, 255, 255, 0);
        }
        gSPDisplayList(POLY_XLU_DISP++, gGanonLightOrbMaterialDL);

        for (i = 0; i < 15; i++) {
            FrameInterpolation_RecordOpenChild("Ganon 80904D88", i);

            Matrix_Translate(this->unk_234[i].x, this->unk_234[i].y, this->unk_234[i].z, MTXMODE_NEW);
            Matrix_ReplaceRotation(&play->billboardMtxF);
            Matrix_Scale(this->unk_30C, this->unk_30C, this->unk_30C, MTXMODE_APPLY);
            Matrix_RotateZ(Rand_CenteredFloat(M_PI), MTXMODE_APPLY);
            gSPMatrix(POLY_XLU_DISP++, MATRIX_NEWMTX(play->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gSPDisplayList(POLY_XLU_DISP++, gGanonLightOrbModelDL);

            FrameInterpolation_RecordCloseChild();
        }
    }

    CLOSE_DISPS(play->state.gfxCtx);
}

void BossGanon2_PostLimbDraw2(PlayState* play, s32 limbIndex, Gfx** dList, Vec3s* rot, void* thisx) {
    s8 temp_v1 = D_80907144[limbIndex];
    BossGanon2* this = (BossGanon2*)thisx;

    if (temp_v1 >= 0) {
        Matrix_MultVec3f(&D_80906D60, &this->unk_234[temp_v1]);
    }
    if (limbIndex == 11) {
        OPEN_DISPS(play->state.gfxCtx);

        gSPMatrix(POLY_XLU_DISP++, MATRIX_NEWMTX(play->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPDisplayList(POLY_XLU_DISP++, SEGMENTED_TO_VIRTUAL(gGanondorfEyesDL));

        CLOSE_DISPS(play->state.gfxCtx);
    } else if (limbIndex == 10) {
        Matrix_MultVec3f(&D_80907164, &this->unk_1B8);
    }
}

void func_80906538(BossGanon2* this, u8* shadowTexture, f32 arg2) {
    s16 temp_t0;
    s16 temp_v0;
    s16 temp_a3;
    s16 phi_v1;
    s16 phi_a1;
    s16 i;
    f32 lerpx;
    s16 j;
    f32 lerpy;
    f32 lerpz;
    Vec3f sp70;
    Vec3f sp64;

    for (i = 0; i < 15; i++) {
        if ((arg2 == 0.0f) || ((j = D_809071CC[i]) >= 0)) {
            if (arg2 > 0.0f) {
                lerpx = this->unk_234[i].x + (this->unk_234[j].x - this->unk_234[i].x) * arg2;
                lerpy = this->unk_234[i].y + (this->unk_234[j].y - this->unk_234[i].y) * arg2;
                lerpz = this->unk_234[i].z + (this->unk_234[j].z - this->unk_234[i].z) * arg2;

                sp70.x = lerpx - this->actor.world.pos.x;
                sp70.y = lerpy - this->actor.world.pos.y + 76.0f + 30.0f + 30.0f + 100.0f;
                sp70.z = lerpz - this->actor.world.pos.z;
            } else {
                sp70.x = this->unk_234[i].x - this->actor.world.pos.x;
                sp70.y = this->unk_234[i].y - this->actor.world.pos.y + 76.0f + 30.0f + 30.0f + 100.0f;
                sp70.z = this->unk_234[i].z - this->actor.world.pos.z;
            }

            Matrix_MultVec3f(&sp70, &sp64);
            sp64.x *= 0.2f;
            sp64.y *= 0.2f;
            temp_a3 = sp64.x + 32.0f;
            temp_t0 = (s16)sp64.y * 64;

            if (D_809071EC[i] == 2) {
                for (j = 0, phi_a1 = -0x180; j < 12; j++, phi_a1 += 0x40) {
                    for (phi_v1 = -D_809071B4[j]; phi_v1 < D_809071B4[j]; phi_v1++) {
                        temp_v0 = temp_a3 + phi_v1 + temp_t0 + phi_a1;
                        if ((temp_v0 >= 0) && (temp_v0 < 0x1000)) {
                            shadowTexture[temp_v0] = 0xFF;
                        }
                    }
                }
            } else if (D_809071EC[i] == 1) {
                for (j = 0, phi_a1 = -0x100; j < 8; j++, phi_a1 += 0x40) {
                    for (phi_v1 = -D_809071A4[j]; phi_v1 < D_809071A4[j]; phi_v1++) {
                        temp_v0 = temp_a3 + phi_v1 + temp_t0 + phi_a1;
                        if ((temp_v0 >= 0) && (temp_v0 < 0x1000)) {
                            shadowTexture[temp_v0] = 0xFF;
                        }
                    }
                }
            } else if (D_809071EC[i] == 0) {
                for (j = 0, phi_a1 = -0xC0; j < 7; j++, phi_a1 += 0x40) {
                    for (phi_v1 = -D_80907194[j]; phi_v1 < D_80907194[j] - 1; phi_v1++) {
                        temp_v0 = temp_a3 + phi_v1 + temp_t0 + phi_a1;
                        if ((temp_v0 >= 0) && (temp_v0 < 0x1000)) {
                            shadowTexture[temp_v0] = 0xFF;
                        }
                    }
                }
            } else {
                for (j = 0, phi_a1 = -0x80; j < 6; j++, phi_a1 += 0x40) {
                    for (phi_v1 = -D_80907188[j]; phi_v1 < D_80907188[j] - 1; phi_v1++) {
                        temp_v0 = temp_a3 + phi_v1 + temp_t0 + phi_a1;
                        if ((temp_v0 >= 0) && (temp_v0 < 0x1000)) {
                            shadowTexture[temp_v0] = 0xFF;
                        }
                    }
                }
            }
        }
    }
}

void BossGanon2_GenShadowTexture(void* shadowTexture, BossGanon2* this, PlayState* play) {
    s16 i;
    u32* p = shadowTexture;

    for (i = 0; i < 1024; i++, p++) {
        *p = 0;
    }

    Matrix_RotateX(1.0f, MTXMODE_NEW);

    for (i = 0; i < 6; i++) {
        func_80906538(this, shadowTexture, i / 5.0f);
    }
}

void BossGanon2_DrawShadowTexture(void* shadowTexture, BossGanon2* this, PlayState* play) {
    s32 pad;
    GraphicsContext* gfxCtx = play->state.gfxCtx;
    s16 alpha;

    OPEN_DISPS(gfxCtx);

    Gfx_SetupDL_25Opa(play->state.gfxCtx);

    if (false) {
        alpha = (s16)(0.0f * 180.0f) + 30;
    } else {
        alpha = 120;
    }

    gDPSetPrimColor(POLY_OPA_DISP++, 0, 0, 0, 0, 0, alpha);
    gDPSetEnvColor(POLY_OPA_DISP++, 0, 0, 0, 0);
    Matrix_Translate(this->actor.world.pos.x, this->actor.floorHeight, this->actor.world.pos.z - 20.0f, MTXMODE_NEW);
    Matrix_Scale(1.65f, 1.0f, 1.65f, MTXMODE_APPLY);
    gSPMatrix(POLY_OPA_DISP++, MATRIX_NEWMTX(play->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gSPDisplayList(POLY_OPA_DISP++, gGanonShadowMaterialDL);
    gDPLoadTextureBlock(POLY_OPA_DISP++, shadowTexture, G_IM_FMT_I, G_IM_SIZ_8b, 64, 64, 0, G_TX_NOMIRROR | G_TX_CLAMP,
                        G_TX_NOMIRROR | G_TX_CLAMP, 6, 6, G_TX_NOLOD, G_TX_NOLOD);
    gSPDisplayList(POLY_OPA_DISP++, gGanonShadowModelDL);

    CLOSE_DISPS(gfxCtx);
}

// ================================================================================================
// SoH: "Play as Ganondorf", Ganon form (params GANON2_PARAMS_PLAYER)
//
// D-Pad Right while playing as Ganondorf transforms him into Ganon, D-Pad Right again turns him back. Like the
// player-controlled Ganondorf, Ganon follows Link, who stays invisible underneath and keeps doing the walking,
// collision and loading zones. The glue with Link is in soh/Enhancements/ExtraModes/PlayAsGanondorf.cpp.
//
//  - B: sword swing, B again during it for the other sword. R + B: stomp shockwave. Z: charge.
//    C-Left / C-Down / C-Right: swing / stomp / charge. Hold R: guard (blocks like Ganondorf's cape). D-Pad Up: roar.
//  - The transformation is the one from the final battle without the cutscene: Ganondorf convulses and glows, then
//    Ganon bursts out and uncurls. Ganon's battle theme plays while he's out (PlayAsGanondorf.cpp handles it).
//  - His hits count as every damage type and go through every defense, like Ganondorf's.
//
// The vanilla Ganon's effects, Zelda, the arena and the lighting are left out: this one only touches its own state,
// apart from the sword trail buffers (the real Ganon fight can't have both).
// ================================================================================================

#define GANON2_DMG_PLAYER DMG_GANONDORF_PLAYER // see z_boss_ganon.h

#define GANON2_ANIM_NONE 0
#define GANON2_ANIM_IDLE 1
#define GANON2_ANIM_WALK 2
#define GANON2_ANIM_GUARD_IDLE 3
#define GANON2_ANIM_GUARD_WALK 4

// Kept short so he's into the fight quickly: Ganondorf's convulsing at 1.5x speed for 36 frames, then Ganon's uncurl at
// 1.6x speed, handing over control once he's up (frame 110 of 260; the rest is the final battle's flailing and roar)
#define GANON2_TRANSFORM_FRAMES 36
#define GANON2_TRANSFORM_SPEED 1.5f
#define GANON2_EMERGE_SPEED 1.6f
#define GANON2_EMERGE_CONTROL_FRAME 110.0f
#define GANON2_CHARGE_FRAMES 45
#define GANON2_CHARGE_SPEED 24.0f
#define GANON2_SHOCKWAVE_MAX_RADIUS 420.0f

static void BossGanon2_Player_Transform(BossGanon2* this, PlayState* play);
static void BossGanon2_Player_Emerge(BossGanon2* this, PlayState* play);
static void BossGanon2_Player_Move(BossGanon2* this, PlayState* play);
static void BossGanon2_Player_Swing(BossGanon2* this, PlayState* play);
static void BossGanon2_Player_Stomp(BossGanon2* this, PlayState* play);
static void BossGanon2_Player_Charge(BossGanon2* this, PlayState* play);
static void BossGanon2_Player_Roar(BossGanon2* this, PlayState* play);
static void BossGanon2_Player_SwordThrow(BossGanon2* this, PlayState* play);
static void BossGanon2_Player_TailStun(BossGanon2* this, PlayState* play);
static u8 sGanonTailHits = 0; // his tail struck by the Hero since he was last stunned
static void BossGanon2_Player_Hurt(BossGanon2* this, PlayState* play);
static void BossGanon2_Player_Downed(BossGanon2* this, PlayState* play);
static void BossGanon2_Player_Revert(BossGanon2* this, PlayState* play);
static void BossGanon2_Player_Update(Actor* thisx, PlayState* play);
static void BossGanon2_Player_Draw(Actor* thisx, PlayState* play);
static BossGanon2* sNetGanon = NULL; // the player's Ganon, whose pose goes to the other players

static ColliderJntSphElementInit sPlayerSwordElementsInit[] = {
    {
        {
            ELEMTYPE_UNK2,
            { GANON2_DMG_PLAYER, 0x00, 0x10 },
            { 0x00000000, 0x00, 0x00 },
            TOUCH_ON | TOUCH_SFX_NORMAL,
            BUMP_NONE,
            OCELEM_NONE,
        },
        { 15, { { 0, 0, 0 }, 70 }, 100 },
    },
    {
        {
            ELEMTYPE_UNK2,
            { GANON2_DMG_PLAYER, 0x00, 0x10 },
            { 0x00000000, 0x00, 0x00 },
            TOUCH_ON | TOUCH_SFX_NORMAL,
            BUMP_NONE,
            OCELEM_NONE,
        },
        { 16, { { 0, 0, 0 }, 70 }, 100 },
    },
};

static ColliderJntSphInit sPlayerSwordInit = {
    {
        COLTYPE_NONE,
        AT_ON | AT_TYPE_PLAYER,
        AC_NONE,
        OC1_NONE,
        OC2_NONE,
        COLSHAPE_JNTSPH,
    },
    ARRAY_COUNT(sPlayerSwordElementsInit),
    sPlayerSwordElementsInit,
};

static ColliderCylinderInit sPlayerBodyCylinderInit = {
    {
        COLTYPE_NONE,
        AT_ON | AT_TYPE_PLAYER,
        AC_NONE,
        OC1_NONE,
        OC2_NONE,
        COLSHAPE_CYLINDER,
    },
    {
        ELEMTYPE_UNK2,
        { GANON2_DMG_PLAYER, 0x00, 0x08 },
        { 0x00000000, 0x00, 0x00 },
        TOUCH_ON | TOUCH_SFX_NORMAL,
        BUMP_NONE,
        OCELEM_NONE,
    },
    { 90, 220, 0, { 0, 0, 0 } },
};

// ---- Setup -------------------------------------------------------------------------------------

static void BossGanon2_Player_BecomeGanon(BossGanon2* this, PlayState* play) {
    SkelAnime_Free(&this->skelAnime, play);
    SkelAnime_InitFlex(play, &this->skelAnime, &gGanonSkel, NULL, NULL, NULL, 0);
    // Ganon has more limbs than Ganondorf, so start with one of Ganon's animations right away (see csState 16)
    Animation_PlayOnce(&this->skelAnime, &gGanonUncurlAndFlailAnim);
    this->unk_337 = 1;
    this->actor.shape.yOffset = 0.0f;
    this->playerAnim = GANON2_ANIM_NONE;
}

static void BossGanon2_Player_SetupMove(BossGanon2* this, PlayState* play) {
    this->actionFunc = BossGanon2_Player_Move;
    this->playerAnim = GANON2_ANIM_NONE; // picked on the next frame
    this->playerComboQueued = false;
    this->playerChargeSpeed = 0.0f;
}

static void BossGanon2_Player_Init(BossGanon2* this, PlayState* play) {
    Actor* thisx = &this->actor;
    Player* player = GET_PLAYER(play);
    u8 skipTransformation = thisx->home.rot.z != 0;

    sGanonThrown = -1;
    sGanonHandSeen = false;

    thisx->flags &= ~(ACTOR_FLAG_ATTENTION_ENABLED | ACTOR_FLAG_HOSTILE);
    thisx->flags |= ACTOR_FLAG_UPDATE_DURING_OCARINA;
    thisx->update = BossGanon2_Player_Update;
    thisx->draw = BossGanon2_Player_Draw;
    thisx->colChkInfo.mass = MASS_IMMOVABLE;
    thisx->gravity = 0.0f;
    thisx->world.rot.z = thisx->shape.rot.z = 0;
    // Follow Link through every room
    thisx->room = -1;
    thisx->parent = &player->actor;
    Actor_ChangeCategory(play, &play->actorCtx, thisx, ACTORCAT_MISC);
    Actor_SetScale(thisx, 0.01f);

    // The body spheres aren't used, but the limb code writes their positions
    Collider_InitJntSph(play, &this->unk_424);
    Collider_SetJntSph(play, &this->unk_424, thisx, &sJntSphInit1, this->unk_464);
    Collider_InitJntSph(play, &this->unk_444);
    Collider_SetJntSph(play, &this->unk_444, thisx, &sPlayerSwordInit, this->unk_864);
    Collider_InitCylinder(play, &this->playerCollider);
    Collider_SetCylinder(play, &this->playerCollider, thisx, &sPlayerBodyCylinderInit);

    this->unk_228 = 1.0f;
    // The camera follows his head height: Ganondorf's while he transforms (rising to Ganon's as he emerges), so it
    // doesn't look up past him into the sky
    this->playerHeadHeight = skipTransformation ? 330.0f : 140.0f;
    this->playerPrevInvincibilityTimer = player->invincibilityTimer;

    thisx->world.pos = player->actor.world.pos;
    thisx->shape.rot.y = thisx->world.rot.y = player->actor.shape.rot.y;

    if (skipTransformation) {
        // Already Ganon when entering a new area
        SkelAnime_InitFlex(play, &this->skelAnime, &gGanondorfSkel, NULL, NULL, NULL, 0);
        BossGanon2_Player_BecomeGanon(this, play);
        this->unk_224 = 1.0f;
        BossGanon2_Player_SetupMove(this, play);
    } else {
        SkelAnime_InitFlex(play, &this->skelAnime, &gGanondorfSkel, NULL, NULL, NULL, 0);
        Animation_MorphToPlayOnce(&this->skelAnime, &gGanondorfTransformStartAnim, 0.0f);
        this->skelAnime.playSpeed = GANON2_TRANSFORM_SPEED;
        this->unk_194 = Animation_GetLastFrame(&gGanondorfTransformStartAnim);
        this->unk_337 = 0;
        this->unk_224 = 0.0f;
        // Floating Ganondorf starts where he was; standing he rises into the air as he transforms
        if (PlayAsGanondorf_IsLevitating() || !CVarGetInteger(CVAR_ENHANCEMENT("PlayAsGanondorf.WalkOnGround"), 1)) {
            thisx->world.pos.y += CVarGetFloat(CVAR_ENHANCEMENT("PlayAsGanondorf.HoverHeight"), 70.0f);
        }
        this->actionFunc = BossGanon2_Player_Transform;
        this->playerTimer = 0;
        Audio_PlayActorSound2(thisx, NA_SE_EN_GANON_CASBREAK);
        Actor_RequestQuakeAndRumble(thisx, play, 3, 15);
    }
    thisx->prevPos = thisx->world.pos;
}

// ---- Transformation ----------------------------------------------------------------------------

// Ganondorf convulses and glows (his transformation from the final battle), then Ganon bursts out
static void BossGanon2_Player_Transform(BossGanon2* this, PlayState* play) {
    Vec3f pos;

    SkelAnime_Update(&this->skelAnime);

    if ((this->unk_194 < 1000.0f) && (this->skelAnime.curFrame >= this->unk_194)) {
        Animation_MorphToPlayOnce(&this->skelAnime, &gGanondorfTransformEndAnim, 0.0f);
        this->skelAnime.playSpeed = GANON2_TRANSFORM_SPEED;
        this->unk_194 = 1000.0f;
    }

    // Light bursting out of his body
    if (this->playerTimer >= 6) {
        Math_ApproachF(&this->unk_30C, (this->playerTimer < 24) ? 15.0f : 7.0f, 1.0f, 1.5f);
    }
    if (this->playerTimer == 18) {
        Audio_PlayActorSound2(&this->actor, NA_SE_EN_GANON_BIGMASIC);
        Audio_PlayActorSound2(&this->actor, NA_SE_EN_GANON_THROW_BIG);
    }
    if ((this->playerTimer % 8) == 0) {
        Actor_RequestQuakeAndRumble(&this->actor, play, 2, 8);
    }

    if (this->playerTimer >= GANON2_TRANSFORM_FRAMES) {
        BossGanon2_Player_BecomeGanon(this, play);
        Animation_MorphToPlayOnce(&this->skelAnime, &gGanonUncurlAndFlailAnim, 0.0f);
        this->skelAnime.playSpeed = GANON2_EMERGE_SPEED;
        this->unk_194 = GANON2_EMERGE_CONTROL_FRAME;
        this->unk_30C = 15.0f;
        this->actionFunc = BossGanon2_Player_Emerge;
        this->playerTimer = 0;

        pos = GET_PLAYER(play)->actor.world.pos;
        Sfx_PlaySfxAtPos(&this->actor.projectedPos, NA_SE_EV_GRAVE_EXPLOSION);
        Actor_RequestQuakeAndRumble(&this->actor, play, 6, 25);
        Actor_SpawnFloorDustRing(play, &this->actor, &pos, 80.0f, 15, 8.0f, 800, 30, true);
    }
}

// His uncurl from the final battle starts him curled up below the floor (he bursts out of the rubble there), and the
// walk afterwards stands his root far higher. Lift him so his lowest body sphere (from the last draw) stays on the
// floor, then ease the lift away once he's walking.
static void BossGanon2_Player_KeepAboveFloor(BossGanon2* this, PlayState* play, u8 easeAway) {
    Player* player = GET_PLAYER(play);
    f32 lowest = 100000.0f;
    f32 raise;
    f32 target;
    s32 i;

    for (i = 0; i < this->unk_424.count; i++) {
        ColliderJntSphElement* element = &this->unk_424.elements[i];
        Vec3s* c = &element->dim.worldSphere.center;

        if ((c->x == 0) && (c->y == 0) && (c->z == 0)) {
            continue; // not drawn yet
        }
        lowest = MIN(lowest, c->y - element->dim.worldSphere.radius);
    }
    if (lowest >= 100000.0f) {
        return;
    }

    // World units to model units (the actor's 0.01 scale)
    raise = (player->actor.floorHeight - lowest) / this->actor.scale.y;
    target = this->actor.shape.yOffset + raise;
    if (easeAway) {
        target = MIN(target, this->actor.shape.yOffset - 300.0f); // at least 3 units a frame
    }
    Math_ApproachF(&this->actor.shape.yOffset, MAX(0.0f, target), 0.6f, 3000.0f);
}

// Ganon uncurls and roars, then he can be controlled
static void BossGanon2_Player_Emerge(BossGanon2* this, PlayState* play) {
    SkelAnime_Update(&this->skelAnime);
    BossGanon2_Player_KeepAboveFloor(this, play, false);
    Math_ApproachZeroF(&this->unk_30C, 1.0f, 0.3f);
    // His swords grow in his hands
    if (this->playerTimer > 10) {
        Math_ApproachF(&this->unk_224, 1.0f, 1.0f, 0.07f);
    }
    if (this->playerTimer == 14) {
        Audio_PlayActorSound2(&this->actor, NA_SE_EN_MGANON_ROAR);
    }

    if (this->skelAnime.curFrame >= this->unk_194) {
        this->unk_224 = 1.0f;
        BossGanon2_Player_SetupMove(this, play);
    }
}

// Ganon roars and disappears in a flash and a cloud of smoke; Ganondorf is back
static void BossGanon2_Player_Revert(BossGanon2* this, PlayState* play) {
    Vec3f pos;
    Vec3f velocity;
    Vec3f accel = { 0.0f, 0.5f, 0.0f };
    s16 i;

    SkelAnime_Update(&this->skelAnime);

    if (this->playerTimer == 10) {
        Audio_PlayActorSound2(&this->actor, NA_SE_EN_MGANON_ROAR);
    }
    if (this->playerTimer >= 15) {
        Math_ApproachF(&this->unk_30C, 15.0f, 1.0f, 1.0f);
    }

    if (this->playerTimer == 35) {
        Sfx_PlaySfxAtPos(&this->actor.projectedPos, NA_SE_EN_GANON_CASBREAK);
        Actor_RequestQuakeAndRumble(&this->actor, play, 4, 15);

        for (i = 0; i < ARRAY_COUNT(this->unk_234); i++) {
            pos = this->unk_234[i];
            velocity.x = Rand_CenteredFloat(6.0f);
            velocity.y = Rand_ZeroFloat(3.0f) + 1.0f;
            velocity.z = Rand_CenteredFloat(6.0f);
            GdfDeadDb_Oot(play, &pos, &velocity, &accel, 300, 30, 255, 255, 255, 255, 60, 0, 90, 1, 9, false);
        }
    }

    if (this->playerTimer >= 40) {
        Actor_Kill(&this->actor);
    }
}

// ---- Moving around -----------------------------------------------------------------------------

static void BossGanon2_Player_SetMoveAnim(BossGanon2* this, u8 anim) {
    if (this->playerAnim == anim) {
        return;
    }
    this->playerAnim = anim;

    switch (anim) {
        case GANON2_ANIM_WALK:
            Animation_MorphToLoop(&this->skelAnime, &gGanonWalkAnim, -10.0f);
            break;
        case GANON2_ANIM_GUARD_WALK:
            Animation_MorphToLoop(&this->skelAnime, &gGanonGuardWalkAnim, -10.0f);
            break;
        default:
            Animation_MorphToLoop(&this->skelAnime, &gGanonGuardIdleAnim, -10.0f);
            break;
    }
}

static void BossGanon2_Player_SetupSwing(BossGanon2* this, PlayState* play) {
    if (this->unk_311 == 0) {
        Animation_MorphToPlayOnce(&this->skelAnime, &gGanonLeftSwordSwingAnim, -5.0f);
        this->unk_194 = Animation_GetLastFrame(&gGanonLeftSwordSwingAnim);
    } else {
        Animation_MorphToPlayOnce(&this->skelAnime, &gGanonRightSwordSwingAnim, -5.0f);
        this->unk_194 = Animation_GetLastFrame(&gGanonRightSwordSwingAnim);
    }
    this->unk_198 = (this->unk_194 - 15.0f) - 5.0f;
    this->skelAnime.playSpeed = GdfTune("ganon.swing_speed", 1.7f); // (quicker than the game's own)
    this->playerComboQueued = false;
    this->actionFunc = BossGanon2_Player_Swing;
}

static void BossGanon2_Player_SetupStomp(BossGanon2* this, PlayState* play) {
    Animation_MorphToPlayOnce(&this->skelAnime, &gGanonWalkAnim, -5.0f);
    this->skelAnime.playSpeed = 0.8f;
    this->playerTimer = 0;
    this->playerShockRadius = 0.0f;
    this->actionFunc = BossGanon2_Player_Stomp;
    Audio_PlayActorSound2(&this->actor, NA_SE_EN_MGANON_UNARI);
}

static void BossGanon2_Player_SetupCharge(BossGanon2* this, PlayState* play) {
    Animation_MorphToLoop(&this->skelAnime, &gGanonWalkAnim, -5.0f);
    this->skelAnime.playSpeed = 3.0f;
    this->playerTimer = 0;
    this->playerChargeYaw = this->actor.shape.rot.y;
    this->playerChargeSpeed = 0.0f;
    this->actionFunc = BossGanon2_Player_Charge;
    Audio_PlayActorSound2(&this->actor, NA_SE_EN_MGANON_ROAR);
}

static void BossGanon2_Player_SetupRoar(BossGanon2* this, PlayState* play) {
    Animation_MorphToPlayOnce(&this->skelAnime, &gGanonRoarAnim, -5.0f);
    this->unk_194 = Animation_GetLastFrame(&gGanonRoarAnim);
    this->playerTimer = 0;
    this->actionFunc = BossGanon2_Player_Roar;
}

// The sword throw: his swing, the sword let go at its height
static void BossGanon2_Player_SetupSwordThrow(BossGanon2* this, PlayState* play) {
    BossGanon2_Player_SetupSwing(this, play);
    this->actionFunc = BossGanon2_Player_SwordThrow;
    Audio_PlayActorSound2(&this->actor, NA_SE_EN_MGANON_ROAR);
}

static void BossGanon2_Player_SwordThrow(BossGanon2* this, PlayState* play) {
    Player* player = GET_PLAYER(play);

    SkelAnime_Update(&this->skelAnime);
    if (Animation_OnFrame(&this->skelAnime, this->unk_198) && (sGanonThrown < 0) && sGanonHandSeen) {
        s32 k = (this->unk_311 == 0) ? 0 : 1;
        f32 speed = GdfTune("ganon.sword_throw_speed", 30.0f);

        sGanonThrown = (k == 0) ? 7 : 13;
        sGanonSwordPos = sGanonHand[k];
        sGanonSwordVel.x = Math_SinS(this->actor.shape.rot.y) * speed;
        sGanonSwordVel.y = 0.0f;
        sGanonSwordVel.z = Math_CosS(this->actor.shape.rot.y) * speed;
        sGanonSwordBack = false;
        sGanonSwordTimer = 0;
        sGanonSwordTravel = 0.0f;
        sGanonSwordTarget =
            ((player->focusActor != NULL) && (player->focusActor != &player->actor)) ? player->focusActor : NULL;
        Audio_PlayActorSound2(&this->actor, NA_SE_EN_MGANON_SWORD);
        Audio_PlayActorSound2(&this->actor, NA_SE_IT_BOOMERANG_THROW);
    }
    if (Animation_OnFrame(&this->skelAnime, this->unk_194)) {
        this->unk_311 = 1 - this->unk_311;
        BossGanon2_Player_SetupMove(this, play);
    }
}

// The thrown sword's flight: out (after his target if he has one), then back to his hand, cutting all it passes
static void BossGanon2_Player_UpdateThrownSword(BossGanon2* this, PlayState* play) {
    Vec3f prev = sGanonSwordPos;
    Vec3f aim;
    Vec3f hit;
    CollisionPoly* poly;
    s32 bgId;
    f32 dist;
    f32 speed = GdfTune("ganon.sword_throw_speed", 30.0f);
    s32 k = (sGanonThrown == 7) ? 0 : 1;

    if (sGanonThrown < 0) {
        return;
    }
    sGanonSwordTimer++;
    sGanonSwordSpin += 0x2000;
    if ((sGanonSwordTimer % 6) == 0) {
        Audio_PlayActorSound2(&this->actor, NA_SE_IT_BOOMERANG_FLY);
    }
    if (!sGanonSwordBack) {
        if ((sGanonSwordTarget != NULL) && (sGanonSwordTarget->update != NULL)) {
            aim.x = sGanonSwordTarget->focus.pos.x - sGanonSwordPos.x;
            aim.y = sGanonSwordTarget->focus.pos.y - sGanonSwordPos.y;
            aim.z = sGanonSwordTarget->focus.pos.z - sGanonSwordPos.z;
            dist = sqrtf(SQ(aim.x) + SQ(aim.y) + SQ(aim.z));
            if (dist > 1.0f) {
                sGanonSwordVel.x += ((aim.x / dist) * speed - sGanonSwordVel.x) * 0.3f;
                sGanonSwordVel.y += ((aim.y / dist) * speed - sGanonSwordVel.y) * 0.3f;
                sGanonSwordVel.z += ((aim.z / dist) * speed - sGanonSwordVel.z) * 0.3f;
            }
        } else {
            sGanonSwordTarget = NULL;
        }
        sGanonSwordTravel += speed;
        if ((sGanonSwordTravel > GdfTune("ganon.sword_throw_range", 1100.0f)) || (sGanonSwordTimer > 60)) {
            sGanonSwordBack = true;
        }
    } else {
        aim.x = sGanonHand[k].x - sGanonSwordPos.x;
        aim.y = sGanonHand[k].y - sGanonSwordPos.y;
        aim.z = sGanonHand[k].z - sGanonSwordPos.z;
        dist = sqrtf(SQ(aim.x) + SQ(aim.y) + SQ(aim.z));
        if ((dist < 70.0f) || (sGanonSwordTimer > 160)) {
            // caught
            sGanonThrown = -1;
            Audio_StopSfxByPosAndId(&this->actor.projectedPos, NA_SE_IT_BOOMERANG_FLY);
            Audio_PlayActorSound2(&this->actor, NA_SE_IT_SWORD_PICKOUT);
            return;
        }
        speed = GdfTune("ganon.sword_return_speed", 34.0f);
        sGanonSwordVel.x = (aim.x / dist) * speed;
        sGanonSwordVel.y = (aim.y / dist) * speed;
        sGanonSwordVel.z = (aim.z / dist) * speed;
    }
    sGanonSwordPos.x += sGanonSwordVel.x;
    sGanonSwordPos.y += sGanonSwordVel.y;
    sGanonSwordPos.z += sGanonSwordVel.z;

    // into a wall: it glances off and comes back
    if (!sGanonSwordBack &&
        BgCheck_EntityLineTest1(&play->colCtx, &prev, &sGanonSwordPos, &hit, &poly, true, true, true, true, &bgId)) {
        sGanonSwordPos = hit;
        sGanonSwordBack = true;
        Audio_PlayActorSound2(&this->actor, NA_SE_IT_SHIELD_REFLECT_SW);
        EffectSsHitMark_SpawnFixedScale(play, 3, &hit);
    }
}

// His tail, his one weak point: struck there enough times, he's stunned as the game's Ganon is (down on his knees),
// open to the Hero's sword for a while ("ganon.stun_frames"), then up again
static void BossGanon2_Player_SetupTailStun(BossGanon2* this, PlayState* play) {
    Animation_MorphToPlayOnce(&this->skelAnime, &gGanonStunStartAnim, -3.0f);
    this->unk_194 = Animation_GetLastFrame(&gGanonStunStartAnim);
    this->unk_1AC = 0;
    this->playerTimer = 0;
    this->playerShockRadius = 0.0f;
    this->playerChargeSpeed = 0.0f;
    this->actionFunc = BossGanon2_Player_TailStun;
    Audio_PlayActorSound2(&this->actor, NA_SE_EN_MGANON_DAMAGE);
    Audio_PlayActorSound2(&this->actor, NA_SE_EN_MGANON_WALK);
}

static void BossGanon2_Player_TailStun(BossGanon2* this, PlayState* play) {
    SkelAnime_Update(&this->skelAnime);

    switch (this->unk_1AC) {
        case 0:
            if (Animation_OnFrame(&this->skelAnime, this->unk_194)) {
                Animation_MorphToLoop(&this->skelAnime, &gGanonStunLoopAnim, 0.0f);
                this->unk_1AC = 1;
            }
            break;
        case 1:
            if (this->playerTimer > (s16)GdfTune("ganon.stun_frames", 100.0f)) {
                Animation_MorphToPlayOnce(&this->skelAnime, &gGanonStunEndAnim, -3.0f);
                this->unk_194 = Animation_GetLastFrame(&gGanonStunEndAnim);
                this->unk_1AC = 2;
            }
            break;
        default:
            if (Animation_OnFrame(&this->skelAnime, this->unk_194)) {
                sGanonTailHits = 0;
                BossGanon2_Player_SetupMove(this, play);
            }
            break;
    }
}

static void BossGanon2_Player_Move(BossGanon2* this, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Input* input = &play->state.input[0];
    f32 speed = fabsf(player->linearVelocity);
    u8 guarding = CHECK_BTN_ALL(input->cur.button, BTN_R) && !this->playerHidden;
    u8 walking = (speed > 1.0f) && (player->actor.bgCheckFlags & BGCHECKFLAG_GROUND);

    if (guarding) {
        BossGanon2_Player_SetMoveAnim(this, walking ? GANON2_ANIM_GUARD_WALK : GANON2_ANIM_GUARD_IDLE);
    } else {
        BossGanon2_Player_SetMoveAnim(this, walking ? GANON2_ANIM_WALK : GANON2_ANIM_IDLE);
    }

    if (this->playerAnim == GANON2_ANIM_WALK) {
        this->skelAnime.playSpeed = CLAMP(speed / 4.0f, 0.6f, 2.5f);
    } else if (this->playerAnim == GANON2_ANIM_GUARD_WALK) {
        this->skelAnime.playSpeed = CLAMP(speed / 3.0f, 0.6f, 2.0f);
    } else {
        this->skelAnime.playSpeed = 1.0f;
    }

    SkelAnime_Update(&this->skelAnime);

    // His steps shake the ground
    if (this->playerAnim == GANON2_ANIM_WALK) {
        if (Animation_OnFrame(&this->skelAnime, 13.0f)) {
            func_808FD4D4(this, play, 1, 3);
        } else if (Animation_OnFrame(&this->skelAnime, 28.0f)) {
            func_808FD4D4(this, play, 2, 3);
        }
    }

    if (this->playerHidden || !BossGanon_Player_LinkCanAttack(play)) {
        return;
    }
    if (sGanonThrown >= 0) {
        return; // (a sword out: nothing till it's back in his hand)
    }

    if (CHECK_BTN_ALL(input->press.button, BTN_CRIGHT) && (GdfTune("ganon.sword_throw", 1.0f) != 0.0f)) {
        BossGanon2_Player_SetupSwordThrow(this, play);
    } else if (CHECK_BTN_ALL(input->press.button, BTN_B)) {
        if (CHECK_BTN_ALL(input->cur.button, BTN_R)) {
            BossGanon2_Player_SetupStomp(this, play);
        } else {
            BossGanon2_Player_SetupSwing(this, play);
        }
    } else if (CHECK_BTN_ALL(input->press.button, BTN_CLEFT)) {
        BossGanon2_Player_SetupSwing(this, play);
    } else if (CHECK_BTN_ALL(input->press.button, BTN_CDOWN)) {
        BossGanon2_Player_SetupStomp(this, play);
    } else if (CHECK_BTN_ANY(input->press.button, BTN_Z | BTN_CRIGHT)) {
        BossGanon2_Player_SetupCharge(this, play);
    } else if (CHECK_BTN_ALL(input->press.button, BTN_DUP)) {
        BossGanon2_Player_SetupRoar(this, play);
    }
}

// ---- Attacks -----------------------------------------------------------------------------------

// From the vanilla swing (func_80900650). B again during it swings the other sword.
static void BossGanon2_Player_Swing(BossGanon2* this, PlayState* play) {
    Input* input = &play->state.input[0];

    SkelAnime_Update(&this->skelAnime);

    if (Animation_OnFrame(&this->skelAnime, this->unk_198)) {
        Audio_PlayActorSound2(&this->actor, NA_SE_EN_MGANON_SWORD);
        Audio_PlayActorSound2(&this->actor, NA_SE_EN_MGANON_ROAR);
    }

    if (this->unk_311 == 0) {
        if (((this->unk_198 - 4.0f) < this->skelAnime.curFrame) &&
            (this->skelAnime.curFrame < (this->unk_198 + 6.0f))) {
            this->unk_312 = 1;
        }
    } else if ((this->unk_198 < this->skelAnime.curFrame) && (this->skelAnime.curFrame < (this->unk_198 + 6.0f))) {
        this->unk_312 = 2;
    }

    if (CHECK_BTN_ANY(input->press.button, BTN_B | BTN_CLEFT) && (this->skelAnime.curFrame > this->unk_198 - 10.0f)) {
        this->playerComboQueued = true;
    }

    if (Animation_OnFrame(&this->skelAnime, this->unk_194)) {
        this->unk_311 = 1 - this->unk_311;

        if (this->playerComboQueued && BossGanon_Player_LinkCanAttack(play)) {
            BossGanon2_Player_SetupSwing(this, play);
        } else {
            BossGanon2_Player_SetupMove(this, play);
        }
    }
}

// One huge step: the ground shakes and a shockwave rolls out around him
static void BossGanon2_Player_Stomp(BossGanon2* this, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Vec3f zero = { 0.0f, 0.0f, 0.0f };
    Vec3f pos;

    SkelAnime_Update(&this->skelAnime);

    if (this->playerShockRadius == 0.0f) {
        if (Animation_OnFrame(&this->skelAnime, 13.0f)) {
            this->skelAnime.playSpeed = 0.0f;
            this->playerShockRadius = 60.0f;
            this->playerTimer = 0;

            func_808FD4D4(this, play, 1, 8);
            Actor_RequestQuakeAndRumble(&this->actor, play, 8, 25);
            Audio_PlayActorSound2(&this->actor, NA_SE_IT_HAMMER_HIT);
            Sfx_PlaySfxAtPos(&this->actor.projectedPos, NA_SE_EV_GRAVE_EXPLOSION);

            pos = player->actor.world.pos;
            pos.y = player->actor.floorHeight + 5.0f;
            EffectSsBlast_SpawnWhiteShockwave(play, &pos, &zero, &zero);
            EffectSsBlast_SpawnWhiteCustomScale(play, &pos, &zero, &zero, 300, 400, 12);
            Actor_SpawnFloorDustRing(play, &this->actor, &pos, 120.0f, 20, 10.0f, 1000, 40, true);
        }
        return;
    }

    // The shockwave grows for a moment
    if (this->playerShockRadius < GANON2_SHOCKWAVE_MAX_RADIUS) {
        this->playerShockRadius += 35.0f;
    }

    if (this->playerTimer == 12) {
        this->skelAnime.playSpeed = 1.0f;
    }
    if (this->playerTimer >= 25) {
        this->playerShockRadius = 0.0f;
        BossGanon2_Player_SetupMove(this, play);
    }
}

// Rushes forward until something stops him. Link is moved along by PlayAsGanondorf.cpp.
static void BossGanon2_Player_Charge(BossGanon2* this, PlayState* play) {
    SkelAnime_Update(&this->skelAnime);

    Math_ApproachF(&this->playerChargeSpeed,
                   GANON2_CHARGE_SPEED * PlayAsGanondorf_GetRunSpeedFactor(play, GET_PLAYER(play)) / 1.5f, 1.0f, 4.0f);

    if (Animation_OnFrame(&this->skelAnime, 13.0f)) {
        func_808FD4D4(this, play, 1, 3);
    } else if (Animation_OnFrame(&this->skelAnime, 28.0f)) {
        func_808FD4D4(this, play, 2, 3);
    }

    if (this->playerTimer >= GANON2_CHARGE_FRAMES) {
        BossGanon2_Player_SetupMove(this, play);
    }
}

static void BossGanon2_Player_Roar(BossGanon2* this, PlayState* play) {
    SkelAnime_Update(&this->skelAnime);

    if (this->playerTimer == 30) {
        Audio_PlayActorSound2(&this->actor, NA_SE_EN_MGANON_ROAR);
        Actor_RequestQuakeAndRumble(&this->actor, play, 4, 40);
    }

    if (Animation_OnFrame(&this->skelAnime, this->unk_194)) {
        BossGanon2_Player_SetupMove(this, play);
    }
}

// ---- Getting hurt ------------------------------------------------------------------------------

static void BossGanon2_Player_SetupHurt(BossGanon2* this, PlayState* play) {
    Animation_MorphToPlayOnce(&this->skelAnime, &gGanonDamageAnim, -3.0f);
    this->unk_194 = Animation_GetLastFrame(&gGanonDamageAnim);
    this->unk_342 = 5; // red flash
    this->playerShockRadius = 0.0f;
    this->actionFunc = BossGanon2_Player_Hurt;
    Audio_PlayActorSound2(&this->actor, NA_SE_EN_MGANON_DAMAGE);
}

static void BossGanon2_Player_Hurt(BossGanon2* this, PlayState* play) {
    SkelAnime_Update(&this->skelAnime);

    if (Animation_OnFrame(&this->skelAnime, this->unk_194)) {
        BossGanon2_Player_SetupMove(this, play);
    }
}

static s32 BossGanon2_Player_IsLinkDead(PlayState* play) {
    return (gSaveContext.save.saveInfo.playerData.health <= 0) || (GET_PLAYER(play)->stateFlags1 & PLAYER_STATE1_DEAD);
}

static void BossGanon2_Player_SetupDowned(BossGanon2* this, PlayState* play) {
    Animation_MorphToPlayOnce(&this->skelAnime, &gGanonDownedStartAnim, -5.0f);
    this->unk_194 = Animation_GetLastFrame(&gGanonDownedStartAnim);
    this->unk_1AC = 0;
    this->playerShockRadius = 0.0f;
    this->actionFunc = BossGanon2_Player_Downed;
    Audio_PlayActorSound2(&this->actor, NA_SE_EN_MGANON_DEAD1);
}

// Falls down when Link dies, gets back up if a fairy revives him
static void BossGanon2_Player_Downed(BossGanon2* this, PlayState* play) {
    SkelAnime_Update(&this->skelAnime);

    switch (this->unk_1AC) {
        case 0:
            if (Animation_OnFrame(&this->skelAnime, this->unk_194)) {
                Animation_MorphToLoop(&this->skelAnime, &gGanonDownedLoopAnim, 0.0f);
                this->unk_1AC = 1;
            }
            break;
        case 1:
            if (!BossGanon2_Player_IsLinkDead(play)) {
                Animation_MorphToPlayOnce(&this->skelAnime, &gGanonGetUpAnim, 0.0f);
                this->unk_194 = Animation_GetLastFrame(&gGanonGetUpAnim);
                this->unk_1AC = 2;
            }
            break;
        case 2:
            if (Animation_OnFrame(&this->skelAnime, this->unk_194)) {
                BossGanon2_Player_SetupMove(this, play);
            }
            break;
    }
}

// ---- Update / draw -----------------------------------------------------------------------------

static void BossGanon2_Player_Follow(BossGanon2* this, PlayState* play) {
    Player* player = GET_PLAYER(play);
    Vec3f target = player->actor.world.pos;
    f32 dx;
    f32 dy;
    f32 dz;
    u8 turns = (this->actionFunc == BossGanon2_Player_Move);

    if (this->unk_337 == 0) {
        target.y += CVarGetFloat(CVAR_ENHANCEMENT("PlayAsGanondorf.HoverHeight"), 70.0f);
    }

    dx = target.x - this->actor.world.pos.x;
    dy = target.y - this->actor.world.pos.y;
    dz = target.z - this->actor.world.pos.z;

    if ((SQ(dx) + SQ(dy) + SQ(dz)) > SQ(300.0f)) {
        this->actor.world.pos = target;
        this->actor.prevPos = target;
    } else {
        this->actor.world.pos.x += dx * 0.5f;
        this->actor.world.pos.y += dy * 0.5f;
        this->actor.world.pos.z += dz * 0.5f;
    }

    if (turns) {
        Math_ApproachS(&this->actor.shape.rot.y, player->actor.shape.rot.y, 3, 0x1000);
    } else if (this->actionFunc == BossGanon2_Player_Charge) {
        this->actor.shape.rot.y = this->playerChargeYaw;
    }
    this->actor.world.rot.y = this->actor.shape.rot.y;
    this->actor.floorHeight = player->actor.floorHeight;
}

static void BossGanon2_Player_Update(Actor* thisx, PlayState* play) {
    BossGanon2* this = (BossGanon2*)thisx;
    Player* player = GET_PLAYER(play);
    f32 phi_f2;
    s16 i;

    this->unk_312 = 0;
    this->unk_19C++;
    this->playerTimer++;
    sNetGanon = this;
    Actor_SetScale(thisx, 0.01f);
    this->playerHidden = BossGanon_Player_ShouldHideAnyForm(play);

    // Link got hurt or died
    if ((this->unk_337 != 0) && (this->actionFunc != BossGanon2_Player_Emerge) &&
        (this->actionFunc != BossGanon2_Player_Revert)) {
        if (BossGanon2_Player_IsLinkDead(play)) {
            if (this->actionFunc != BossGanon2_Player_Downed) {
                BossGanon2_Player_SetupDowned(this, play);
            }
        } else if ((player->invincibilityTimer > 0) && (this->playerPrevInvincibilityTimer <= 0) &&
                   (this->actionFunc != BossGanon2_Player_Downed)) {
            if (PlayAsGanondorf_GanonSuperArmor(play) || (this->actionFunc == BossGanon2_Player_TailStun)) {
                // Super armour: he takes it without flinching (a red flash and his cry, and on with what he was doing)
                this->unk_342 = 5;
                Audio_PlayActorSound2(&this->actor, NA_SE_EN_MGANON_DAMAGE);
            } else {
                BossGanon2_Player_SetupHurt(this, play);
            }
        }
    }

    this->actionFunc(this, play);
    this->playerPrevInvincibilityTimer = player->invincibilityTimer;

    // The lift from his emergence eases away while his walk's own height takes over
    if ((this->unk_337 != 0) && (this->actionFunc != BossGanon2_Player_Emerge) && (thisx->shape.yOffset > 0.0f)) {
        BossGanon2_Player_KeepAboveFloor(this, play, true);
    }

    for (i = 0; i < ARRAY_COUNT(this->unk_1A2); i++) {
        if (this->unk_1A2[i] != 0) {
            this->unk_1A2[i]--;
        }
    }
    if (this->unk_342 != 0) {
        this->unk_342--;
    }

    if (thisx->update == NULL) {
        return; // turned back into Ganondorf
    }

    BossGanon2_Player_Follow(this, play);

    // Blinking and the glow on his tail, from BossGanon2_Update
    if (((this->unk_19C & 0x1F) == 0) && (Rand_ZeroOne() < 0.3f)) {
        this->unk_318 = 4;
    }
    this->unk_310 = D_80907074[this->unk_318];
    if (this->unk_318 != 0) {
        this->unk_318--;
    }
    this->unk_1B0 = (Math_SinS(this->unk_19C * 0x2AAA) * 64.0f) + 191.0f;

    // His tail swaying
    this->unk_360.y = 14000.0f;
    Math_ApproachF(&this->unk_360.x, 2000.0f, 0.1f, 100.0f);
    this->unk_370.y = 12000.0f;
    Math_ApproachF(&this->unk_370.x, 1500.0f, 0.1f, 100.0f);
    if ((this->actionFunc == BossGanon2_Player_Move) && (this->playerAnim != GANON2_ANIM_WALK)) {
        Math_ApproachF(&this->unk_360.z, 1000.0f, 0.1f, 100.0f);
        Math_ApproachF(&this->unk_370.z, 1000.0f, 0.1f, 100.0f);
        Math_ApproachS(&this->unk_346, -0xFA0, 0xA, 0x64);
    } else {
        Math_ApproachF(&this->unk_360.z, 5000.0f, 0.1f, 200.0f);
        Math_ApproachF(&this->unk_370.z, 5000.0f, 0.1f, 200.0f);
        Math_ApproachS(&this->unk_346, 0, 0xA, 0x64);
    }
    this->unk_35C += this->unk_360.x;
    this->unk_36C += this->unk_370.x;

    for (i = 0; i < ARRAY_COUNT(this->unk_348); i++) {
        if (i == 0) {
            phi_f2 = 0.2f;
        } else if (i == 1) {
            phi_f2 = 0.5f;
        } else {
            phi_f2 = 1.0f;
        }
        this->unk_348[i] = Math_SinS(((s16)this->unk_35C + (i * (s16)this->unk_360.y))) * phi_f2 * this->unk_360.z;
        this->unk_352[i] = Math_SinS(((s16)this->unk_36C + (i * (s16)this->unk_370.y))) * phi_f2 * this->unk_370.z;
    }

    // How tall he is, for the camera
    if (!this->playerHidden && (this->unk_337 != 0)) {
        f32 height = this->unk_1B8.y - thisx->world.pos.y;

        if ((height > 100.0f) && (height < 800.0f)) {
            Math_ApproachF(&this->playerHeadHeight, height, 0.2f, 20.0f);
        }
        thisx->focus.pos = this->unk_1B8;
    }

    BossGanon2_Player_UpdateThrownSword(this, play);

    if (this->playerHidden) {
        return;
    }

    // NPCs touched by his attacks last frame (Kill NPCs option)
    BossGanon_Player_KillNpcsNow(play);

    // Swords (as hard as the game's own Ganon's: "ganon.sword_damage")
    if (this->unk_312 != 0) {
        for (i = 0; i < this->unk_444.count; i++) {
            this->unk_444.elements[i].base.atDmgInfo.damage = (u8)CLAMP(GdfTune("ganon.sword_damage", 64.0f), 0, 255);
        }
        CollisionCheck_SetAT(play, &play->colChkCtx, &this->unk_444.base);
        for (i = 0; i < this->unk_444.count; i++) {
            Vec3f center;

            center.x = this->unk_444.elements[i].dim.worldSphere.center.x;
            center.y = this->unk_444.elements[i].dim.worldSphere.center.y;
            center.z = this->unk_444.elements[i].dim.worldSphere.center.z;
            BossGanon_Player_NoteAttackSphere(&center, this->unk_444.elements[i].dim.worldSphere.radius);
        }
    }

    // Stomp shockwave around him, or his body while charging
    if (this->playerShockRadius > 0.0f) {
        this->playerCollider.dim.radius = (s16)this->playerShockRadius;
        this->playerCollider.dim.height = 80;
        this->playerCollider.dim.pos.x = (s16)player->actor.world.pos.x;
        this->playerCollider.dim.pos.y = (s16)(player->actor.floorHeight - 10.0f);
        this->playerCollider.dim.pos.z = (s16)player->actor.world.pos.z;
        this->playerCollider.elem.atDmgInfo.damage = (u8)CLAMP(GdfTune("ganon.stomp_damage", 64.0f), 0, 255);
        CollisionCheck_SetAT(play, &play->colChkCtx, &this->playerCollider.base);
        BossGanon_Player_NoteAttackCylinder(&this->playerCollider);
    } else if ((this->actionFunc == BossGanon2_Player_Charge) && (this->playerChargeSpeed > 5.0f)) {
        this->playerCollider.dim.radius = 90;
        this->playerCollider.dim.height = 220;
        this->playerCollider.dim.pos.x = (s16)(thisx->world.pos.x + (Math_SinS(this->playerChargeYaw) * 70.0f));
        this->playerCollider.dim.pos.y = (s16)thisx->world.pos.y;
        this->playerCollider.dim.pos.z = (s16)(thisx->world.pos.z + (Math_CosS(this->playerChargeYaw) * 70.0f));
        this->playerCollider.elem.atDmgInfo.damage = (u8)CLAMP(GdfTune("ganon.charge_damage", 32.0f), 0, 255);
        CollisionCheck_SetAT(play, &play->colChkCtx, &this->playerCollider.base);
        BossGanon_Player_NoteAttackCylinder(&this->playerCollider);
    } else if (sGanonThrown >= 0) {
        // the thrown sword: it cuts everything it passes, its whole course out and back
        f32 r = GdfTune("ganon.sword_throw_radius", 70.0f);

        this->playerCollider.base.atFlags &= ~AT_HIT;
        this->playerCollider.dim.radius = (s16)r;
        this->playerCollider.dim.height = (s16)(r * 2.0f);
        this->playerCollider.dim.pos.x = (s16)sGanonSwordPos.x;
        this->playerCollider.dim.pos.y = (s16)(sGanonSwordPos.y - r);
        this->playerCollider.dim.pos.z = (s16)sGanonSwordPos.z;
        this->playerCollider.elem.atDmgInfo.damage = (u8)CLAMP(GdfTune("ganon.sword_damage", 64.0f), 0, 255);
        CollisionCheck_SetAT(play, &play->colChkCtx, &this->playerCollider.base);
        BossGanon_Player_NoteAttackCylinder(&this->playerCollider);
    }
}

// BossGanon2_Draw without the arena, Zelda and the vanilla effects
static void BossGanon2_Player_Draw(Actor* thisx, PlayState* play) {
    BossGanon2* this = (BossGanon2*)thisx;
    void* shadowTexture;
    s16 i;

    if (this->playerHidden) {
        return;
    }

    shadowTexture = Graph_Alloc(play->state.gfxCtx, 4096);

    OPEN_DISPS(play->state.gfxCtx);

    Gfx_SetupDL_25Opa(play->state.gfxCtx);
    Gfx_SetupDL_25Xlu(play->state.gfxCtx);

    if (this->unk_337 == 0) {
        gSPSegment(POLY_XLU_DISP++, 0x08, SEGMENTED_TO_VIRTUAL(gGanondorfEmptyEyeTex));
        gSPSegment(POLY_XLU_DISP++, 0x09, SEGMENTED_TO_VIRTUAL(gGanondorfEmptyEyeTex));
        SkelAnime_DrawSkeletonOpa(play, &this->skelAnime, NULL, BossGanon2_PostLimbDraw2, this);
    } else {
        gSPSegment(POLY_OPA_DISP++, 0x08, SEGMENTED_TO_VIRTUAL(sEyeTextures[this->unk_310]));
        // The swords are out of the way unless they're swinging
        func_808FD080(0, &this->unk_444, &D_8090717C);
        func_808FD080(1, &this->unk_444, &D_8090717C);
        this->unk_218 = D_8090717C;
        if (this->unk_342 & 1) {
            POLY_OPA_DISP = Gfx_SetFog(POLY_OPA_DISP, 0xFF, 0, 0, 0xFF, 0x384, 0x44B);
        }
        gSPMatrix(POLY_OPA_DISP++, MATRIX_NEWMTX(play->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        SkelAnime_DrawSkeletonOpa(play, &this->skelAnime, BossGanon2_OverrideLimbDraw, BossGanon2_PostLimbDraw,
                                  this);
        POLY_OPA_DISP = Play_SetFog(play, POLY_OPA_DISP);
        // The thrown sword, spinning end over end about its middle
        if ((sGanonThrown >= 0) && (sGanonSwordDL[(sGanonThrown == 7) ? 0 : 1] != NULL)) {
            f32 sc = 0.01f * this->unk_224;

            Matrix_Push();
            Matrix_Translate(sGanonSwordPos.x, sGanonSwordPos.y, sGanonSwordPos.z, MTXMODE_NEW);
            Matrix_RotateY(BINANG_TO_RAD(Math_Atan2S(sGanonSwordVel.z, sGanonSwordVel.x)), MTXMODE_APPLY);
            Matrix_RotateX(BINANG_TO_RAD(sGanonSwordSpin), MTXMODE_APPLY);
            Matrix_Scale(sc, sc, sc, MTXMODE_APPLY);
            Matrix_Translate(0.0f, 0.0f, -GdfTune("ganon.sword_middle", 10000.0f), MTXMODE_APPLY);
            gSPMatrix(POLY_OPA_DISP++, MATRIX_NEWMTX(play->state.gfxCtx), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gSPDisplayList(POLY_OPA_DISP++, sGanonSwordDL[(sGanonThrown == 7) ? 0 : 1]);
            Matrix_Pop();
        }
        BossGanon2_GenShadowTexture(shadowTexture, this, play);
        BossGanon2_DrawShadowTexture(shadowTexture, this, play);
    }

    // Light bursting out of him while he transforms
    func_80904D88(this, play);

    // Sword trail
    if ((this->unk_312 != 0) || (D_80907080 != 0)) {
        func_80903F38(this, play);
        if (this->unk_312 == 0) {
            D_80907080 -= 40;
            if (D_80907080 <= 0) {
                D_80907080 = 0;
            }
        }
        D_80910638++;
    } else {
        for (i = 0; i < 3; i++) {
            D_809105D8[i] = this->unk_200;
            D_80910608[i] = this->unk_20C;
        }
        D_80910638 = 0;
    }

    CLOSE_DISPS(play->state.gfxCtx);
}

// ---- Used by PlayAsGanondorf.cpp ---------------------------------------------------------------

static s32 BossGanon2_IsPlayerGanon(Actor* thisx) {
    return (thisx != NULL) && (thisx->id == ACTOR_BOSS_GANON2) && (thisx->params == GANON2_PARAMS_PLAYER) &&
           (thisx->update != NULL);
}

// Doing something other than walking around (Link stays put)
// His tail's tip (the Hero aims there), false without a Ganon
s32 BossGanon2_Player_TailPos(Vec3f* out) {
    if ((sNetGanon == NULL) || (sNetGanon->actor.update == NULL) || (sNetGanon->unk_337 == 0)) {
        return false;
    }
    *out = sNetGanon->unk_1C4;
    return true;
}

// Down from blows to his tail: open to the sword
s32 BossGanon2_Player_TailStunned(void) {
    return (sNetGanon != NULL) && (sNetGanon->actor.update != NULL) &&
           (sNetGanon->actionFunc == BossGanon2_Player_TailStun);
}

// The Hero's sword on his tail: enough of those ("ganon.tail_hits"), and he's stunned
void BossGanon2_Player_TailStruck(PlayState* play) {
    BossGanon2* this = sNetGanon;

    if ((this == NULL) || (this->actor.update == NULL) || BossGanon2_Player_TailStunned() ||
        (this->actionFunc == BossGanon2_Player_Downed) || (this->actionFunc == BossGanon2_Player_Revert) ||
        (this->actionFunc == BossGanon2_Player_Emerge) || (this->actionFunc == BossGanon2_Player_Transform)) {
        return;
    }
    this->unk_342 = 5; // (a red flash)
    Audio_PlayActorSound2(&this->actor, NA_SE_EN_MGANON_DAMAGE);
    if (++sGanonTailHits >= (u8)CLAMP(GdfTune("ganon.tail_hits", 3.0f), 1, 50)) {
        sGanonThrown = -1;
        BossGanon2_Player_SetupTailStun(this, play);
    }
}

s32 BossGanon2_Player_IsBusy(Actor* thisx) {
    return BossGanon2_IsPlayerGanon(thisx) && (((BossGanon2*)thisx)->actionFunc != BossGanon2_Player_Move);
}

s32 BossGanon2_Player_IsHidden(Actor* thisx) {
    return !BossGanon2_IsPlayerGanon(thisx) || ((BossGanon2*)thisx)->playerHidden;
}

// Ganon's form mid-attack (a swing, a stomp, a charge, a thrown sword): the Hero keeps off
s32 BossGanon2_Player_Attacking(Actor* thisx) {
    BossGanon2* this = (BossGanon2*)thisx;

    return BossGanon2_IsPlayerGanon(thisx) && !this->playerHidden &&
           ((this->actionFunc == BossGanon2_Player_Swing) || (this->actionFunc == BossGanon2_Player_Stomp) ||
            (this->actionFunc == BossGanon2_Player_Charge) || (this->actionFunc == BossGanon2_Player_SwordThrow));
}

s32 BossGanon2_Player_IsGuarding(Actor* thisx) {
    BossGanon2* this = (BossGanon2*)thisx;

    return BossGanon2_IsPlayerGanon(thisx) && !this->playerHidden && (this->actionFunc == BossGanon2_Player_Move) &&
           ((this->playerAnim == GANON2_ANIM_GUARD_IDLE) || (this->playerAnim == GANON2_ANIM_GUARD_WALK));
}

// Free to turn back into Ganondorf
s32 BossGanon2_Player_CanAct(Actor* thisx) {
    BossGanon2* this = (BossGanon2*)thisx;

    return BossGanon2_IsPlayerGanon(thisx) && !this->playerHidden && (this->actionFunc == BossGanon2_Player_Move) &&
           (gPlayState != NULL) && BossGanon_Player_LinkCanAttack(gPlayState);
}

// Ganon himself is out (not Ganondorf transforming)
s32 BossGanon2_Player_IsGanonForm(Actor* thisx) {
    return BossGanon2_IsPlayerGanon(thisx) && (((BossGanon2*)thisx)->unk_337 != 0);
}

s32 BossGanon2_Player_IsReverting(Actor* thisx) {
    return BossGanon2_IsPlayerGanon(thisx) && (((BossGanon2*)thisx)->actionFunc == BossGanon2_Player_Revert);
}

void BossGanon2_Player_StartRevert(Actor* thisx, PlayState* play) {
    BossGanon2* this = (BossGanon2*)thisx;

    if (!BossGanon2_IsPlayerGanon(thisx) || (this->actionFunc == BossGanon2_Player_Revert)) {
        return;
    }
    Animation_MorphToPlayOnce(&this->skelAnime, &gGanonRoarAnim, -5.0f);
    this->playerTimer = 0;
    this->playerShockRadius = 0.0f;
    this->actionFunc = BossGanon2_Player_Revert;
}

// Gone right away (the mode was turned off, or an indoor area)
void BossGanon2_Player_Remove(Actor* thisx, PlayState* play) {
    BossGanon2* this = (BossGanon2*)thisx;

    if (BossGanon2_IsPlayerGanon(thisx)) {
        Actor_Kill(thisx);
    }
}

s32 BossGanon2_Player_GetCharge(Actor* thisx, s16* yaw, f32* speed) {
    BossGanon2* this = (BossGanon2*)thisx;

    if (!BossGanon2_IsPlayerGanon(thisx) || (this->actionFunc != BossGanon2_Player_Charge)) {
        return false;
    }
    *yaw = this->playerChargeYaw;
    *speed = this->playerChargeSpeed;
    return true;
}

// Ran into a wall
void BossGanon2_Player_StopCharge(Actor* thisx, PlayState* play) {
    BossGanon2* this = (BossGanon2*)thisx;

    if (!BossGanon2_IsPlayerGanon(thisx) || (this->actionFunc != BossGanon2_Player_Charge) ||
        (this->playerChargeSpeed < 10.0f)) {
        return;
    }
    Actor_RequestQuakeAndRumble(thisx, play, 6, 20);
    Audio_PlayActorSound2(thisx, NA_SE_EV_STONE_BOUND);
    Audio_PlayActorSound2(thisx, NA_SE_EN_MGANON_DAMAGE);
    BossGanon2_Player_SetupMove(this, play);
}

f32 BossGanon2_Player_GetHeadHeight(Actor* thisx) {
    return BossGanon2_IsPlayerGanon(thisx) ? ((BossGanon2*)thisx)->playerHeadHeight : 0.0f;
}

// While guarding, a large hard shield in front of him, like Ganondorf's cape (see
// BossGanon_Player_UpdateCapeShield). Called right after Link's update.
void BossGanon2_Player_UpdateGuardShield(Actor* thisx, PlayState* play) {
    BossGanon2* this = (BossGanon2*)thisx;
    Player* player = GET_PLAYER(play);
    s16 yaw = player->actor.shape.rot.y;
    f32 sinYaw = Math_SinS(yaw);
    f32 cosYaw = Math_CosS(yaw);
    f32 frontX = player->actor.world.pos.x + (sinYaw * 60.0f);
    f32 frontZ = player->actor.world.pos.z + (cosYaw * 60.0f);
    f32 sideX = cosYaw * 110.0f;
    f32 sideZ = -sinYaw * 110.0f;
    f32 bottom = player->actor.world.pos.y - 10.0f;
    f32 top = player->actor.world.pos.y + this->playerHeadHeight;
    Vec3f topLeft;
    Vec3f topRight;
    Vec3f bottomLeft;
    Vec3f bottomRight;

    topLeft.x = bottomLeft.x = frontX - sideX;
    topLeft.z = bottomLeft.z = frontZ - sideZ;
    topRight.x = bottomRight.x = frontX + sideX;
    topRight.z = bottomRight.z = frontZ + sideZ;
    topLeft.y = topRight.y = top;
    bottomLeft.y = bottomRight.y = bottom;

    player->shieldQuad.base.colMaterial = COLTYPE_METAL;
    Collider_SetQuadVertices(&player->shieldQuad, &topLeft, &topRight, &bottomLeft, &bottomRight);
    CollisionCheck_SetAC(play, &play->colChkCtx, &player->shieldQuad.base);
    CollisionCheck_SetAT(play, &play->colChkCtx, &player->shieldQuad.base);

    Matrix_Push();
    Matrix_Translate(frontX, player->actor.world.pos.y + (this->playerHeadHeight * 0.5f), frontZ, MTXMODE_NEW);
    Matrix_RotateY(BINANG_TO_RAD((s16)(yaw + 0x8000)), MTXMODE_APPLY);
    Matrix_Scale(0.02f, 0.02f, 0.02f, MTXMODE_APPLY); // (at a model's scale, as Link's: see Ganondorf's)
    Matrix_Get(&player->shieldMf);
    Matrix_Pop();
}

// ---- Invasion mode: the player's Ganon on the others' screens ---------------------------------

static void BossGanon2_Player_Forget(BossGanon2* this) {
    sGanonThrown = -1; // (a thrown sword goes with him)
    sGanonHandSeen = false;
    if (sNetGanon == this) {
        sNetGanon = NULL;
    }
}

// Play as Ganondorf (2S2H): the actor (BossGanon2_Player_Init sets his update and draw)
static void GanonGdf_Init(Actor* thisx, PlayState* play) {
    BossGanon2_Player_Init((BossGanon2*)thisx, play);
}

static void GanonGdf_Destroy(Actor* thisx, PlayState* play) {
    BossGanon2* this = (BossGanon2*)thisx;

    SkelAnime_Free(&this->skelAnime, play);
    Collider_DestroyJntSph(play, &this->unk_424);
    Collider_DestroyJntSph(play, &this->unk_444);
    Collider_DestroyCylinder(play, &this->playerCollider);
    BossGanon2_Player_Forget(this);
}

ActorProfile Ganon_Gdf_Profile = {
    /**/ ACTOR_GANON_GDF,
    /**/ ACTORCAT_MISC,
    /**/ FLAGS,
    /**/ GAMEPLAY_KEEP, // his files are read by name from oot.o2r
    /**/ sizeof(BossGanon2),
    /**/ GanonGdf_Init,
    /**/ GanonGdf_Destroy,
    /**/ BossGanon2_Player_Update,
    /**/ BossGanon2_Player_Draw,
};
