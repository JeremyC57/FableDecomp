// NThingManager::CEntityRuntimePersistence::SetGamePersistentSaveDataCompressed(long index, const void* data, unsigned long size, unsigned long uncompressed_size) -- grow the game-persistent table to cover index and copy an already-compressed save block into that slot
// Leaf: ?SetGamePersistentSaveDataCompressed@CEntityRuntimePersistence@NThingManager@@QAEXJPBXKK@Z
//
// Retail 0x00523910, 163 bytes (then int3 padding), `ret 10h` (thiscall).
// Callees: 0x0052C6A0 vector<CEntityScriptInfo>::resize(size_type), 0x00486189 vector<unsigned char>::resize(n, const
//   unsigned char&); memcpy is the /Oi intrinsic (rep movsd + rep movsb).
// Callers: 0x00524EC0 (catalog "CDrawQuestInfo_LoadDeadCreatures": the save loader handing back stored blocks).
// Identity: Ego_r.pdb names NThingManager::CEntityRuntimePersistence::{SetLevelPersistentScript, SetGamePersistentScript,
//   SetGamePersistentSaveDataCompressed} (name set only); the class is CThingManager::EntityRuntimePersistence. Its
//   CArray<CEntityScriptInfo> LevelPersistentEntityScripts (+0) / GamePersistentEntityScripts (+0xC in retail, +0x10 in
//   the Dinkumware PDB) hold 24-byte records {CCharString Script; CArray<uchar> SaveData; long UncompressedSize;
//   bool Valid} (the 0x2AAAAAAB / `sar edx,2` divide by 24). The landed 0x00523860 SetGamePersistentSaveData uses the
//   same record model.
// Shape: `resize(MAX(index + 1, size()))` (two divides, as 0x005237F0), a reference to the record (ebx), the
//   uncompressed size stored first, then SaveData.resize(size) -- STLport's inline resize(n) passing a zero
//   unsigned-char temporary that VC homes in the dead `index` argument slot -- then memcpy into SaveData.data()
//   (the engine's `size() ? first : (T*)this` fallback, as in the landed 0x00523860), then Valid = true.
// Label: catalog "CThingDeadCreature_SetAnimationData" is wrong.
// Port (agent BEH54, 2026-12-07; R522_7 lead of landing beh53): onto engine/NThingManager_CEntityRuntimePersistence.h (the
//   ENTITY_LOAD_BINARY_PASS30 declaration). The row-local CCharString / CArray / CEntityRuntimePersistence / CEntityScriptArray models are
//   gone with the made-up ?resize@CEntityScriptArray@CEntityRuntimePersistence@NThingManager@@QAEXI@Z: the table's one-argument resize is
//   STLport's vector<CEntityScriptInfo>::resize(size_type), out of line at 0x0052C6A0 (FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL), and
//   SaveData's resize is vector<unsigned char>::resize(size_type, const unsigned char&) out of line at 0x00486189
//   (FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY) with the zero temporary STLport's resize(n) passes; the buffer is GetAsCArray().
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_ENTITY_LOAD_BINARY_PASS30
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/NThingManager_CEntityRuntimePersistence.h"
#include <string.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))
void NThingManager::CEntityRuntimePersistence::SetGamePersistentSaveDataCompressed(long index, const void* data,
                                                                                  unsigned long size,
                                                                                  unsigned long uncompressed_size)
{
    GamePersistentEntityScripts.resize(MAX((unsigned int)(index + 1), GamePersistentEntityScripts.size()));
    CEntityScriptInfo& info = GamePersistentEntityScripts[index];
    info.UncompressedSize = uncompressed_size;
    info.SaveData.resize(size, 0);
    memcpy(info.SaveData.GetAsCArray(), data, size);
    info.Valid = true;
}
