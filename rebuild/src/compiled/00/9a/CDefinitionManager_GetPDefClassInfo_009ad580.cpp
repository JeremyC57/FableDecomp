// CDefinitionManager::GetPDefClassInfo(const CCharString& name) -- the def-class record registered under a class name (looked up by the name's CRC), or null
// Leaf: ?GetPDefClassInfo@CDefinitionManager@@IAEPAVCDefClassInfo@1@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009AD580, 98 bytes (+ int3 padding), `ret 4`.
// Ego_r PDB: `?GetPDefClassInfo@CDefinitionManager@@IAEPAVCDefClassInfo@1@ABVCCharString@@@Z` (protected; the
// unsigned-long overload `...@1@K@Z` is 0x009AD350, whose body this one inlines).
// Callees: CCRC::Calc(seed, data, byteCount) @ 0x004014A0 (`__fastcall`), CVectorMap<unsigned long, CDefClassInfo,
// CKeyPairCompareLess<...> >::LowerBound(const unsigned long&) @ 0x009B2230. Literal: the shared "" @ 0x0129AAF4.
// Layout: retail CDefinitionManager keeps DefClassInfo (CVectorMap: STLport vector {First, Last, EndOfStorage} of
// 24-byte pair<unsigned long, CDefClassInfo> + the comparator) at +0x78 (Ego_r +0x84: its vectors are 16 bytes).
// Shape: name.GetCRC() inline (GetLength then GetPString, right to left, each with its own null test) into a NAMED
// local, then the
// inlined GetPDefClassInfo(unsigned long key): the by-value key is homed in the dead `name` argument slot (its address
// goes to LowerBound), Find() = lower bound, end() when the key sorts before the entry; a miss returns null
// (`xor eax,eax` at the return), a hit the entry's value at +4.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_LOADBINARY_PASS29
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETPDEFCLASSINFO_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "engine/CVectorMap.h"
#include "engine/CDefinitionManager.h"

CDefinitionManager::CDefClassInfo* CDefinitionManager::GetPDefClassInfo(const CCharString& name)
{
    unsigned long crc = name.GetCRC();
    return GetPDefClassInfo(crc);
}
