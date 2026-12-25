// NUISystem::CMesh::CMesh(long def) -- the CChangingStateComponent base (0x0052CC50 with the def), the three vtables of this class (0x01249F9C at +0,
//   0x01249F74 at +4, 0x01249F6C at +0x18), the CBase-derived record at +0x164 constructed (CBaseClass @ 0x0099A2D0, its vtable 0x0122F598, its +4
//   cleared), the byte +0x1a0 cleared, then GetDataFromDef (0x005500B0).
// Leaf: ??0CMesh@NUISystem@@QAE@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00550190, length 78 bytes.
// Callees: CChangingStateComponent::CChangingStateComponent @ 0x0052CC50, CBaseClass::CBaseClass @ 0x0099A2D0, 0x005500B0 (CMesh::GetDataFromDef).
//   Shape: `this` in esi, the record in edi, one zero register, `ret 4`.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#include "engine/NUISystem_CMesh.h"
namespace NUISystem {
CMesh::CMesh(long def)
    : CChangingStateComponent(def)
    , NoRenderNextFrame(0)
{
    GetDataFromDef();
}
}
