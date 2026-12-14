// _Uninit_copy<pair<u64-ish 8B stride, refcounted 2nd dword>>. __fastcall first=ecx,last=edx,
// dest+tag on stack (ret 8). base /O2 /Oy (no pragma). family len50 x31 (template 004477c0).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0084eb90 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__uninitialized_copy@PAV?$CCountedPointer@VCSubComponentBase@NCameraModes@@@@PAV1@@std@@YIPAV?$CCountedPointer@VCSubComponentBase@NCameraModes@@@@PAV1@00ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"

namespace NCameraModes { class CSubComponentBase; }
namespace std {
typedef CCountedPointer<NCameraModes::CSubComponentBase> CameraComponent;
template CameraComponent* __fastcall __uninitialized_copy(CameraComponent*, CameraComponent*, CameraComponent*, const __false_type&);
}
