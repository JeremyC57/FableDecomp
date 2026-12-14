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
