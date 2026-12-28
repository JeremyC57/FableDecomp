// CVectorMap<CCharString, CTCBase::CRegisteredTCInfo >::Sort() -- sorts the pairs by key and clears Dirty
// Leaf: ?Sort@?$CVectorMap@VCCharString@@VCRegisteredTCInfo@CTCBase@@V?$CKeyPairCompareLess@VCCharString@@VCRegisteredTCInfo@CTCBase@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004EBACE, 25 bytes, thiscall.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb. CTCBase::RegisterTCs 0x004EE23F calls it.
// Callees: sort 0x004EB9A6.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_REGISTRY
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_SORT
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBase.h"
#include "engine/CVectorMap.h"
template void CVectorMap<CCharString, CTCBase::CRegisteredTCInfo, CKeyPairCompareLess<CCharString, CTCBase::CRegisteredTCInfo > >::Sort();
