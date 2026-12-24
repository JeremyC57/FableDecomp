// std::__uninitialized_fill_n<CWorldMap::CPlayerPositionInfo*, unsigned int, CWorldMap::CPlayerPositionInfo>(first, n, x, __false_type) -- copy-construct n elements from x
// Leaf: ??$__uninitialized_fill_n@PAVCPlayerPositionInfo@CWorldMap@@IV12@@std@@YIPAVCPlayerPositionInfo@CWorldMap@@PAV12@IABV12@ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00513A00, 56 bytes, /Gr TU, speed mode, `ret 8`.
// Identity: called by std::vector<CWorldMap::CPlayerPositionInfo>::vector(unsigned int) 0x00515720, which names this instance.
// Shape: the element holds a C3DVector with a user copy constructor: a second induction register points into it (`lea esi,[eax+9]`).
// Body: the STLport 4.6 template of the shared stlport/fable_containers.h, explicitly instantiated (form of landed 0x00B82D00).
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_PLAYERPOSITION_PASS27
#include "engine/C3DVector.h"
#include "engine/CWorldMap.h"
#include "stlport/fable_containers.h"
class CElementName : public CWorldMap { public: typedef CWorldMap::CPlayerPositionInfo Type; };   // the element class is protected in CWorldMap; no object of this class
typedef CElementName::Type TElem;
template TElem* std::__uninitialized_fill_n<TElem*,unsigned int,TElem>(TElem*, unsigned int, const TElem&, const std::__false_type&);
