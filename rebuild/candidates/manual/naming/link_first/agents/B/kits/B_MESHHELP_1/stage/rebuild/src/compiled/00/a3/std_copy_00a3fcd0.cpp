// std::__copy<pair<CCharString, CSoundBankLH*>*, pair<CCharString, CSoundBankLH*>*, int>(.., const random_access_iterator_tag&, int*) -- STLport 4.6 _algobase.h counted random-access copy of (bank name, sound bank) pairs, return the advanced result.
// Leaf: ??$__copy@PAU?$pair@VCCharString@@PAVCSoundBankLH@@@std@@PAU12@H@std@@YIPAU?$pair@VCCharString@@PAVCSoundBankLH@@@0@PAU10@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A3FCD0, __fastcall (first ecx, last edx), ret 0Ch. RELOCATION_MATCH; the header's random-access __copy is __fastcall (no opt-in, no per-row flag).
// Identity: spelt as its caller vector<pair<CCharString, CSoundBankLH*> >::erase 0x00A40CB0 binds it (reloc_bindings); 2 / 2 shared COMDATs comdat_cmp IDENTICAL to 0x00A40CB0. The catalog's CUnprovenSoundNameEntry element was a stand-in for the pair.
#define FABLE_RETAIL_CCHARSTRING
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CSoundBankLH.h"
template std::pair<CCharString, CSoundBankLH *> * FABLE_FASTCALL std::__copy<std::pair<CCharString, CSoundBankLH *> *, std::pair<CCharString, CSoundBankLH *> *, int>(std::pair<CCharString, CSoundBankLH *> *, std::pair<CCharString, CSoundBankLH *> *, std::pair<CCharString, CSoundBankLH *> *, std::random_access_iterator_tag const &, int *);
