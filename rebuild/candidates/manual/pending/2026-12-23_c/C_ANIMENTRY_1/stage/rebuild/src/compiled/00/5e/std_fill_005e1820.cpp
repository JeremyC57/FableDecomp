// std::fill(pair<unsigned long, CAnimationEntry>* first, pair<unsigned long, CAnimationEntry>* last, const pair<unsigned long, CAnimationEntry>& val) -- assign val to every keyed animation entry of [first, last)
// Leaf: ??$fill@PAU?$pair@KVCAnimationEntry@@@std@@U12@@std@@YIXPAU?$pair@KVCAnimationEntry@@@0@0ABU10@@Z
// Retail: Fable.exe @ 0x005E1820, 97 bytes, `ret 4`: __fastcall (first ecx -> ebx, last edx -> ebp, the value reference
// on the stack -> edi). Only call site 0x005E3402.
// Types (Ego_r.pdb): CAnimationEntry (16 bytes) = BankIndex +0, AnimName CDefString +4, GroupName CDefString +8,
//   Components CIVCountedPointer<CAnimComponentMap> +0xC; the pair is 20 bytes (first unsigned long +0, second +4).
// Callees: the component map's virtual destroy (vtable slot 1) when its reference count (+4) drops to zero.
// Shape: the pair's implicit copy assignment: the key, BankIndex, the two one-word CDefStrings (trivial copies), then the
// intrusive pointer's operator= (self test against the source, release through the local copy, store, count bump).
// VC7.1 keeps a second induction register at the Components member (`lea esi,[ebx+10h]`; the words before it are
// stored at [esi-0Ch] / [esi-8] / [esi-4]).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CANIMATIONENTRY_SIZE_BODIES
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> CEntryPair;   // the element of CAnimationSet::Anims, 0x14 bytes
template void __fastcall std::fill(CEntryPair*, CEntryPair*, const CEntryPair&);
