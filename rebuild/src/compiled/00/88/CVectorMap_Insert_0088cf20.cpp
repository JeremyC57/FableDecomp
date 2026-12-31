// CVectorMap<long, CAIStateGroupBase*, CKeyPairCompareGreater<long, CAIStateGroupBase*> >::Insert(key, value) -- append the pair, then mark the map as unsorted
// Leaf: ?Insert@?$CVectorMap@JPAVCAIStateGroupBase@@V?$CKeyPairCompareGreater@JPAVCAIStateGroupBase@@@@@@QAEXABJABQAVCAIStateGroupBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0088CF20, 167 bytes.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CAIBRAIN_INITGROUPS_PASS26   // CKeyPairCompareGreater
#include "stlport/fable_containers.h"
#include "engine/CVectorMap.h"
#include "engine/CKeyPairCompareGreater.h"
class CAIStateGroupBase;
typedef std::pair<long, CAIStateGroupBase*> TPair;
template void CVectorMap<long, CAIStateGroupBase*, CKeyPairCompareGreater<long, CAIStateGroupBase*> >::Insert(const long&, CAIStateGroupBase* const&);
