// NThingManager::CEntityRuntimePersistence::SetLevelPersistentScript(long index, const CCharString& script) -- grow the level-persistent script table to cover index, store the entity's script there and mark the slot valid
// Leaf: ?SetLevelPersistentScript@CEntityRuntimePersistence@NThingManager@@QAEXJABVCCharString@@@Z
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
//
// Retail 0x00523790, 81 bytes (then int3 padding), `ret 8` (thiscall).
// Callees: 0x0052C6A0 vector<CEntityScriptInfo>::resize(size_type) (STLport resize(n) -> resize(n, T())),
//   0x0099EFB0 CCharString::operator=(const CCharString&).
// Callers: 0x005239CD (catalog "CThingDeadCreature_SavePersistentState": the level-persistent branch).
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
extern "C" void* __cdecl memcpy(void* dst, const void* src, unsigned int size);

class CCharString {
public:
    const char* PString;
    const CCharString& operator=(const CCharString& other);       // 0x0099EFB0
};

// WN1B (wfn1, 2026-12-01; one-binder closure): the grow call 0x0052C6A0 is STLport's one-argument
//   vector<CEntityScriptInfo>::resize(size_type) (Ego_r.pdb ?resize@?$vector@VCEntityScriptInfo@CEntityRuntimePersistence@NThingManager@@V?$allocator@...@std@@@std@@QAEXI@Z,
//   the target's self, bound by the landed 0x00523CF0), declared out of line by FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL as that row
//   does; the two tables are the PDB member type CArray<CEntityScriptInfo> (engine/NThingManager_CEntityRuntimePersistence.h),
//   so the stand-in subclass CEntityScriptArray (same 12 bytes, no members) is gone (NF544-1). Was
//   ?resize@CEntityScriptArray@CEntityRuntimePersistence@NThingManager@@QAEXI@Z.
// STLport vector view (start, finish, end of storage); CArray<T> derives from it.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "engine/CArray.h"

namespace NThingManager {
class CEntityRuntimePersistence {
public:
    class CEntityScriptInfo {                               // 0x18 bytes in retail (STLport's 12-byte vector)
    public:
        CCharString           Script;                       // +0x00
        CArray<unsigned char> SaveData;                     // +0x04
        long                  UncompressedSize;             // +0x10
        bool                  Valid;                        // +0x14
    };
    CArray<CEntityScriptInfo> LevelPersistentEntityScripts;   // +0x00 (resize(n) 0x0052C6A0: STLport resize(n) -> resize(n, T()))
    CArray<CEntityScriptInfo> GamePersistentEntityScripts;    // +0x0C
    // PersistedDeadEntities map +0x18, SaveFormatVersion +0x28 (unused here)

    void SetLevelPersistentScript(long index, const CCharString& script);
    void SetGamePersistentScript(long index, const CCharString& script);
    void SetGamePersistentSaveDataCompressed(long index, const void* data, unsigned long size,
                                             unsigned long uncompressed_size);
};
}
void NThingManager::CEntityRuntimePersistence::SetLevelPersistentScript(long index, const CCharString& script)
{
    const unsigned int count = LevelPersistentEntityScripts.size();
    LevelPersistentEntityScripts.resize((unsigned int)(index + 1) > count ? index + 1 : count);
    LevelPersistentEntityScripts[index].Script = script;
    LevelPersistentEntityScripts[index].Valid = true;
}