// Leaf: ??$__copy@PAV?$CCountedPointer@VCSubComponentBase@NCameraModes@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCSubComponentBase@NCameraModes@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"

namespace NCameraModes { class CSubComponentBase; }
namespace std {
typedef CCountedPointer<NCameraModes::CSubComponentBase> CameraComponent;
template CameraComponent* __fastcall __copy(CameraComponent*, CameraComponent*, CameraComponent*, const random_access_iterator_tag&, int*);
}
