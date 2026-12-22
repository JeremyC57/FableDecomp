// public: void __thiscall CVectorMap<enum EReactionSpeechType, long, class CKeyPairCompareLess<enum EReactionSpeechType, long>>::Update(void)
// Leaf: ?Update@?$CVectorMap@W4EReactionSpeechType@@JV?$CKeyPairCompareLess@W4EReactionSpeechType@@J@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00681440; RELOCATION_MATCH.
// Name (PDB name set; NR1 name research, reviewed 2026-12-22): body is the CVectorMap Update shape (if(Dirty) sort of first..last, then Dirty=0 at +0xD); it calls std::sort instance 0x006813A0, which fixes T; T from CSimVoice::Add
//   0x00680A40 (landed). Ego_r types CSimVoice+8 Voices as CVectorMap<EReactionSpeechType,long>; callee introsort 0x00681270 is landed with that pair; the only such map in
//   the CSimVoice object (FableWin 0x0200C3A0..0x0200D4A0 has the same members); exact spelling is in a PDB name set.
//   Was the stand-in spelling ?OnInitialActivate@@YIXPAVCTCVillage@@@Z.
// Model: the compile context of the landed row 0x006813A0 (its opt-in defines and the shared headers of the instance types) and one explicit instantiation of the member from engine/CVectorMap.h
//   (LF23 cvmgen2; generated at aef4a587e3). No header is changed.
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT

#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/EReactionSpeechType.h"
#include "engine/CVectorMap.h"
template void CVectorMap<EReactionSpeechType, long, CKeyPairCompareLess<EReactionSpeechType, long> >::Update();
