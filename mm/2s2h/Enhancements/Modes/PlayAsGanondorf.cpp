// Play as Ganondorf
//
// Replaces Link with Ganondorf from Ocarina of Time (ACTOR_PLAYER_GDF, z_player_gdf.c), ported from the Ship of
// Harkinian mod (Blastwright, "Play as Ganondorf").
//
// Majora's Mask has no Ganondorf, so his model and animations come from the player's own Ocarina of Time archive
// (oot.o2r, made by Ship of Harkinian from their own ROM). Nothing from it is in this repository. Only his own files
// are taken from it (see sGdfPrefixes): mounting the whole archive would replace Majora's Mask's gameplay_keep,
// icons and every other file with the same path, and 2Ship refuses archives of another game anyway.
//
// Link is still there underneath, like in Play as Majora: he stays invisible and keeps handling walking, collision,
// doors, ladders, loading zones and the camera, while Ganondorf follows him. Ganondorf himself (his walk, moves,
// magic and cape) is the Ship of Harkinian mod's code (z_boss_ganon.c), compiled here as ovl_Player_Gdf.
//
// This file:
//  - finds oot.o2r and mounts Ganondorf's files from it (GanondorfArchive),
//  - spawns Ganondorf next to Link (again after every scene change) and removes him when the option is turned off,
//  - hides Link and his shadow while Ganondorf is shown, and takes his buttons for Ganondorf's moves,
//  - his levitation (L up, Z down) and sprint (hold A), and his run speed.

#include <filesystem>
#include <spdlog/spdlog.h>
#include <libultraship/bridge/consolevariablebridge.h>
#include <ship/Context.h>
#include <ship/resource/ResourceManager.h>
#include <ship/resource/archive/ArchiveManager.h>
#include <ship/resource/archive/Archive.h>
#include <ship/resource/archive/O2rArchive.h>
#include "2s2h/BenPort.h"
#include "2s2h/GameInteractor/GameInteractor.h"
#include "2s2h/ShipInit.hpp"
#include "GanondorfVoice.h"
#include "GanondorfOotSfx.h"
#include "GanondorfTuning.h"
#include <SDL2/SDL.h>
#include "2s2h/BenGui/Notification.h"

extern "C" {
#include "variables.h"

// ovl_Player_Gdf (its header maps Ocarina of Time names onto Majora's Mask's, so it's kept out of here)
#define GDF_PARAMS_PLAYER 0x10
s32 PlayerGdf_IsHidden(Actor* thisx);
s32 PlayerGdf_CanAct(Actor* thisx);
s32 BossGanon_Player_IsBusy(Actor* thisx);
s32 BossGanon_Player_InStance(void);
s32 BossGanon_Player_CanAct(Actor* thisx);
s32 BossGanon_Player_IsHidden(Actor* thisx);
s32 BossGanon_Player_IsCapeUp(Actor* thisx);
void BossGanon_Player_UpdateCapeShield(Actor* thisx, PlayState* play);
s32 BossGanon_Player_TryBreakKick(Actor* thisx, PlayState* play);
s32 BossGanon_Player_SuperArmored(void);
s32 BossGanon_Player_IsHolding(void);

// ovl_Ganon_Gdf: his Ganon form
#define GANON2_PARAMS_PLAYER 0x10
s32 BossGanon2_Player_IsBusy(Actor* thisx);
s32 BossGanon2_Player_IsHidden(Actor* thisx);
s32 BossGanon2_Player_IsGuarding(Actor* thisx);
s32 BossGanon2_Player_CanAct(Actor* thisx);
s32 BossGanon2_Player_IsGanonForm(Actor* thisx);
s32 BossGanon2_Player_IsReverting(Actor* thisx);
void BossGanon2_Player_StartRevert(Actor* thisx, PlayState* play);
void BossGanon2_Player_Remove(Actor* thisx, PlayState* play);
s32 BossGanon2_Player_GetCharge(Actor* thisx, s16* yaw, f32* speed);
void BossGanon2_Player_StopCharge(Actor* thisx, PlayState* play);
void BossGanon2_Player_UpdateGuardShield(Actor* thisx, PlayState* play);
f32 BossGanon2_Player_GetHeadHeight(Actor* thisx);
s32 BossGanon2_Player_TailStunned(void);
}

#define CVAR_PLAY_AS_GANONDORF(var) "gModes.PlayAsGanondorf." var
#define CVAR_ENABLED_NAME CVAR_PLAY_AS_GANONDORF("Enabled")
#define CVAR_ENABLED CVarGetInteger(CVAR_ENABLED_NAME, 0)

// ------------------------------------------------------------------------------------------------
// Ganondorf's files from oot.o2r
// ------------------------------------------------------------------------------------------------

// Everything of his that the port uses. None of these paths exist in Majora's Mask.
static const char* sGdfPrefixes[] = {
    "objects/object_ganon/",        // his model, eyes, light balls, magic
    "objects/object_ganon_anime1/", // boss fight animations
    "objects/object_ganon_anime2/", // more of them (stand, idle, block, magic, ...)
    "objects/object_ganon_anime3/", // the organ and the tower collapse
    "objects/object_gndd/",         // young Ganondorf from the cutscenes: his walk is retargeted
    "objects/object_gnd/",          // Phantom Ganon (skin)
    "objects/object_ganon2/",       // Ganon (transformation)
    "overlays/ovl_En_Ganon_Mant/",  // his cape's texture
    "overlays/ovl_Boss_Ganon/",     // light ball, lightning and vortex models
    "overlays/ovl_Boss_Ganon2/",    // Ganon's effects
    "overlays/ovl_En_Ganon_Organ/", // his organ (L3)
    "objects/object_fd/",           // the Fire Mantle's mane (Volvagia's)
    "objects/object_tw/",           // the Ice and Fire Mantles' sparkle (Twinrova's)
    "objects/object_spot00_objects/", // the mantles' clasp chain (the drawbridge's)
    "objects/object_horse_ganon/",  // his black horse (Epona drawn as it)
    // (not object_ik or object_ma1, his Iron Knuckle armour and Malon's locket: Majora's Mask has objects by those
    // names, and the looks they're for come with Ocarina of Time's tunics, which Termina hasn't got)
};

static bool IsGanondorfFile(const std::string& path) {
    for (const char* prefix : sGdfPrefixes) {
        if (path.rfind(prefix, 0) == 0) {
            return true;
        }
    }
    return false;
}

// Ocarina of Time files his looks and magic also draw from, in folders Majora's Mask has too (by the same name, with
// other files in them) or doesn't: only the files Majora's Mask hasn't got are taken (his Din's Fire sphere, the fire
// and light arrows' materials, the Iron Knuckle armour, Malon's locket, the Poe seller's lantern, the Kokiri Sword,
// the tower's floor), so none of its own are replaced
static const char* sGdfSharedPrefixes[] = {
    "overlays/ovl_Magic_Fire/", "overlays/ovl_Arrow_Fire/", "overlays/ovl_Arrow_Light/", "objects/object_ik/",
    "objects/object_ma1/",      "objects/object_ps/",       "objects/object_gi_sword_1/",
    "scenes/nonmq/ganontika_scene/",
};

static bool IsSharedFile(const std::string& path) {
    for (const char* prefix : sGdfSharedPrefixes) {
        if (path.rfind(prefix, 0) == 0) {
            return !Ship::Context::GetRawInstance()->GetResourceManager()->GetArchiveManager()->HasFile(path);
        }
    }
    return false;
}

// oot.o2r seen through a filter: only Ganondorf's files are listed, and it has no game version (it isn't a game
// archive here, just a source of files), so the archive manager takes it next to mm.o2r
class GanondorfArchive : public Ship::Archive {
  public:
    GanondorfArchive(const std::string& path) : Ship::Archive(path) {
    }

    bool Open() override {
        mInner = std::make_shared<Ship::O2rArchive>(GetPath());
        if (!mInner->Open()) {
            mInner = nullptr;
            return false;
        }
        size_t count = 0;
        for (auto& [hash, name] : *mInner->ListFiles()) {
            if (IsGanondorfFile(name) || IsSharedFile(name)) {
                IndexFile(name);
                count++;
            }
        }
        SPDLOG_INFO("Play as Ganondorf: {} of Ganondorf's files found in {}", count, GetPath());
        return count > 0;
    }

    bool Close() override {
        bool ok = true;
        if (mInner != nullptr) {
            ok = mInner->Close();
            mInner = nullptr;
        }
        return ok;
    }

    bool WriteFile(const std::string& filename, const std::vector<uint8_t>& data) override {
        return false;
    }

    std::shared_ptr<Ship::File> LoadFile(const std::string& filePath) override {
        if ((mInner == nullptr) || !HasFile(filePath)) {
            return nullptr; // also "version" and "manifest.json": no game version, never rejected
        }
        return mInner->LoadFile(filePath);
    }

    std::shared_ptr<Ship::File> LoadFile(uint64_t hash) override {
        auto files = ListFiles();
        auto it = files->find(hash);
        if ((mInner == nullptr) || (it == files->end())) {
            return nullptr;
        }
        return mInner->LoadFile(it->second);
    }

    // Any file of oot.o2r, listed or not (his voice samples are read from here, not mounted: Majora's Mask's audio
    // directory is loaded whole at startup)
    std::shared_ptr<std::vector<char>> LoadOotFile(const std::string& path) {
        if (mInner == nullptr) {
            return nullptr;
        }
        auto file = mInner->LoadFile(path);
        return (file != nullptr) ? file->Buffer : nullptr;
    }

  private:
    std::shared_ptr<Ship::O2rArchive> mInner;
};

static bool sGdfAssetsMounted = false;
static std::string sGdfArchivePath = "";

static std::string FindOotArchive() {
    // A path set in the menu (or the config file) first, then oot.o2r next to 2ship.o2r / mm.o2r
    std::string path = CVarGetString(CVAR_PLAY_AS_GANONDORF("OotArchive"), "");
    if (!path.empty() && std::filesystem::is_regular_file(path)) {
        return path;
    }
    path = Ship::Context::LocateFileAcrossAppDirs("oot.o2r", appShortName);
    if (!path.empty() && std::filesystem::is_regular_file(path)) {
        return path;
    }
    return "";
}

static void MountGanondorfAssets() {
    if (sGdfAssetsMounted) {
        return;
    }
    std::string path = FindOotArchive();
    if (path.empty()) {
        SPDLOG_WARN("Play as Ganondorf: oot.o2r not found, Ganondorf can't be shown");
        return;
    }

    auto archive = std::make_shared<GanondorfArchive>(path);
    archive->Load();
    if (!archive->IsLoaded()) {
        SPDLOG_ERROR("Play as Ganondorf: no Ganondorf files in {}", path);
        return;
    }
    if (Ship::Context::GetRawInstance()->GetResourceManager()->GetArchiveManager()->AddArchive(archive) == nullptr) {
        SPDLOG_ERROR("Play as Ganondorf: couldn't add {}", path);
        return;
    }
    sGdfAssetsMounted = true;
    sGdfArchivePath = path;

    // His voice lines
    GanondorfVoice_Load([archive](const std::string& file) { return archive->LoadOotFile(file); });
    GanondorfOotSfx_Load([archive](const std::string& file) { return archive->LoadOotFile(file); });
}

extern "C" s32 PlayAsGanondorf_AssetsReady(void) {
    return sGdfAssetsMounted;
}

extern "C" const char* PlayAsGanondorf_ArchivePath(void) {
    return sGdfArchivePath.c_str();
}

// From the menu: look for the archive again (after copying it in, or changing the path)
extern "C" void PlayAsGanondorf_RetryAssets(void) {
    MountGanondorfAssets();
}

// ------------------------------------------------------------------------------------------------
// Ganondorf in the game
// ------------------------------------------------------------------------------------------------

#define GDF_LEVITATE_VERTICAL_SPEED 6.0f

static bool sLinkShadowHidden = false;
static bool sSprinting = false; // holding A on the ground: he sprints
static bool sLevitating = false;
static bool sSoftLanding = false; // let go of the levitation: no fall damage until Link lands
static f32 sLevitateY = 0.0f;
static f32 sLevitateSpeed = 0.0f;

static bool IsEnabled() {
    // (not together with Play as Majora: one of them replaces Link)
    return CVAR_ENABLED && !CVarGetInteger("gModes.PlayAsMajora.Enabled", 0);
}

static Actor* FindPlayerGanon(PlayState* play) {
    for (Actor* actor = play->actorCtx.actorLists[ACTORCAT_MISC].first; actor != NULL; actor = actor->next) {
        if ((actor->id == ACTOR_GANON_GDF) && (actor->params == GANON2_PARAMS_PLAYER) && (actor->update != NULL)) {
            return actor;
        }
    }
    return NULL;
}

static Actor* FindPlayerGanondorf(PlayState* play) {
    for (Actor* actor = play->actorCtx.actorLists[ACTORCAT_MISC].first; actor != NULL; actor = actor->next) {
        if ((actor->id == ACTOR_PLAYER_GDF) && (actor->params == GDF_PARAMS_PLAYER) && (actor->update != NULL)) {
            return actor;
        }
    }
    return NULL;
}

static bool ShouldHideLink(PlayState* play) {
    if (!IsEnabled() || (play == NULL) || !sGdfAssetsMounted) {
        return false;
    }
    Actor* gdf = FindPlayerGanondorf(play);
    if (gdf == NULL) {
        return false;
    }
    Actor* ganon = FindPlayerGanon(play);
    if (ganon != NULL) {
        return !BossGanon2_Player_IsHidden(ganon);
    }
    return !PlayerGdf_IsHidden(gdf);
}

static void SetLinkShadowHidden(Player* player, bool hidden) {
    if (hidden) {
        player->actor.shape.shadowAlpha = 0;
        sLinkShadowHidden = true;
    } else if (sLinkShadowHidden) {
        player->actor.shape.shadowAlpha = 255;
        sLinkShadowHidden = false;
    }
}

extern "C" s32 PlayAsGanondorf_KeepItems(void) {
    return CVarGetInteger(CVAR_PLAY_AS_GANONDORF("KeepItems"), 0);
}

extern "C" s32 PlayAsGanondorf_IsSprinting(void) {
    return sSprinting && IsEnabled();
}

extern "C" s32 PlayAsGanondorf_IsLevitating(void) {
    return sLevitating;
}

// The controller's stick clicks (not N64 buttons): read straight from the controllers
static bool IsControllerButtonHeld(SDL_GameControllerButton button) {
    for (int i = 0; i < SDL_NumJoysticks(); i++) {
        if (!SDL_IsGameController(i)) {
            continue;
        }
        SDL_GameController* controller = SDL_GameControllerFromInstanceID(SDL_JoystickGetDeviceInstanceID(i));
        if ((controller != nullptr) && SDL_GameControllerGetButton(controller, button)) {
            return true;
        }
    }
    return false;
}

static bool IsRightStickClicked() {
    return IsControllerButtonHeld(SDL_CONTROLLER_BUTTON_RIGHTSTICK);
}

// L3 is his ocarina (he has no C-button items): Link takes it out and Ganondorf plays it on his organ, Majora's Mask's
// songs and all (the Song of Time can't be done without)
extern "C" s32 PlayAsGanondorf_UseOrganOcarina(void) {
    return CVarGetInteger(CVAR_PLAY_AS_GANONDORF("OrganOcarina"), 1);
}

// L3 clicked this frame (the same answer for every caller within a frame)
extern "C" s32 PlayAsGanondorf_OrganButtonPressed(void) {
    static u32 sLastFrame = 0xFFFFFFFF;
    static bool sHeld = false;
    static bool sPressed = false;

    if (gPlayState == nullptr) {
        return false;
    }
    if (gPlayState->gameplayFrames != sLastFrame) {
        bool held = CVarGetInteger(CVAR_PLAY_AS_GANONDORF("L3Organ"), 1) &&
                    IsControllerButtonHeld(SDL_CONTROLLER_BUTTON_LEFTSTICK);

        sPressed = held && !sHeld;
        sHeld = held;
        sLastFrame = gPlayState->gameplayFrames;
    }
    return sPressed;
}

// Ganondorf (not Ganon) is out
extern "C" s32 PlayAsGanondorf_IsDorfOut(PlayState* play) {
    return IsEnabled() && (play != NULL) && (FindPlayerGanondorf(play) != NULL) && (FindPlayerGanon(play) == NULL);
}

// The HUD: no C-button items to show (Ganondorf doesn't use them), and no C-buttons: only the organ's (L3)
extern "C" s32 PlayAsGanondorf_HideCItems(PlayState* play) {
    return IsEnabled() && sGdfAssetsMounted && (play != NULL) && (FindPlayerGanondorf(play) != NULL) &&
           !PlayAsGanondorf_KeepItems() && (GdfTune("hud.hide_c_items", 1.0f) != 0.0f);
}

// (as Ganon the C-buttons come back: his moves)
extern "C" s32 PlayAsGanondorf_HideCButtons(PlayState* play) {
    return PlayAsGanondorf_HideCItems(play) && (FindPlayerGanon(play) == NULL);
}

extern "C" s32 PlayAsGanondorf_IsGanonOut(PlayState* play) {
    return IsEnabled() && (play != NULL) && (FindPlayerGanon(play) != NULL);
}

extern "C" s32 PlayAsGanondorf_IsGanonFormOut(PlayState* play) {
    Actor* ganon = (play != NULL) ? FindPlayerGanon(play) : NULL;

    return (ganon != NULL) && BossGanon2_Player_IsGanonForm(ganon) && !BossGanon2_Player_IsReverting(ganon);
}

// Hits don't knock him about: Ganon (ganon.super_armor), or Ganondorf in his magic or his trident's spin
extern "C" s32 PlayAsGanondorf_GanonSuperArmor(PlayState* play) {
    Actor* ganon = (play != NULL) ? FindPlayerGanon(play) : NULL;

    if ((ganon == NULL) && (play != NULL) && BossGanon_Player_SuperArmored()) {
        return true;
    }
    return (ganon != NULL) && (GdfTune("ganon.super_armor", 1.0f) != 0.0f) && BossGanon2_Player_IsGanonForm(ganon) &&
           !BossGanon2_Player_IsReverting(ganon);
}

extern "C" Actor* PlayAsGanondorf_GanonActor(PlayState* play) {
    return (play != NULL) ? FindPlayerGanon(play) : NULL;
}

// He kicks doors: off their hinges as he goes through, and open when they won't open
extern "C" s32 PlayAsGanondorf_ShouldKickDoors(void) {
    return (gPlayState != NULL) && CVarGetInteger(CVAR_PLAY_AS_GANONDORF("DoorKick"), 1) && ShouldHideLink(gPlayState) &&
           (FindPlayerGanon(gPlayState) == NULL);
}

// Epona is drawn as his black horse
extern "C" s32 PlayAsGanondorf_UseGanonHorse(void) {
    return IsEnabled() && sGdfAssetsMounted && CVarGetInteger(CVAR_PLAY_AS_GANONDORF("GanondorfHorse"), 1);
}

extern "C" s32 PlayAsGanondorf_IsCrawlFlame(PlayState* play, Player* player) {
    return false;
}

static f32 GetRunSpeedFactor() {
    return CVarGetFloat(CVAR_PLAY_AS_GANONDORF("RunSpeed"), 1.5f) *
           (sSprinting ? CVarGetFloat(CVAR_PLAY_AS_GANONDORF("SprintSpeed"), 1.5f) : 1.0f);
}

extern "C" f32 PlayAsGanondorf_GetRunSpeedFactor(PlayState* play, Player* player) {
    return GetRunSpeedFactor();
}

extern "C" void PlayAsGanondorf_StartLevitating(void) {
    if (gPlayState == NULL) {
        return;
    }
    Player* player = GET_PLAYER(gPlayState);

    sLevitating = true;
    sSoftLanding = false;
    sLevitateY = player->actor.world.pos.y;
    sLevitateSpeed = 0.0f;
}

static void StopLevitating() {
    if (sLevitating) {
        sLevitating = false;
        sSoftLanding = true;
    }
}

// L rises, Z sinks, neither hovers in place. The stick moves him like running on the ground. Runs after Link's own
// update, so it overrides his falling every frame.
static void UpdateLevitation(PlayState* play, Player* player, Actor* gdf) {
    Input* input = &play->state.input[0];
    bool up = CHECK_BTN_ALL(input->cur.button, BTN_L);
    bool down = CHECK_BTN_ALL(input->cur.button, BTN_Z);
    bool notAllowed = (player->stateFlags1 &
                       (PLAYER_STATE1_200000 | PLAYER_STATE1_2000 | PLAYER_STATE1_4 | PLAYER_STATE1_DEAD |
                        PLAYER_STATE1_20000000 | PLAYER_STATE1_TALKING | PLAYER_STATE1_800000 | PLAYER_STATE1_400 |
                        PLAYER_STATE1_10000000 | PLAYER_STATE1_CARRYING_ACTOR | PLAYER_STATE1_8000000)) ||
                      (player->stateFlags2 & PLAYER_STATE2_40000) || PlayerGdf_IsHidden(gdf);

    if (!CVarGetInteger(CVAR_PLAY_AS_GANONDORF("Levitate"), 1)) {
        notAllowed = true;
    }

    if (!sLevitating) {
        if (up && !notAllowed && PlayerGdf_CanAct(gdf)) {
            sLevitating = true;
            sSoftLanding = false;
            sLevitateY = player->actor.world.pos.y;
            sLevitateSpeed = player->speedXZ;
        } else {
            // He floats back down after letting go, no fall damage
            if (sSoftLanding) {
                if (player->actor.bgCheckFlags & BGCHECKFLAG_GROUND) {
                    sSoftLanding = false;
                } else {
                    player->fallStartHeight = (s16)player->actor.world.pos.y;
                    player->fallDistance = 0;
                }
            }
            return;
        }
    }

    if (notAllowed) {
        StopLevitating();
        return;
    }

    // Up and down
    if (up && !down) {
        sLevitateY += GDF_LEVITATE_VERTICAL_SPEED;
    } else if (down && !up) {
        sLevitateY -= GDF_LEVITATE_VERTICAL_SPEED;

        // Landed: Link takes over on the ground again
        if ((player->actor.floorHeight > BGCHECK_Y_MIN + 1.0f) && (sLevitateY <= player->actor.floorHeight)) {
            player->actor.world.pos.y = player->actor.floorHeight;
            player->actor.velocity.y = 0.0f;
            StopLevitating();
            return;
        }
    }

    // Around, like running: camera-relative stick, as Link on the ground
    f32 stickMagnitude;
    s16 stickAngle;
    Lib_GetControlStickData(&stickMagnitude, &stickAngle, input);

    if (BossGanon_Player_IsBusy(gdf) || (stickMagnitude < 8.0f)) {
        stickMagnitude = 0.0f;
    }

    f32 targetSpeed = (stickMagnitude / 60.0f) * 6.0f * GetRunSpeedFactor();
    Math_StepToF(&sLevitateSpeed, targetSpeed, (targetSpeed > sLevitateSpeed) ? 1.5f : 2.0f);

    // Locked on (Z-targeting): he keeps facing the target and the stick moves him around it; otherwise he turns
    // toward where he goes
    static s16 sMoveYaw = 0;
    Actor* target = player->focusActor;
    bool strafing = (target != NULL) && (player->stateFlags1 & PLAYER_STATE1_Z_TARGETING);

    if (strafing) {
        Math_ScaledStepToS(&player->actor.shape.rot.y, Actor_WorldYawTowardActor(&player->actor, target), 0x1800);
        if (stickMagnitude > 0.0f) {
            sMoveYaw = (s16)(Camera_GetInputDirYaw(GET_ACTIVE_CAM(play)) + stickAngle);
        }
    } else {
        if (stickMagnitude > 0.0f) {
            s16 worldYaw = (s16)(Camera_GetInputDirYaw(GET_ACTIVE_CAM(play)) + stickAngle);
            Math_ScaledStepToS(&player->actor.shape.rot.y, worldYaw, 0x1800);
        }
        sMoveYaw = player->actor.shape.rot.y;
    }
    player->yaw = player->actor.world.rot.y = player->actor.shape.rot.y;

    // Hovering idle, he drifts as the boss does in his fight: forward, back, left and right on two slow waves that
    // never quite repeat, bobbing on a third. It fades in once the stick and L/Z are let go, and out when he's steered
    // (only the change in the drift moves him, so there's never a jump). levitate.drift / _bob / _speed / _on
    static f32 sDriftW = 0.0f;
    static f32 sDriftT = 0.0f;
    static Vec3f sDriftPrev = { 0.0f, 0.0f, 0.0f };
    static u32 sDriftFrame = 0;
    Vec3f drift = { 0.0f, 0.0f, 0.0f };
    if (play->gameplayFrames != sDriftFrame + 1) {
        sDriftW = 0.0f;
        sDriftPrev = drift;
    }
    sDriftFrame = play->gameplayFrames;
    {
        bool idle = (stickMagnitude == 0.0f) && !up && !down && (sLevitateSpeed < 0.5f);

        Math_StepToF(&sDriftW, (idle && (GdfTune("levitate.drift_on", 1.0f) != 0.0f)) ? 1.0f : 0.0f,
                     idle ? 0.02f : 0.06f);
        sDriftT += GdfTune("levitate.drift_speed", 0.6f);
        if (sDriftW > 0.0f) {
            f32 w = sDriftW * sDriftW * (3.0f - 2.0f * sDriftW);
            f32 r = GdfTune("levitate.drift", 20.0f) * w;

            drift.x = Math_SinS((s16)(sDriftT * 1280.0f)) * r;
            drift.z = Math_CosS((s16)(sDriftT * 1792.0f)) * r;
            drift.y = Math_SinS((s16)(sDriftT * 1500.0f)) * GdfTune("levitate.drift_bob", 6.0f) * w;
        }
    }

    player->actor.world.pos.x += Math_SinS(sMoveYaw) * sLevitateSpeed + (drift.x - sDriftPrev.x);
    player->actor.world.pos.z += Math_CosS(sMoveYaw) * sLevitateSpeed + (drift.z - sDriftPrev.z);
    sLevitateY += drift.y - sDriftPrev.y;
    sDriftPrev = drift;
    player->actor.world.pos.y = sLevitateY;

    // Walls and ceilings still stop him
    Actor_UpdateBgCheckInfo(play, &player->actor, 26.0f, 18.0f, Player_GetHeight(player),
                            UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_2);
    sLevitateY = player->actor.world.pos.y;

    // Link's own falling does nothing while levitating
    player->speedXZ = 0.0f;
    player->actor.speed = 0.0f;
    player->actor.velocity.x = player->actor.velocity.y = player->actor.velocity.z = 0.0f;
    player->fallStartHeight = (s16)player->actor.world.pos.y;
    player->fallDistance = 0;
}

// ------------------------------------------------------------------------------------------------
// His Ganon form (D-Pad Right): ovl_Ganon_Gdf, the Ship of Harkinian mod's z_boss_ganon2.c player mode
// ------------------------------------------------------------------------------------------------

static bool sWantGanon = false;        // Ganon stays Ganon into the next area (if it allows him)
static bool sGanonMusic = false;
static bool sGanonMusicNewArea = false;
static u16 sPrevBgm = NA_BGM_DISABLED;
static s16 sPrevBgmScene = -1;
static bool sCapeShielding = false;

static bool IsGanonFormEnabled() {
    return CVarGetInteger(CVAR_PLAY_AS_GANONDORF("GanonForm"), 1) != 0;
}

// Ganon is too big for houses, shops, grottos and other interiors: under the open sky, in the temples and in the
// boss rooms he fits (ganon.anywhere: everywhere)
static bool IsGanonAllowedHere(PlayState* play) {
    if (GdfTune("ganon.anywhere", 0.0f) != 0.0f) {
        return true;
    }
    if ((play->skyboxId == SKYBOX_NORMAL_SKY) && !play->envCtx.skyboxDisabled) {
        return true;
    }
    switch (play->sceneId) {
        case SCENE_MITURIN:
        case SCENE_HAKUGIN:
        case SCENE_SEA:
        case SCENE_INISIE_N:
        case SCENE_INISIE_R:
        case SCENE_MITURIN_BS:
        case SCENE_HAKUGIN_BS:
        case SCENE_SEA_BS:
        case SCENE_INISIE_BS:
        case SCENE_LAST_BS:
        case SCENE_CASTLE:
        case SCENE_IKNINSIDE:
        case SCENE_SOUGEN:
            return true;
        default:
            return false;
    }
}

// A battle theme while Ganon is out (Majora's Mask's: ganon.mm_theme, Majora's Wrath by default), then the area's
// music again
static void PlayAreaMusic(PlayState* play) {
    if (play->sceneSequences.seqId != NA_BGM_GENERAL_SFX) {
        AudioSeq_QueueSeqCmd(((u32)SEQ_PLAYER_BGM_MAIN << 24) | play->sceneSequences.seqId);
    } else {
        Audio_PlayAmbience(play->sceneSequences.ambienceId);
    }
}

static void UpdateGanonMusic(PlayState* play, bool on) {
    u16 theme = (u16)GdfTune("ganon.mm_theme", (f32)NA_BGM_MAJORAS_WRATH);

    if (on && (!sGanonMusic || sGanonMusicNewArea)) {
        u16 current = AudioSeq_GetActiveSeqId(SEQ_PLAYER_BGM_MAIN);

        sPrevBgm = (sGanonMusic || ((current & 0xFF) == theme)) ? theme : current;
        sPrevBgmScene = play->sceneId;
        AudioSeq_QueueSeqCmd(((u32)SEQ_PLAYER_BGM_MAIN << 24) | theme);
        sGanonMusic = true;
    } else if (!on && sGanonMusic) {
        sGanonMusic = false;
        if (((sPrevBgm & 0xFF) == theme) || (sPrevBgmScene != play->sceneId) || (sPrevBgm == NA_BGM_DISABLED) ||
            ((sPrevBgm & 0xFF) == 0xFF)) {
            PlayAreaMusic(play);
        } else {
            AudioSeq_QueueSeqCmd(((u32)SEQ_PLAYER_BGM_MAIN << 24) | sPrevBgm);
        }
    }
    sGanonMusicNewArea = false;
}

// D-Pad Right: Ganondorf transforms into Ganon (standing on the ground), and Ganon turns back. Ganon comes back right
// away in the next area if it allows him.
static void UpdateGanon(PlayState* play, Player* player, Actor* dorf) {
    Actor* ganon = FindPlayerGanon(play);
    Input* input = &play->state.input[0];
    bool toggle = CHECK_BTN_ALL(input->press.button, BTN_DRIGHT) && (play->pauseCtx.state == 0);

    if (!IsGanonFormEnabled() || !IsGanonAllowedHere(play)) {
        if (ganon != NULL) {
            BossGanon2_Player_Remove(ganon, play);
        }
        sWantGanon = false;
        UpdateGanonMusic(play, false);
        return;
    }
    if (ganon == NULL) {
        bool canTransform = BossGanon_Player_CanAct(dorf) && !BossGanon_Player_IsHidden(dorf) && !sLevitating &&
                            (player->actor.bgCheckFlags & BGCHECKFLAG_GROUND) &&
                            !(player->stateFlags1 & PLAYER_STATE1_800000) &&
                            !(player->stateFlags2 & PLAYER_STATE2_USING_OCARINA);

        if (!sWantGanon) {
            UpdateGanonMusic(play, false);
        }
        // Not on horseback (he comes back once Link gets off). home.rot.z = 1: already Ganon (a new area)
        if ((sWantGanon && !(player->stateFlags1 & PLAYER_STATE1_800000)) || (toggle && canTransform)) {
            Actor_Spawn(&play->actorCtx, play, ACTOR_GANON_GDF, player->actor.world.pos.x, player->actor.world.pos.y,
                        player->actor.world.pos.z, 0, player->actor.shape.rot.y, sWantGanon ? 1 : 0,
                        GANON2_PARAMS_PLAYER);
            sGanonMusicNewArea = sWantGanon;
            sWantGanon = true;
            StopLevitating();
            sSoftLanding = false;
        }
        return;
    }

    UpdateGanonMusic(play, BossGanon2_Player_IsGanonForm(ganon));
    if (BossGanon2_Player_IsReverting(ganon)) {
        sWantGanon = false;
    } else if (toggle && BossGanon2_Player_CanAct(ganon)) {
        BossGanon2_Player_StartRevert(ganon, play);
        sWantGanon = false;
    }

    // Charging: Ganon pulls Link along until a wall stops him
    s16 chargeYaw;
    f32 chargeSpeed;
    if (BossGanon2_Player_GetCharge(ganon, &chargeYaw, &chargeSpeed) && (chargeSpeed > 0.0f)) {
        player->actor.shape.rot.y = player->actor.world.rot.y = player->yaw = chargeYaw;
        player->actor.world.pos.x += Math_SinS(chargeYaw) * chargeSpeed;
        player->actor.world.pos.z += Math_CosS(chargeYaw) * chargeSpeed;
        player->speedXZ = 0.0f;
        Actor_UpdateBgCheckInfo(play, &player->actor, 26.0f, 18.0f, Player_GetHeight(player),
                                UPDBGCHECKINFO_FLAG_1 | UPDBGCHECKINFO_FLAG_4);
        if ((player->actor.bgCheckFlags & BGCHECKFLAG_WALL) &&
            (ABS((s16)(player->actor.wallYaw - chargeYaw + 0x8000)) < 0x3000)) {
            BossGanon2_Player_StopCharge(ganon, play);
        }
    }
}

// His cape held up (R) blocks like Link's shield, and so does Ganon's guard. After Link's update, which resets the
// shield collider and decides whether he's shielding
static void UpdateCapeShield(PlayState* play, Player* player, Actor* dorf) {
    Actor* ganon = (dorf != NULL) ? FindPlayerGanon(play) : NULL;

    if ((ganon != NULL) && BossGanon2_Player_IsGuarding(ganon)) {
        player->stateFlags1 |= PLAYER_STATE1_400000;
        BossGanon2_Player_UpdateGuardShield(ganon, play);
        sCapeShielding = true;
    } else if ((dorf != NULL) && (ganon == NULL) && BossGanon_Player_IsCapeUp(dorf)) {
        player->stateFlags1 |= PLAYER_STATE1_400000;
        BossGanon_Player_UpdateCapeShield(dorf, play);
        sCapeShielding = true;
    } else if (sCapeShielding) {
        player->stateFlags1 &= ~PLAYER_STATE1_400000;
        sCapeShielding = false;
    }
}

// Runs after Link's update every frame, enabled or not, so turning the option off also removes Ganondorf
static void OnLinkUpdate(Actor* actor) {
    PlayState* play = gPlayState;

    if ((play == NULL) || (actor != &GET_PLAYER(play)->actor)) {
        return;
    }

    Player* player = (Player*)actor;
    Actor* gdf = FindPlayerGanondorf(play);

    GanondorfOotSfx_Frame();

    if (!IsEnabled() || !sGdfAssetsMounted || (gSaveContext.gameMode != GAMEMODE_NORMAL)) {
        if (gdf != NULL) {
            Actor_Kill(gdf);
        }
        Actor* ganon = FindPlayerGanon(play);
        if (ganon != NULL) {
            BossGanon2_Player_Remove(ganon, play);
        }
        if (sCapeShielding) {
            player->stateFlags1 &= ~PLAYER_STATE1_400000;
            sCapeShielding = false;
        }
        SetLinkShadowHidden(player, false);
        sLevitating = sSoftLanding = false;
        return;
    }

    if (gdf == NULL) {
        // New area: start on the ground
        sLevitating = sSoftLanding = false;
        Actor_Spawn(&play->actorCtx, play, ACTOR_PLAYER_GDF, player->actor.world.pos.x, player->actor.world.pos.y,
                    player->actor.world.pos.z, 0, player->actor.shape.rot.y, 0, GDF_PARAMS_PLAYER);
        gdf = FindPlayerGanondorf(play);
    }
    if (gdf != NULL) {
        UpdateLevitation(play, player, gdf);
        UpdateGanon(play, player, gdf);
        UpdateCapeShield(play, player, gdf);
    }

    SetLinkShadowHidden(player, ShouldHideLink(play));
}

// Link's buttons while Ganondorf is out: B, R, L, Z, D-pad (and the C-buttons, unless kept) are his moves
static void FilterLinkInput(Input* input) {
    PlayState* play = gPlayState;

    sSprinting = false;
    if (!ShouldHideLink(play)) {
        return;
    }
    Actor* gdf = FindPlayerGanondorf(play);
    Player* player = GET_PLAYER(play);
    Actor* ganon = FindPlayerGanon(play);
    bool busy = (ganon != NULL) ? BossGanon2_Player_IsBusy(ganon) : BossGanon_Player_IsBusy(gdf);

    // B = his light ball, R = block (R + B the ground pound), L = levitate, D-pad Up = taunt.
    // Z still locks on (and sinks him while levitating).
    u16 blocked = BTN_B | BTN_R | BTN_L | BTN_DUP | BTN_DDOWN | BTN_DLEFT; // (D-pad Left: his stances)

    // D-pad Right: Ganon
    if (IsGanonFormEnabled()) {
        blocked |= BTN_DRIGHT;
    }
    // A at a door that won't open (locked, barred, closed at this hour): he kicks it open, and Link doesn't try it
    if ((ganon == NULL) && CHECK_BTN_ALL(input->press.button, BTN_A) && BossGanon_Player_TryBreakKick(gdf, play)) {
        input->cur.button &= ~BTN_A;
        input->press.button &= ~BTN_A;
    }
    // Ganon's claws hold no items: the C-buttons are his moves
    if (ganon != NULL) {
        blocked |= BTN_CLEFT | BTN_CDOWN | BTN_CRIGHT;
    }

    // No C-button items for him (their icons are hidden; the ocarina is on L3). The C-buttons still play the
    // ocarina's notes, and answer the game's own prompts
    if (!PlayAsGanondorf_KeepItems() && !(player->stateFlags2 & PLAYER_STATE2_USING_OCARINA) &&
        (play->msgCtx.msgMode == MSGMODE_NONE)) {
        blocked |= BTN_CLEFT | BTN_CDOWN | BTN_CRIGHT;
    }

    // R + R3: the right stick switches between his C-button skills and the game's own free-look camera. With the
    // camera on it, the C-buttons do nothing (turning the camera fires none of his skills), except where the game
    // needs them (the ocarina's notes, its prompts)
    bool rHeld = CHECK_BTN_ALL(play->state.input[0].cur.button, BTN_R);
    {
        static bool sR3Was = false;
        static bool sInit = false;
        static bool sFreecam = false;
        bool r3 = IsRightStickClicked();

        if (!sInit) {
            sFreecam = CVarGetInteger("gEnhancements.Camera.FreeLook.Enable", 0) != 0;
            sInit = true;
        }
        if (r3 && !sR3Was && rHeld && (GdfTune("camera.r_r3_freecam", 1.0f) != 0.0f)) {
            sFreecam = !sFreecam;
            CVarSetInteger("gEnhancements.Camera.FreeLook.Enable", sFreecam ? 1 : 0);
            Audio_PlaySfx(sFreecam ? NA_SE_SY_CAMERA_ZOOM_UP : NA_SE_SY_CAMERA_ZOOM_DOWN);
            if (sFreecam) {
                Notification::Emit({ .message = "Free Cam Activated" });
            }
        }
        sR3Was = r3;
        if (sFreecam && !(player->stateFlags2 & PLAYER_STATE2_USING_OCARINA) &&
            (play->msgCtx.msgMode == MSGMODE_NONE)) {
            const u16 c = BTN_CLEFT | BTN_CDOWN | BTN_CRIGHT | BTN_CUP;

            blocked |= c;
            play->state.input[0].cur.button &= ~c; // (Ganondorf's own update reads this one)
            play->state.input[0].press.button &= ~c;
            play->state.input[0].rel.button &= ~c;
        }
    }

    // R3: Z-targeting, and only R3 (Z itself only sinks him while he levitates: his levitation reads Z from the
    // controller itself). Not with R held: R + R3 is the camera's switch
    if (CVarGetInteger(CVAR_PLAY_AS_GANONDORF("R3Targeting"), 1)) {
        input->cur.button &= ~BTN_Z;
        input->press.button &= ~BTN_Z;
        input->rel.button &= ~BTN_Z;
    }
    {
        static bool sWasTargetHeld = false;
        bool held = CVarGetInteger(CVAR_PLAY_AS_GANONDORF("R3Targeting"), 1) && IsRightStickClicked() && !rHeld;

        if (held) {
            input->cur.button |= BTN_Z;
            if (!sWasTargetHeld) {
                input->press.button |= BTN_Z;
            }
        } else if (sWasTargetHeld) {
            input->rel.button |= BTN_Z;
        }
        sWasTargetHeld = held;
    }

    // A still opens doors, talks, climbs and grabs, but no rolls, jump attacks or side hops: where it would roll,
    // holding it makes him sprint
    u16 doAction = play->interfaceCtx.aButtonDoAction;
    bool aFree = (doAction == DO_ACTION_NONE) || (doAction == DO_ACTION_ATTACK) || (doAction == DO_ACTION_JUMP) ||
                 (doAction == DO_ACTION_PUTAWAY);

    sSprinting = CVarGetInteger(CVAR_PLAY_AS_GANONDORF("Sprint"), 1) && (ganon == NULL) && !busy && !sLevitating && aFree &&
                 CHECK_BTN_ALL(input->cur.button, BTN_A) && (player->actor.bgCheckFlags & BGCHECKFLAG_GROUND);
    if (busy || sLevitating || aFree || ((ganon == NULL) && BossGanon_Player_IsHolding())) {
        blocked |= BTN_A;
    }

    input->cur.button &= ~blocked;
    input->press.button &= ~blocked;
    input->rel.button &= ~blocked;

    // He stays put while he attacks, and levitation does its own movement
    if (busy || sLevitating) {
        input->cur.stick_x = input->cur.stick_y = 0;
        input->rel.stick_x = input->rel.stick_y = 0;
        input->press.stick_x = input->press.stick_y = 0;
    }
}

// The camera (z_camera.c) frames the player by his height: Ganondorf's while he's shown. Areas under the open sky use
// wider camera settings, so they have their own distance. Levitating, he's higher up.
#define GDF_STANDING_CAMERA_HEIGHT 120.0f
#define GDF_LEVITATING_CAMERA_HEIGHT 150.0f

// Z-targeted (Camera_Battle1, Camera_KeepOn1): further back while he's out, as in Ship of Harkinian
extern "C" f32 PlayAsGanondorf_TargetCameraScale(Actor* focalActor) {
    PlayState* play = gPlayState;

    if ((play == NULL) || (focalActor != &GET_PLAYER(play)->actor) || !ShouldHideLink(play)) {
        return 1.0f;
    }
    if (FindPlayerGanon(play) != NULL) {
        return GdfTune("camera.ztarget_distance_ganon", 1.3f);
    }
    return GdfTune("camera.ztarget_distance", 1.7f);
}

extern "C" f32 PlayAsGanondorf_GetCameraHeight(Player* player) {
    f32 height = Player_GetHeight(player);
    PlayState* play = gPlayState;

    if ((play == NULL) || (player != GET_PLAYER(play)) || !ShouldHideLink(play)) {
        return height;
    }

    bool outdoors = (play->skyboxId == SKYBOX_NORMAL_SKY) && !play->envCtx.skyboxDisabled;
    f32 distance = outdoors ? CVarGetFloat(CVAR_PLAY_AS_GANONDORF("CameraDistanceOutdoors"), 0.75f)
                            : CVarGetFloat(CVAR_PLAY_AS_GANONDORF("CameraDistance"), 1.0f);
    f32 ganondorfHeight = (sLevitating ? GDF_LEVITATING_CAMERA_HEIGHT : GDF_STANDING_CAMERA_HEIGHT) * distance;

    // Ganon has his own distance
    Actor* ganon = FindPlayerGanon(play);
    if (ganon != NULL) {
        ganondorfHeight = (BossGanon2_Player_GetHeadHeight(ganon) + 20.0f) *
                          CVarGetFloat(CVAR_PLAY_AS_GANONDORF("GanonCameraDistance"), 0.8f);
    }

    return MAX(height, ganondorfHeight);
}

static void RegisterPlayAsGanondorf() {
    sLinkShadowHidden = false;

    // Always registered, so turning the option off also removes Ganondorf
    COND_ID_HOOK(OnActorUpdate, ACTOR_PLAYER, true, OnLinkUpdate);

    COND_ID_HOOK(ShouldActorDraw, ACTOR_PLAYER, CVAR_ENABLED, [](Actor* actor, bool* should) {
        if ((gPlayState != NULL) && (actor == &GET_PLAYER(gPlayState)->actor) && ShouldHideLink(gPlayState)) {
            *should = false;
        }
    });

    COND_HOOK(OnPassPlayerInputs, CVAR_ENABLED, FilterLinkInput);

    // Link's voice clips become Ganondorf's (the ones he has an equivalent for), the rest are muted
    COND_VB_SHOULD(VB_LINK_VOICE_PITCH_MULTIPLIER, CVAR_ENABLED, {
        u16 sfxId = *va_arg(args, u16*);
        PlayState* play = gPlayState;

        if ((sfxId < NA_SE_VO_LI_SWORD_N) || (sfxId >= NA_SE_VO_LI_SWORD_N + 0x100) || !ShouldHideLink(play) ||
            !CVarGetInteger(CVAR_PLAY_AS_GANONDORF("Voice"), 1)) {
            return;
        }
        *should = false;

        s32 line = -1;
        switch (NA_SE_VO_LI_SWORD_N + ((sfxId - NA_SE_VO_LI_SWORD_N) & 0x1F)) {
            case NA_SE_VO_LI_RELAX: // idling
                line = GDF_VOICE_CHUCKLE;
                break;
            case NA_SE_VO_LI_SWEAT:
            case NA_SE_VO_LI_BREATH_REST:
                line = GDF_VOICE_BREATHE;
                break;
            case NA_SE_VO_LI_FALL_L: // getting hurt (the hit itself already plays his damage voice)
            case NA_SE_VO_LI_TAKEN_AWAY:
                line = GDF_VOICE_HURT2;
                break;
            case NA_SE_VO_LI_DOWN:
                line = GDF_VOICE_DYING;
                break;
            case NA_SE_VO_LI_GROAN:
                line = GDF_VOICE_HURT1;
                break;
            case NA_SE_VO_LI_SURPRISE: // effort
            case NA_SE_VO_LI_MAGIC_ATTACK:
                line = GDF_VOICE_REBUFF;
                break;
            case NA_SE_VO_LI_BREATH_DRINK:
                line = GDF_VOICE_RECOVER;
                break;
        }
        if (line >= 0) {
            GanondorfVoice_Play(line, &GET_PLAYER(play)->actor.projectedPos);
        }
    });

    // His long stride: Link runs faster while Ganondorf is out, more when sprinting
    COND_VB_SHOULD(VB_SPEED_MODIFIER_WALK, CVAR_ENABLED, {
        f32* speedTarget = va_arg(args, f32*);

        if (ShouldHideLink(gPlayState)) {
            *speedTarget *= GetRunSpeedFactor();
        }
    });
}

static RegisterShipInitFunc initFunc(RegisterPlayAsGanondorf, { CVAR_ENABLED_NAME });

// Mounted once at startup, whether the option is on or not, so it can be turned on in game
static RegisterShipInitFunc assetsInitFunc(MountGanondorfAssets, {});
