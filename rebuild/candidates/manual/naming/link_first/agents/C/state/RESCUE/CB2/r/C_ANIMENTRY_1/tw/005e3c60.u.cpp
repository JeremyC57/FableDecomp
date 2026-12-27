// vector<pair<unsigned long, CAnimationEntry> >::resize(size_type n) -- resize(n, value_type()): the default pair (key 0, both def strings -1, no component map) built in a 20-byte frame temporary, passed by const reference, then destroyed (its counted component pointer released)
// Leaf: ?resize@?$vector@U?$pair@KVCAnimationEntry@@@std@@V?$allocator@U?$pair@KVCAnimationEntry@@@std@@@2@@std@@QAEXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E3C60, length 68 bytes (+ int3 padding). No callers in
// the shipped build.
// Callees: vector<pair<unsigned long, CAnimationEntry> >::resize(size_type, value_type) @ 0x005E39E0 (the
// element-size reciprocal 0x66666667 >> 3 is a divide by 20; manifest
// "vector<CTCInventoryMap::CUIMiniMapMarker>::resize" is propagated). The chunk label
// "CTCCombat::AddMeleeFlourishAbility" is propagated: the body sits between CAnimationSet::Add 0x005E38C0
// and the CAnimationSet sort helpers, and CAnimationSet::Anims is a CVectorMap<unsigned long,
// CAnimationEntry> (the same resize is inlined in CAnimationSet::TransferBinaryIn 0x005DD440).
// Layout = Ego_r.pdb CAnimationEntry (0x10 bytes): BankIndex +0 (left alone by the constructor),
// AnimName +4 / GroupName +8 (CDefString, table position -1), Components +0xc
// (CIVCountedPointer<CAnimComponentMap>: count at +4, virtual destroy at slot 1).
// Shape: the default pair is a temporary bound to the const reference (`lea eax,[esp]`), its scalar
// stores scheduled around the pushes; `this` stays in ecx for the call; the temporary's destructor is
// the inlined counted-pointer release (`test ; je ; dec [ecx+4] ; jne ; call [vt+4]`).
//   The two-argument resize, _M_fill_insert and _M_insert_overflow stand visible in this object and are called, as in Fable.exe: so the
//   compiler sees that nobody keeps the temporary's address, and its component pointer is loaded straight into ecx. Their copies equal
//   their homes 0x005E39E0, 0x005E32F0 and 0x005E31F0.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CANIMATIONENTRY_SIZE_BODIES
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> CEntryPair;   // the element of CAnimationSet::Anims, 0x14 bytes
template void std::vector<CEntryPair>::resize(unsigned int);
