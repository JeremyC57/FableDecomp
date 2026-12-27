// std::pair<unsigned long, CAnimationEntry>::operator=(const pair&) -- the CVectorMap element copy: key, then the entry's three dwords and its counted pointer
// Leaf: ??4?$pair@KVCAnimationEntry@@@std@@QAEAAU01@ABU01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E0E20, length 77 bytes (+ int3 padding).
// Callees: virtual slot 1 (+0x04) of the old component map (Destroy) when its count reaches zero.
// Layout: the element of CAnimationSet::Anims (CVectorMap<unsigned long, CAnimationEntry>): first at +0x00, then
// the PDB CAnimationEntry (BankIndex +0x04, AnimName +0x08, GroupName +0x0c, Components +0x10) -- 0x14 bytes.
// The manifest's "CAnimationEntry::operator=" label is the 0x10-byte body @ 0x00471A09; this one copies a
// fourth dword before the counted pointer at +0x10, so it is the pair's assignment.
// Shape: memberwise with the counted pointer's operator= expanded; plain `mov [esi+10h],0` null store (not a size TU).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CANIMATIONENTRY_SIZE_BODIES
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> CEntryPair;   // the element of CAnimationSet::Anims, 0x14 bytes

// A helper that Fable.exe does not have: the assignment makes the compiler write the implicit operator out, which is this row.
namespace {
template<class T> void assign(T* to, const T* from) { *to = *from; }
template void assign<CEntryPair>(CEntryPair*, const CEntryPair*);
}
