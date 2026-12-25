// NUISystem::CUIStateDef::CUIStateDef() -- default constructor: CResource, the inlined CDefClassBase / CParentDefClassBase defaults (no def manager, flags clear, no instantiation name, empty sub-def map), own vtable, then the state defaults (graphic 0, change flag 7, zero position, unit zoom, white colour, update time -1, no children, not linear)
// Leaf: ??0CUIStateDef@NUISystem@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00630350, length 112 bytes, `ret`.
// Callees: CResource::CResource @ 0x009FBEC0. Vtable 0x0125871C (NUISystem::CUIStateDef; the novtable def bases store
// nothing, as in the landed CAIScratchpadDef ctor 0x007ABB30).
// Layout: as the copy ctor 0x006250B0 (byte-packed def bases: PDefManager +0x1c, flag bits +0x24, InstantiationName
// +0x25, SubDefInfoMap +0x29 with Dirty +0x36; GraphicIndex +0x3c, StateChangeFlag +0x40, StateChangeType +0x44,
// Position +0x48, Zoom +0x50, Colour +0x58, UpdateTime +0x68, ChildrenNotAffected +0x6c, LinearChange +0x78).
// Shape: body assignments; the zero group's last use (LinearChange) sits after the 1.0f stores in the source so the
// 1.0f constant takes ecx, and the two immediates (UpdateTime, StateChangeFlag) keep their source order at the end.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CUISTATEDEF_IMPLICIT_DTOR
#define FABLE_PDCB_TYPED_MEMBERS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/NUISystem_CUIStateDef.h"
namespace NUISystem {
CUIStateDef::CUIStateDef()
{
    GraphicIndex = 0;
    Position.X = 0.0f;
    Position.Y = 0.0f;
    StateChangeType = STATE_CHANGE_SIMULTANEOUS;
    Zoom.X = 1.0f;
    Zoom.Y = 1.0f;
    Colour.R = 1.0f;
    Colour.G = 1.0f;
    Colour.B = 1.0f;
    Colour.A = 1.0f;
    UpdateTime = -1.0f;
    StateChangeFlag = 7;
    LinearChange = false;
}
}
namespace {
// Fidelity: scaffolding, not retail: an object that ends in this unit makes VC7.1 write the destructor as a function, so the copy of
//   ??_GCUIStateDef@NUISystem@@UAEPAXI@Z has the 70 bytes of its home 0x00625160.
void ConstructLocal()
{
    NUISystem::CUIStateDef local;
}
}
