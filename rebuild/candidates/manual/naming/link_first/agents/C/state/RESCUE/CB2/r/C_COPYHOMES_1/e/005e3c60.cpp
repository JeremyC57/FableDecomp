// vector<pair<unsigned long, CAnimationEntry> >::resize(size_type n) -- resize(n, value_type()): the default pair (key 0, both def strings -1, no component map) built in a 20-byte frame temporary, passed by const reference, then destroyed (its counted component pointer released)
// Leaf: ?resize@CAnimationPairVector@@QAEXK@Z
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
// the inlined counted-pointer release (`test ; je ; dec [ecx+4] ; jne ; call [vt+4]`), written as a
// Release() on the pointee through DecRefToZero(long&). The slot load lands straight in ecx only with a same-TU
// stand-in body for the two-argument resize that MAY store a non-constant pointer into the temporary's component
// field (without a body the temporary's address escapes and the lane loads the slot into eax and copies it to ecx;
// a body that only reads the value lets VC7.1 prove the field is still 0 and drop the release altogether).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_CANIMATIONENTRY_SEAT_ASSIGN_PASS27
#define FABLE_RETAIL_CANIMATIONENTRY_ASSIGN_SIZE_BODY
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_SIZE_BODY     // ~CAnimationEntry as its home 0x00450BBA
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#include "rebuild_abi.h"   // at global scope: the DECL opt-in includes it inside namespace std
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> SAnimationEntryPair;   // 0x14 bytes: CRC key + entry
template void std::vector<SAnimationEntryPair>::resize(unsigned int);
