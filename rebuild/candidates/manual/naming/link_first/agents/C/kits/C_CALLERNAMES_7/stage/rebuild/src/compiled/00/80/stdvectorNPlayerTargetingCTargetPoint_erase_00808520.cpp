// std::vector<NPlayerTargeting::CTargetPoint>::erase(iterator first, iterator last) -- STLport range erase: assign the tail [last, finish) down onto first through the out-of-line __copy, destroy each vacated element, set finish to the copy's end, return first
// Leaf: ?erase@?$vector@VCTargetPoint@NPlayerTargeting@@V?$allocator@VCTargetPoint@NPlayerTargeting@@@std@@@std@@QAEPAVCTargetPoint@NPlayerTargeting@@PAV34@0@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00808520, 76 bytes, thiscall, `ret 8`, returns first.
// Identity (proven): its __copy callee is the landed CTargetPoint __copy 0x00806E10 (28-byte stride, CIntelligentPointer<CThing> PThing at +0); callers the four erase sites of a local vector<CTargetPoint> in CViewBase::UpdatePlayerTargeting 0x00804020; Ego_r.pdb CTCTargetingPlayer::Targets / RejectedTargetPoints are vector<NPlayerTargeting::CTargetPoint>.
// Callees: std::__copy<NPlayerTargeting::CTargetPoint*> 0x00806E10 (landed), CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (CTargetPoint's implicit destructor).
// Shape (family K020, representative 0x00749280): STLport 4.6 `pointer __i = __copy_ptrs(__last, _M_finish, __first,
//   _TrivialAss()); _Destroy(__i, _M_finish); _M_finish = __i; return __first;` -- __copy is the /Gr `__fastcall` out-of-line
//   template (last in ecx, finish in edx; first, the tag reference in a dead argument slot and `(ptrdiff_t*)0` on the stack),
//   then the __destroy_aux loop of direct destructor calls (0x1C-byte stride). The landed H009 erase 0x00AD7C20 model.
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/NPlayerTargeting.h"
typedef NPlayerTargeting::CTargetPoint TTargetPoint;
template std::vector<TTargetPoint>::iterator std::vector<TTargetPoint>::erase(std::vector<TTargetPoint>::iterator, std::vector<TTargetPoint>::iterator);
