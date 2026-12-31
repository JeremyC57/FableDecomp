// Leaf: ?Insert@?$CVectorMap@VCCharString@@VC3DHelperPoint@@V?$CCompareString@VC3DHelperPoint@@@@@@QAEXABVCCharString@@ABVC3DHelperPoint@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A72B90, length 83 bytes.
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30, the pair vector's push_back @ 0x00A72690,
// CCharString::~CCharString @ 0x0099EAE0.
// CVectorMap<CCharString, C3DHelperPoint>::Insert(key, value): the pair is appended and Dirty is set. Name: FableWin.pdb; the map is CPhysicsMesh's.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "fable_string.h"
#include "engine/C3DHelperPoint.h"
#include "engine/CSymbolMap.h"

template void CVectorMap<CCharString, C3DHelperPoint, CCompareString<C3DHelperPoint> >::Insert(const CCharString&, const C3DHelperPoint&);
