// _global::UninitCopy_CTargetPoint_00807980(const CTargetPoint* first, const CTargetPoint* last, CTargetPoint* result, const __false_type&) -- STLport __uninitialized_copy<NPlayerTargeting::CTargetPoint*>: placement copy-construct 28-byte target points, return the advanced result
// Leaf: ??$__uninitialized_copy@PBVCTargetPoint@NPlayerTargeting@@PAV12@@std@@YIPAVCTargetPoint@NPlayerTargeting@@PBV12@0PAV12@ABU__false_type@0@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00807980, length 122 bytes, `ret 8`.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, GetPItem @ 0x00A01B50, SetPItem @ 0x00A01B90.
// Vtable: CIntelligentPointer<CThing> 0x01238C6C (stored after the base constructor).
// Types (Ego_r.pdb): NPlayerTargeting::CTargetPoint (28 bytes) = PThing CIntelligentPointer<CThing> +0, Index +8,
//   TargetingPosition C3DVector +0xC, FrameRejected +0x18 (the model of the landed __linear_insert @ 0x0080AA60).
// Shape: STLport 4.x `__uninitialized_copy(first, last, result, const __false_type&)` (`__fastcall`: first in ecx, last in
// edx, result + the tag reference on the stack; `last` spilled to the frame word). Placement new (null test on the
// destination) of CTargetPoint's copy constructor: CBaseIntelligentPointer() + the derived vtable store +
// SetPItem(src.GetPItem()), then Index, the C3DVector (user copy constructor: direct dword stores) and FrameRejected
// through the strength-reduced src+0x14/dst+0x14 pointers. The CTargetPoint / CIntelligentPointer copies are
// __forceinline (VC7.1 otherwise calls an out-of-line copy). The advanced result (ebx) is returned.
// Label: the catalog's `_Copy_impl<NPlayerTargeting::CTargetPoint*,...>` names the element correctly (the body is STLport
// __uninitialized_copy, not Dinkumware _Copy_impl); byte-identical to this chunk's 0x00806C00 (a separate COMDAT copy).
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#include "engine/NPlayerTargeting.h"
typedef NPlayerTargeting::CTargetPoint TTargetPoint;
template TTargetPoint* __fastcall std::__uninitialized_copy(const TTargetPoint*, const TTargetPoint*, TTargetPoint*, const std::__false_type&);
