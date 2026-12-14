// NCameraModes::CProjectileWeapon::StatRegisterMode() -- the release build's projectile-weapon camera-mode registration: clear the
//   mode's private static InvertY switch (`mov byte ptr [013BAF98],0 ; ret`, 8 bytes).
// Leaf: ?StatRegisterMode@CProjectileWeapon@NCameraModes@@SIXXZ
// Identity: Ego_r.pdb / FableWin.pdb ?StatRegisterMode@CProjectileWeapon@NCameraModes@@SIXXZ, the spelling the table already binds to
//   0x00878A50 (witness CGameCameraManager::CGameCameraManager 0x0069AE80, which calls it in its mode-registration sequence). The byte
//   at 0x013BAF98 is FableWin PUB32/GDATA32 + Ego_d PUB32 ?InvertY@CProjectileWeapon@NCameraModes@@0_NA (private static bool), read
//   by CProjectileWeapon::Update 0x00879900 before it negates the vertical input. A private member is reachable only from the class,
//   which this function is.
// Respell (pass 33 rows kit g16, 2026-12-14; PDB spelling wins): was the descriptive free function CameraState::ResetCameraInputFlag
//   on the stand-in global g_CUnprovenCameraInputFlag_013baf98 (the bytes are unchanged); Codex pass 33 row 0x00879900 binds the PDB
//   InvertY, which left 0x013BAF98 split between the two spellings.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_NCAMERAMODES_CPROJECTILEWEAPON_HEIGHT
#define FABLE_RETAIL_PROJECTILE_UPDATE_PASS28
#define FABLE_RETAIL_CPROJECTILEWEAPON_INVERTY_PASS28
#define FABLE_RETAIL_CPROJECTILEWEAPON_STATREGISTERMODE
class CThing;
#include "engine/NCameraModes_CProjectileWeapon.h"

void NCameraModes::CProjectileWeapon::StatRegisterMode()
{
    InvertY = false;
}
