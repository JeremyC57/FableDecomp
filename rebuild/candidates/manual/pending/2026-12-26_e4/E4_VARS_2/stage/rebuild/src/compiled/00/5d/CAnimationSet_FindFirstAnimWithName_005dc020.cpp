// CAnimationSet::FindFirstAnimWithName(const CCharString& name) const -- the first animation-map entry whose key is the name's CRC, or end() when there is none
// Leaf: ?FindFirstAnimWithName@CAnimationSet@@QBEPBU?$pair@KVCAnimationEntry@@@std@@ABVCCharString@@@Z
// Plan phase 4 (2026-11-05), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: the local same-TU LowerBound body removed (the header defines the same-TU noinline body).
// Retail: Fable.exe @ 0x005DC020, 80 bytes, __fastcall `ret 4`. Ego_r.pdb
// `?FindFirstAnimWithName@CAnimationSet@@QBE?AV?$_Vector_const_iterator@...pair@KVCAnimationEntry@@...@std@@ABVCCharString@@@Z`
// (an STLport raw `const pair*` iterator in TLC). Callers: CAnimationSet::GetNoAnims 0x005DC290 and its siblings
// 0x005DC2E0/0x005DC340, 0x005DCC30, 0x005DCD50, CThingCreatureBase helpers 0x0066696C/0x00667B74.
// Callees: CCRC::Calc(unsigned long, const void*, unsigned long) @ 0x004014A0 (static `__fastcall`, Ego_r `SIKKPBXK@Z`),
// CVectorMap<unsigned long, CAnimationEntry, CKeyPairCompareLess<...> >::LowerBound(const unsigned long&) const
// @ 0x005DF960 (20-byte pairs). Empty-string literal 0x0129AAF4.
// Layout: Ego_r CAnimationSet: Anims (the CVectorMap, its vector's begin/end at +0/+4) first; CAnimationEntry 16 bytes;
// CCharString::PStringData -> CCharStringData { CBasicString<char> Data (chars +0, length +4); ... }.
// Shape: speed TU; CCharString::GetCRC() inlined (length then chars, each under its own null-first test: right-to-left
// arguments); the key is homed in the dead `name` argument slot for LowerBound's reference and kept in edi for the
// compare (needs LowerBound's same-TU body; declared only, the key is re-read from the slot); end() is read once.
// Label: the catalog's CVectorMap_LookupOrGetEnd is this method.
class CCharStringData {
public:
    const char*   Data;                                 // +0x00 CBasicString<char>
    unsigned long Length;                               // +0x04
};
class CCRC {
public:
    static unsigned long __fastcall Calc(unsigned long crc, const void* data, unsigned long length);   // 0x004014A0
};
class CCharString {
protected:
    static const char NullChar;                        // 0x0129AAF4
public:
    CCharStringData* PStringData;                       // +0x00
    const char* GetAsCharArray() const { return PStringData == 0 ? &NullChar : PStringData->Data; }
    unsigned long GetLength() const { return PStringData == 0 ? 0 : PStringData->Length; }
    unsigned long GetCRC() const { return CCRC::Calc(0, GetAsCharArray(), GetLength()); }
};
class CAnimationEntry {                                 // 16 bytes (Ego_r): BankIndex, AnimName, GroupName, Components
public:
    long  BankIndex;
    void* AnimName;
    void* GroupName;
    void* Components;
};
#include "engine/CVectorMap.h"
#pragma auto_inline(off)
// Same-TU body (retail instantiates the map template in this TU): STLport lower_bound over the sorted pairs; reading
// the key through its reference and never writing it lets the caller keep the key in edi across the call.
#pragma auto_inline(on)
class CAnimationSet {
public:
    typedef CVectorMap<unsigned long, CAnimationEntry, CKeyPairCompareLess<unsigned long, CAnimationEntry> > TAnimMap;
    TAnimMap Anims;                                     // +0x00
    TAnimMap::const_iterator FindFirstAnimWithName(const CCharString& name) const;
};
CAnimationSet::TAnimMap::const_iterator CAnimationSet::FindFirstAnimWithName(const CCharString& name) const
{
    unsigned long key = name.GetCRC();
    TAnimMap::const_iterator it = Anims.LowerBound(key);
    if (it == Anims.end() || it->first != key)
        return Anims.end();
    return it;
}