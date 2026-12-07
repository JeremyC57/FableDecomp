// NThingManager::CEntityRuntimePersistence::SetGamePersistentScript(long index, const CCharString& script) -- grow the game-persistent script table to cover index, store the entity's script there and mark the slot valid
// Leaf: ?SetGamePersistentScript@CEntityRuntimePersistence@NThingManager@@QAEXJABVCCharString@@@Z
//
// Retail 0x005237F0, 111 bytes (then int3 padding), `ret 8` (thiscall).
// Callees: 0x0052C6A0 vector<CEntityScriptInfo>::resize(size_type), 0x0099EFB0 CCharString::operator=.
// Callers: seven sites in 0x005239CD, 0x00523B40, 0x00523CF0 (CThingManager::RuntimeSaveGamePersistentEntitiesInLoadedMaps)
//   and 0x00524EC0.
// Identity: Ego_r.pdb names NThingManager::CEntityRuntimePersistence::{SetLevelPersistentScript, SetGamePersistentScript,
//   SetGamePersistentSaveDataCompressed} (name set only); the class is CThingManager::EntityRuntimePersistence. Its
//   CArray<CEntityScriptInfo> LevelPersistentEntityScripts (+0) / GamePersistentEntityScripts (+0xC in retail, +0x10 in
//   the Dinkumware PDB) hold 24-byte records {CCharString Script; CArray<uchar> SaveData; long UncompressedSize;
//   bool Valid} (the 0x2AAAAAAB / `sar edx,2` divide by 24). The landed 0x00523860 SetGamePersistentSaveData uses the
//   same record model.
// Shape: `resize(MAX(index + 1, size()))` with the engine's MAX macro: size() is evaluated for the compare and again in
//   the false arm (the second divide), exactly as the landed 0x00523860 SetGamePersistentSaveData does it. The record is
//   re-indexed after the string assignment, then Valid = true.
// Label: catalog "CThingDeadCreature_UpdateBulletTimeAndName" is wrong.
// Port (agent BEH54, 2026-12-07; R522_7 lead of landing beh53): onto engine/NThingManager_CEntityRuntimePersistence.h (_SETGAMESCRIPT opt-in). The
//   row-local CCharString / CEntityRuntimePersistence / CEntityScriptArray models are gone with the made-up
//   ?resize@CEntityScriptArray@CEntityRuntimePersistence@NThingManager@@QAEXI@Z: the table is the header's CArray<CEntityScriptInfo>
//   and its one-argument resize is STLport's vector<CEntityScriptInfo>::resize(size_type), out of line at 0x0052C6A0 as retail calls it
//   (FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL; the spelling the owner 0x00523CF0 already binds there).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_CENTITYRUNTIMEPERSISTENCE_SETGAMESCRIPT
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/NThingManager_CEntityRuntimePersistence.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))
void NThingManager::CEntityRuntimePersistence::SetGamePersistentScript(long index, const CCharString& script)
{
    GamePersistentEntityScripts.resize(MAX((unsigned int)(index + 1), GamePersistentEntityScripts.size()));
    GamePersistentEntityScripts[index].Script = script;
    GamePersistentEntityScripts[index].Valid = true;
}
