// Leaf: ?erase@?$vector@V?$CCountedPointer@VCSubComponentBase@NCameraModes@@@@V?$allocator@V?$CCountedPointer@VCSubComponentBase@NCameraModes@@@@@std@@@std@@QAEPAV?$CCountedPointer@VCSubComponentBase@NCameraModes@@@@PAV3@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"

namespace NCameraModes { class CSubComponentBase; }
namespace std {
typedef CCountedPointer<NCameraModes::CSubComponentBase> CameraComponent;
template vector<CameraComponent>::iterator vector<CameraComponent>::erase(iterator);
}
