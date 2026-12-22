// public: void __thiscall CVectorMap<unsigned long, class CSmallVector<class NAnimationEvents::CEvent, 32>, class CKeyPairCompareLess<unsigned long, class CSmallVector<class NAnimationEvents::CEvent, 32
// Leaf: ?Sort@?$CVectorMap@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@V?$CKeyPairCompareLess@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006FD3E0; RELOCATION_MATCH.
// Name (PDB name set; NR1 name research, reviewed 2026-12-22): body is the CVectorMap Sort shape (sort of first..last, then Dirty=0 at +0xD); it calls std::sort instance 0x006FD380, which fixes T; T from
//   NAnimationEvents::CManager::AddEventToAnim 0x006FA3F0 (P1, landed). introsort callee 0x006FD1E0 landed with pair<ulong,CSmallVector<CEvent,32> >; exact spelling is in a
//   PDB name set.
//   Was the stand-in spelling ?CGuiVarTransferBool_TransferToGui@@YIXPAVCGuiVarTransferBool@@@Z.
// Model: the compile context of the landed row 0x006FD380 (its opt-in defines and the shared headers of the instance types) and one explicit instantiation of the member from engine/CVectorMap.h
//   (LF23 cvmgen2; generated at aef4a587e3). No header is changed.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT

#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CSmallVector.h"
#include "engine/NAnimationEvents_CEvent.h"
#include "engine/CVectorMap.h"
template void CVectorMap<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32>, CKeyPairCompareLess<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> > >::Sort();
