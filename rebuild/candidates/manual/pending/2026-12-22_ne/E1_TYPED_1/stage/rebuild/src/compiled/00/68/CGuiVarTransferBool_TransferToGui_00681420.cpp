// CVectorMap<EReactionSpeechType, long, CKeyPairCompareLess<EReactionSpeechType, long > >::Sort()
// Leaf: ?Sort@?$CVectorMap@W4EReactionSpeechType@@JV?$CKeyPairCompareLess@W4EReactionSpeechType@@J@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00681420
// Name: the landed Update 00681440 calls the same sort; the sort it calls works on elements of that size; FableWin instance (one PDB set).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/EReactionSpeechType.h"
#include "engine/CVectorMap.h"

template void CVectorMap<EReactionSpeechType, long, CKeyPairCompareLess<EReactionSpeechType, long > >::Sort();
