// NThingManager::CEntityRuntimePersistence::SetLevelPersistentScript(long index, const CCharString& script) -- grow the level-persistent script table to cover index, store the entity's script there and mark the slot valid
// Leaf: ?SetLevelPersistentScript@CEntityRuntimePersistence@NThingManager@@QAEXJABVCCharString@@@Z
//
// Retail 0x00523790, 81 bytes (then int3 padding), `ret 8` (thiscall).
// Callees: 0x0052C6A0 vector<CEntityScriptInfo>::resize(size_type) (STLport resize(n) -> resize(n, T())),
//   0x0099EFB0 CCharString::operator=(const CCharString&).
// Callers: RuntimeSaveEntities 0x005239C0 (the level-persistent branch; the manifest row 0x005239CD "CThingDeadCreature_SavePersistentState" is
//   an address inside that body, not a function).
// Identity: Ego_r.pdb names NThingManager::CEntityRuntimePersistence::{SetLevelPersistentScript, SetGamePersistentScript,
//   SetGamePersistentSaveDataCompressed} (name set only); the class is CThingManager::EntityRuntimePersistence. Its
//   CArray<CEntityScriptInfo> LevelPersistentEntityScripts (+0) / GamePersistentEntityScripts (+0xC in retail, +0x10 in
//   the Dinkumware PDB) hold 24-byte records {CCharString Script; CArray<uchar> SaveData; long UncompressedSize;
//   bool Valid} (the 0x2AAAAAAB / `sar edx,2` divide by 24). The landed 0x00523860 SetGamePersistentSaveData uses the
//   same record model.
// Shape: the table size is read once into a local and compared with index + 1 (`cmp ecx,eax ; jbe`, unsigned); the MAX
//   macro with size() in either slot gives a second divide or the reversed `cmp eax,ecx ; ja`. The element is
//   re-indexed after the string assignment (the start pointer is reloaded), then Valid = true.
// Label: catalog "CThingDeadCreature_SetName" is wrong (this is the persistence table, not a creature).
// Port (agent BEH54, 2026-12-07; R522_7 lead of landing beh53): onto engine/NThingManager_CEntityRuntimePersistence.h (_SETLEVELSCRIPT opt-in). The
//   row-local CCharString / CEntityRuntimePersistence / CEntityScriptArray models are gone with the made-up
//   ?resize@CEntityScriptArray@CEntityRuntimePersistence@NThingManager@@QAEXI@Z: the table is the header's CArray<CEntityScriptInfo>
//   and its one-argument resize is STLport's vector<CEntityScriptInfo>::resize(size_type), out of line at 0x0052C6A0 as retail calls it
//   (FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL; the spelling the owner 0x00523CF0 already binds there).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_CENTITYRUNTIMEPERSISTENCE_SETLEVELSCRIPT
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/NThingManager_CEntityRuntimePersistence.h"

void NThingManager::CEntityRuntimePersistence::SetLevelPersistentScript(long index, const CCharString& script)
{
    const unsigned int count = LevelPersistentEntityScripts.size();
    LevelPersistentEntityScripts.resize((unsigned int)(index + 1) > count ? index + 1 : count);
    LevelPersistentEntityScripts[index].Script = script;
    LevelPersistentEntityScripts[index].Valid = true;
}
