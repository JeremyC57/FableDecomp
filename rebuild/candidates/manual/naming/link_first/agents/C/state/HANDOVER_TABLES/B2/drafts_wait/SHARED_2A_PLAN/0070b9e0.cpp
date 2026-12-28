#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_DESTROY_FASTCALL   // _construct.h's _Destroy with the default convention of the game's files
#include "engine/CAnimateThing.h"

template void __fastcall std::_Destroy<CAnimateThing::CDelayedAnimation>(CAnimateThing::CDelayedAnimation*);
