// CVectorMap<CCharString, C3DVector, CKeyPairCompareLess<CCharString, C3DVector> >::Insert(const CCharString& key, const C3DVector& value) -- puts the pair at the end of the vector (+0) and marks the map as changed (+0xd)
// Leaf: ?Insert@?$CVectorMap@VCCharString@@VC3DVector@@V?$CKeyPairCompareLess@VCCharString@@VC3DVector@@@@@@QAEXABVCCharString@@ABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0077F270, length 76 bytes (+4 int3 padding).
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30, the vector's push_back @ 0x0077F130, CCharString::~CCharString() @ 0x0099EAE0.
// The class and Insert come from engine/CVectorMap.h; the row only instantiates them.
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CVectorMap.h"
template void CVectorMap<CCharString, C3DVector, CKeyPairCompareLess<CCharString, C3DVector> >::Insert(const CCharString&, const C3DVector&);
