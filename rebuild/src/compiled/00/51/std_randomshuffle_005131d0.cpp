// std::random_shuffle(CThingAICreature** first, CThingAICreature** last) -- STLport random_shuffle with the default generator: for each i after first, swap *i with first[rand() % (i - first + 1)]
// Leaf: ??$random_shuffle@PAPAVCThingAICreature@@@std@@YIXPAPAVCThingAICreature@@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005131D0, 64 bytes, `__fastcall` (first ecx, last edx), plain `ret`.
// NFB11 run b12a12 (acctB_b12a12): element CThingAICreature* (descriptive STLport instance: FableWin.pdb names random_shuffle<vector
//   iterator> at 0x01CCD2F0 for the men_shuffled vector of 0x00502E90; an STLport vector iterator is T*). Body: the shared two-argument
//   random_shuffle (FABLE_RETAIL_STLP_RANDOM_SHUFFLE_2ARG + _BODY, __fastcall as declared), explicit instantiation; was the local std model.
#define FABLE_RETAIL_STLP_RANDOM_SHUFFLE_2ARG
#define FABLE_RETAIL_STLP_RANDOM_SHUFFLE_2ARG_BODY
#include <stdlib.h>
#include "stlport/fable_containers.h"
class CThingAICreature;
template void __fastcall std::random_shuffle<CThingAICreature**>(CThingAICreature**, CThingAICreature**);
