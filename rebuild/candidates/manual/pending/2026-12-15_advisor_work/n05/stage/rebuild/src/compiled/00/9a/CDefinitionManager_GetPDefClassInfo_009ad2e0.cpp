// CDefinitionManager::GetPDefClassInfo(const CCharString& name) const -- the def-class record registered under a class name (looked up by the
//   name's CRC in the class-info map), or null
// Leaf: ?GetPDefClassInfo@CDefinitionManager@@IBEPBVCDefClassInfo@1@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009AD2E0, 98 bytes (+ int3 padding), `ret 4`.
// Identity (naming kit n05, 2026-12-15; callee-identity audit t03 SELF_AND_WITNESS_WRONG): Ego_r.pdb + FableWin.pdb
//   ?GetPDefClassInfo@CDefinitionManager@@IBEPBVCDefClassInfo@1@ABVCCharString@@@Z (protected, const). Two sources:
//   - Ego_r orders GetPDefClassInfo(const CCharString&) const 0x00B05200, GetGlobalIndexFromClassIndex 0x00B05260,
//     GetNoInstantiatedDefsOfType 0x00B052D0, and retail has 0x009AD2E0, the landed 0x009AD390 GetGlobalIndexFromClassIndex (which calls
//     0x009AD2E0 under this spelling) and 0x009AD3B0 in the same order;
//   - the body hashes the name (CCRC::Calc 0x004014A0) and finds it in the map at +0x78, CDefinitionManager::DefClassInfo (the header's
//     offset assert), returning the pair's value: what the non-const twin 0x009AD580 GetPDefClassInfo does through 0x009B2230.
//   Its const map gives the const LowerBound: retail 0x009B2290 follows the non-const 0x009B2230, FableWin's order (QAE, then QBE), and
//   pk_all reads the TU's const instance EQ at 0x009B2290 (83 bytes).
// Port (naming kit n05): was a local model under a made-up name, CFactionDatabase::FindFactionBySymbolName (a CRC-keyed faction map
//   CFactionMap::LowerBound and the string literal g_emptyLiteral_0129aaf4); now the shared engine/CDefinitionManager.h with the class's
//   own DefClassInfo map and CCharString::NullChar. Bytes unchanged.
// Shape: name.GetCRC() inline (GetLength then GetAsCharArray, each with its null test), then the CVectorMap const Find (lower bound, end()
//   when the key sorts before the entry); a miss returns null, a hit the address of the pair's value (`add eax,4`).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_CTOR_SETSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_ADDSYMBOLDIRTY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_SAVEBINARY_PASS23
#define FABLE_RETAIL_CDEFINITIONMANAGER_LOADBINARY_PASS29
#define FABLE_RETAIL_CDEFINITIONMANAGER_CLASSINFO_QUERIES
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#include "engine/CCRC.h"
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"

const CDefinitionManager::CDefClassInfo* CDefinitionManager::GetPDefClassInfo(const CCharString& name) const
{
    CVectorMap<unsigned long,CDefClassInfo>::const_iterator it = DefClassInfo.Find(name.GetCRC());
    if (it == DefClassInfo.end())
        return 0;
    return &it->second;
}
