// Copyright (c) 2026 Grimsfrost. All rights reserved. See AI-POLICY.md in the Blastwright repository.
#ifndef GDF_COMPAT_H
#define GDF_COMPAT_H

// Play as Ganondorf (2S2H): the Ship of Harkinian mod's code (z_boss_ganon.c, "Play as Ganondorf") is compiled here
// mostly as it is there. This maps the names it uses from Ocarina of Time's engine to Majora's Mask's.

#include "global.h"

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// ------------------------------------------------------------------------------------------------
// Link (Player)
// ------------------------------------------------------------------------------------------------

#define linearVelocity speedXZ       // his speed
#define unk_6AD unk_AA5              // first person / camera modes
#define unk_862 getItemDrawIdPlusOne // the item he holds up

// Ocarina of Time's state flags, by what they mean, as Majora's Mask numbers them
#define PLAYER_STATE1_CLIMBING_LEDGE PLAYER_STATE1_4
#define PLAYER_STATE1_INPUT_DISABLED PLAYER_STATE1_20
#define PLAYER_STATE1_GETTING_ITEM PLAYER_STATE1_400
#define PLAYER_STATE1_HANGING_OFF_LEDGE PLAYER_STATE1_2000
#define PLAYER_STATE1_FIRST_PERSON PLAYER_STATE1_100000
#define PLAYER_STATE1_CLIMBING_LADDER PLAYER_STATE1_200000
#define PLAYER_STATE1_ON_HORSE PLAYER_STATE1_800000
#define PLAYER_STATE1_IN_WATER PLAYER_STATE1_8000000
#define PLAYER_STATE1_IN_ITEM_CS PLAYER_STATE1_10000000
#define PLAYER_STATE1_IN_CUTSCENE PLAYER_STATE1_20000000
#define PLAYER_STATE2_FOOTSTEP PLAYER_STATE2_8
#define PLAYER_STATE2_CRAWLING PLAYER_STATE2_40000
#define PLAYER_STATE2_OCARINA_PLAYING PLAYER_STATE2_USING_OCARINA
#define PLAYER_STATE2_DISABLE_DRAW PLAYER_STATE2_20000000

// ------------------------------------------------------------------------------------------------
// Collision
// ------------------------------------------------------------------------------------------------

#define ColliderInfo ColliderElement
#define COLTYPE_NONE COL_MATERIAL_NONE
#define COLTYPE_HIT3 COL_MATERIAL_HIT3
#define COLTYPE_METAL COL_MATERIAL_METAL
#define ELEMTYPE_UNK0 ELEM_MATERIAL_UNK0
#define ELEMTYPE_UNK2 ELEM_MATERIAL_UNK2
#define ELEMTYPE_UNK6 ELEM_MATERIAL_UNK6
#define TOUCH_NONE ATELEM_NONE
#define TOUCH_ON ATELEM_ON
#define TOUCH_SFX_NORMAL ATELEM_SFX_NORMAL
#define TOUCH_SFX_NONE ATELEM_SFX_NONE
#define BUMP_NONE ACELEM_NONE
#define BUMP_ON ACELEM_ON
#define BUMP_HOOKABLE ACELEM_HOOKABLE

// His voice lines are Ocarina of Time's own (GanondorfVoice.cpp, read from oot.o2r): these ids stand for them, and
// PlayerGdf_PlaySfx plays them (or a Majora's Mask stand-in when they can't be)
#include "2s2h/Enhancements/Modes/GanondorfVoice.h"
#define GDF_VOICE_SFX_BASE 0x7F00
#define GDF_VOICE_SFX(line) (GDF_VOICE_SFX_BASE + (line))

// ------------------------------------------------------------------------------------------------
// Sounds: his magic uses Majora's Mask sounds (Majora's magic, thunder, wind) for now
// ------------------------------------------------------------------------------------------------

#define NA_SE_EN_GANON_LAUGH GDF_VOICE_SFX(GDF_VOICE_LAUGH)
#define NA_SE_EN_GANON_DAMAGE1 GDF_VOICE_SFX(GDF_VOICE_HURT1)
#define NA_SE_EN_GANON_DAMAGE2 GDF_VOICE_SFX(GDF_VOICE_HURT2)
#define NA_SE_EN_GANON_THROW GDF_VOICE_SFX(GDF_VOICE_ATTACK)
#define NA_SE_EN_GANON_THROW_BIG GDF_VOICE_SFX(GDF_VOICE_HEAVY_ATTACK)
#define NA_SE_EN_GANON_AT_RETURN GDF_VOICE_SFX(GDF_VOICE_REBUFF)
#define NA_SE_EN_GANON_THROW_MASIC NA_SE_EN_LAST2_FIRE_OLD
#define NA_SE_EN_GANON_CHARGE_MASIC NA_SE_EN_LAST1_BEAM_OLD
#define NA_SE_EN_GANON_HIT_THUNDER NA_SE_EN_COMMON_THUNDER
#define NA_SE_EN_GANON_SPARK NA_SE_EN_BOSU_SHOCK
#define NA_SE_EN_GANON_FIRE NA_SE_EN_LAST2_FIRE_OLD
#define NA_SE_EN_GANON_WAVE_GND NA_SE_EN_LAST3_ROD_HARD
#define NA_SE_EN_GANON_DARKWAVE NA_SE_EN_LAST1_BEAM_OLD
#define NA_SE_EN_GANON_BIGMASIC NA_SE_EN_LAST1_BEAM_OLD
#define NA_SE_EN_GANON_HIT_GND GDF_VOICE_SFX(GDF_VOICE_STRIKE_GROUND)
#define NA_SE_EN_GANON_HIT_GND_IMP NA_SE_IT_BOMB_EXPLOSION
#define NA_SE_EV_GANON_MANTLE NA_SE_EV_WIND_TRAP
#define NA_SE_EN_FANTOM_FLOAT NA_SE_EN_LAST1_FLOAT_OLD
#define NA_SE_EN_FANTOM_THUNDER NA_SE_EN_COMMON_THUNDER
#define NA_SE_EV_TRIFORCE_MARK NA_SE_EV_TRIFORCE
#define NA_SE_EN_FANTOM_LAUGH NA_SE_EN_GANON_LAUGH
#define NA_SE_EN_FANTOM_DAMAGE2 NA_SE_EN_FANTOM_DAMAGE
#define NA_SE_EN_FANTOM_SPARK NA_SE_EN_GANON_SPARK
#define NA_SE_EN_FANTOM_MASIC2 NA_SE_EN_GANON_THROW_MASIC
#define NA_SE_EN_FANTOM_HIT_THUNDER NA_SE_EN_GANON_HIT_THUNDER
#define NA_SE_EN_FANTOM_FIRE NA_SE_EN_GANON_FIRE

// His animation "objects" (his animations are read by name, see BossGanon_SetAnimationObject)
#define OBJECT_GANON_ANIME1 0
#define OBJECT_GANON_ANIME2 0
#define OBJECT_GANON_ANIME3 0

// ------------------------------------------------------------------------------------------------
// 2Ship
// ------------------------------------------------------------------------------------------------

void FrameInterpolation_RecordOpenChild(const void* a, int b);

// ------------------------------------------------------------------------------------------------
// Engine functions by their Ocarina of Time names
// ------------------------------------------------------------------------------------------------

// Ocarina of Time's atan2 takes (x, y), Majora's Mask's (y, x); 2Ship keeps OoT's as the _XY versions
#define Math_Atan2S Math_Atan2S_XY
#define Math_Atan2F Math_Atan2F_XY
#define Matrix_RotateX Matrix_RotateXF
#define Matrix_RotateY Matrix_RotateYF
#define Matrix_RotateZ Matrix_RotateZF
#define MATRIX_NEWMTX(gfxCtx) Matrix_Finalize(gfxCtx)
#define MATRIX_TOMTX(dest) Matrix_ToMtx(dest)
#define Graph_Alloc(gfxCtx, size) GRAPH_ALLOC(gfxCtx, size)
#define Gfx_SetupDL_25Opa Gfx_SetupDL25_Opa
#define Gfx_SetupDL_25Xlu Gfx_SetupDL25_Xlu
#define SEGMENTED_TO_VIRTUAL(addr) Lib_SegmentedToVirtual((void*)(addr))
#define RADF_TO_BINANG RAD_TO_BINANG
void SkelAnime_InterpFrameTable(s32 limbCount, Vec3s* dst, Vec3s* start, Vec3s* target, f32 weight);

// ------------------------------------------------------------------------------------------------
// Parts of the Ship of Harkinian mod that aren't in this port (yet)
// ------------------------------------------------------------------------------------------------

// Invasion mode (online)
#define GdfInvasion_IsPacified() false
#define GdfInvasion_IsVanished() false
#define GdfInvasion_HandleCButtons(play) false
#define GdfInvasion_PayAttack(...) true
#define GdfInvasion_DummyClientId(actor) 0
#define GdfInvasion_CanHurtLinks() false
#define GdfInvasion_CanHurtLink(...) false
#define GdfInvasion_CanAct() true
#define GdfInvasion_BallHitGanondorf(...) false
// The organ and his songs, the dance, the strut's song, killing NPCs
#define GanondorfSongs_IsOcarinaOut() \
    ((gPlayState != NULL) && (GET_PLAYER(gPlayState)->stateFlags2 & PLAYER_STATE2_USING_OCARINA))
#define GanondorfKills_IsEnabled() false

// PlayAsGanondorf.cpp
s32 PlayAsGanondorf_KeepItems(void);
s32 PlayAsGanondorf_IsSprinting(void);
s32 PlayAsGanondorf_IsLevitating(void);
s32 PlayAsGanondorf_UseOrganOcarina(void);
s32 PlayAsGanondorf_OrganButtonPressed(void);
s32 PlayAsGanondorf_IsGanonOut(struct PlayState* play);
s32 PlayAsGanondorf_IsCrawlFlame(struct PlayState* play, struct Player* player);
void FrameInterpolation_RecordCloseChild(void);


// ------------------------------------------------------------------------------------------------
// Added with the full port (v1.82 of the Ship of Harkinian mod)
// ------------------------------------------------------------------------------------------------

#include "gdf_oot_extra.h"

// More sounds, Majora's Mask stand-ins (or his own voice)
#define NA_SE_EN_FANTOM_ATTACK GDF_VOICE_SFX(GDF_VOICE_ATTACK)
#define NA_SE_EN_FANTOM_DEAD GDF_VOICE_SFX(GDF_VOICE_DYING)
#define NA_SE_EN_FANTOM_ST_LAUGH NA_SE_EN_GANON_LAUGH
#define NA_SE_EN_GANON_DEAD GDF_VOICE_SFX(GDF_VOICE_DYING)
#define NA_SE_EN_GANON_DOWN GDF_VOICE_SFX(GDF_VOICE_HURT2)
#define NA_SE_EN_GANON_DARKWAVE_M NA_SE_EN_LAST1_BEAM_OLD
#define NA_SE_IT_SWORD_PICKOUT_GANON NA_SE_IT_SWORD_PICKOUT
#define NA_SE_EN_DARUNIA_HIT_BREAST NA_SE_EN_IRONNACK_WALK
#define NA_SE_EV_STONE_BOUND NA_SE_EV_ROCK_BROKEN
#define NA_SE_EV_SHIP_BELL NA_SE_EV_ROCK_BROKEN
// His organ theme: Majora's Mask has no Ganondorf's theme; Majora's Theme plays instead (organ.mm_theme: another)
#define NA_BGM_GANON_TOWER ((u16)GdfTune("organ.mm_theme", (f32)NA_BGM_MAJORAS_THEME))
#define NA_BGM_NATURE_AMBIENCE NA_BGM_AMBIENCE
#define NA_BGM_STOP NA_BGM_DISABLED

// Ocarina of Time's actors that aren't in Termina: ids no actor has (comparisons with them are simply false)
#define ACTOR_BOSS_GANON 0x7FF0
#define ACTOR_BOSS_GANON2 ACTOR_GANON_GDF // his Ganon form (ovl_Ganon_Gdf)
#define ACTOR_BG_SPOT06_OBJECTS 0x7FF2
#define ACTOR_EN_HEISHI1 0x7FF3
#define ACTOR_EN_GELDB 0x7FF4
#define ACTOR_EN_FHG_FIRE 0x7FF5
#define ACTOR_DOOR_TOKI 0x7FF6
#define ACTOR_DOOR_GERUDO 0x7FF7
#define ACTOR_BG_TOKI_SWD 0x7FF8
#define ACTOR_BG_SPOT02_OBJECTS 0x7FF9
#define ACTOR_BG_PO_EVENT 0x7FFA

// The game's sword trail effects (z_effect.c's count)
#define TOTAL_EFFECT_COUNT (3 + 25 + 3 + 15)

// The light ball's lens flare: Majora's Mask has the same one, by other names
#define gCustomLensFlareOn gCustomLensFlare1On
#define gCustomLensFlarePos gCustomLensFlare1Pos
#define gLensFlareScale D_801F4E44
#define gLensFlareColorIntensity D_801F4E48
#define gLensFlareScreenFillAlpha D_801F4E4C

// The Gerudo intro (Ocarina of Time's opening, not in this port): what it asks of him, always nothing
typedef enum {
    GDF_CSPOSE_NONE,
    GDF_CSPOSE_WINDOW,
    GDF_CSPOSE_TABLE,
    GDF_CSPOSE_RAISE,
    GDF_CSPOSE_LETTER,
    GDF_CSPOSE_CROSSED,
    GDF_CSPOSE_HAND
} GdfCsPose;
typedef struct {
    u8 active, pose, openHand, laugh, hideAll, showLink;
    f32 headYaw, headPitch, handGlow;
    struct Actor* horse;
    u8 voidAlpha;
    f32 goldLight;
    Vec3f goldPos;
    f32 triforceScale;
    Vec3f triforcePos;
    s16 triforceYaw;
    u8 triforceAlpha, tableOn;
    Vec3f tablePos;
    s16 tableYaw;
    u8 stoneOn;
    f32 stoneU, stoneV, stoneDrop;
    u8 letterOn, sealBroken, ocarinaOn;
    Vec3f ocarinaPos, cameraEye;
} GdfIntroCs;
static GdfIntroCs gGdfIntroCs;

// The thrown characters' ragdolls (GanondorfRagdoll.cpp)
#define GDF_RAGDOLL_SLOTS 5

// Invasion mode (online): off
#define GDF_INVASION_OFF 0

// Engine functions Ocarina of Time names differently (or doesn't have)
#define Actor_UpdateVelocityXYZ Actor_UpdateVelocityWithoutGravity
#ifndef GDF_SFX_ROUTE
#define Audio_PlaySfxGeneral GdfSfx_General
#endif
#define Audio_QueueSeqCmd AudioSeq_QueueSeqCmd
#ifndef GDF_SFX_ROUTE
#define Audio_StopSfxByPosAndId GdfSfx_StopByPosAndId
#endif
#define EffectSsHitMark_SpawnFixedScale EffectSsHitmark_SpawnFixedScale
#define EffectSsKiraKira_SpawnDispersed EffectSsKirakira_SpawnDispersed
#define Matrix_MtxFToZYXRotS Matrix_MtxFToZYXRot
#define Play_CameraSetAtEye Play_SetCameraAtEye
#define Play_CameraSetFov Play_SetCameraFov
#ifndef GDF_SFX_ROUTE // (GanondorfOotSfxRoute.c: the real ones)
#define Sfx_PlaySfxAtPos GdfSfx_AtPos
#define Sfx_PlaySfxCentered GdfSfx_Centered
#define Audio_PlaySfx_AtPos GdfSfx_AtPos
#define Audio_PlaySfx GdfSfx_Centered
#endif
#define func_80077D10 Lib_GetControlStickData
#define func_800FA0B4 AudioSeq_GetActiveSeqId
#define DEGF_TO_BINANG DEG_TO_BINANG
void FrameInterpolation_RecordSkinnedLimb(const void* key, void* dest, u32 vtxCount); // (his cape at the display's frame rate)
#define CVAR_ENHANCEMENT(var) "gEnhancements." var
// No tunics in Termina: his Goron and Zora Tunic looks (the Iron Knuckle armour, Phantom Ganon) never come on
#define CUR_EQUIP_VALUE(equip) 0
// Ocarina of Time's EffectSsDeadDb_Spawn: scale, its step, prim colour, env colour, (unused), life, (sound)
static inline void GdfDeadDb_Oot(struct PlayState* play, Vec3f* pos, Vec3f* vel, Vec3f* accel, s16 scale, s16 scaleStep,
                                 s16 pr, s16 pg, s16 pb, s16 pa, s16 er, s16 eg, s16 eb, s16 unused, s16 life,
                                 s16 sound) {
    Color_RGBA8 prim = { (u8)pr, (u8)pg, (u8)pb, (u8)pa };
    Color_RGBA8 env = { (u8)er, (u8)eg, (u8)eb, 255 };

    (void)unused;
    (void)sound;
    EffectSsDeadDb_Spawn(play, pos, vel, accel, &prim, &env, scale, scaleStep, life);
}

// His sounds are Ocarina of Time's (GanondorfOotSfx.cpp, from oot.o2r): the sound functions his code calls go through
// these (GanondorfOotSfxRoute.c), which play the Ocarina of Time sound for his ids and pass the rest on
void GdfSfx_General(u16 sfxId, Vec3f* pos, u8 token, f32* freqScale, f32* volume, s8* reverbAdd);
void GdfSfx_AtPos(Vec3f* pos, u16 sfxId);
void GdfSfx_Centered(u16 sfxId);
void GdfSfx_StopByPosAndId(Vec3f* pos, u16 sfxId);
void GdfSfx_AtWorldPos(PlayState* play, Vec3f* worldPos, u32 duration, u16 sfxId);
#ifndef GDF_SFX_ROUTE
#define SoundSource_PlaySfxAtFixedWorldPos GdfSfx_AtWorldPos
#endif
s32 GdfSfx_Route(u16 sfxId, Vec3f* pos, f32 freq, f32 volume);
#include "gdf_oot_sfx.h"

// Everything his code calls from elsewhere, declared: C would take an undeclared function to return an int, and on
// Windows a pointer or a float passed back as one comes out wrong (24 Dec: the organ's display list pointer cut to 32
// bits crashed the game, and every tuning value came back as garbage)
#include <stdio.h>
#include "2s2h/Enhancements/Modes/GanondorfTuning.h"
#include "2s2h/Enhancements/Modes/GanondorfSword.h"
#include "2s2h/Enhancements/Modes/GanondorfTrident.h"
#include "2s2h/Enhancements/Modes/GanondorfRagdoll.h"
#include "2s2h/Enhancements/Modes/GanondorfDance.h"
Gfx* ResourceMgr_LoadGfxByName(const char* path);
char* ResourceMgr_LoadTexOrDListByName(const char* filePath);
Vtx* ResourceMgr_LoadVtxByName(char* path);
void Gfx_RegisterBlendedTexture(const char* name, u8* mask, u8* replacement);
void Gfx_UnregisterBlendedTexture(const char* name);
void Gfx_TextureCacheDelete(const uint8_t* texAddr);
void SkelAnime_GetFrameData(AnimationHeader* animation, s32 frame, s32 limbCount, Vec3s* frameTable);
void EnGanonMant_SetWear(f32 wear);
s32 GanondorfSongs_IsSongPlaying(void);
struct EnGanonMant;
s32 GdfHero_Is(Actor* actor);
void GdfHero_StunGanondorf(PlayState* play);
s32 GdfHero_CapeKept(struct EnGanonMant* cape, PlayState* play);
s32 GdfHero_CapePrepare(struct EnGanonMant* cape, PlayState* play);
s32 GdfInvasion_Role(void);
void GdfInvasion_NetGrabEnd(u32 clientId, s32 thrown, s16 yaw);
#define GdfInvasion_CanGrabLink(...) false
s32 PlayAsGanondorf_GanonSuperArmor(PlayState* play);
f32 PlayAsGanondorf_GetRunSpeedFactor(PlayState* play, Player* player);
s32 PlayAsGanondorf_ShouldKickDoors(void);
void PlayAsGanondorf_StartLevitating(void);
s32 PlayAsGanondorf_IsGanonOut(PlayState* play);
s32 Player_GdfTakeOutOcarina(PlayState* play);
// Ocarina of Time draws a flex skeleton with this
#define SkelAnime_DrawSkeletonOpa(play, skelAnime, overrideLimbDraw, postLimbDraw, actor)                             \
    SkelAnime_DrawFlexOpa(play, (skelAnime)->skeleton, (skelAnime)->jointTable, (skelAnime)->dListCount,             \
                          overrideLimbDraw, postLimbDraw, actor)

#endif
