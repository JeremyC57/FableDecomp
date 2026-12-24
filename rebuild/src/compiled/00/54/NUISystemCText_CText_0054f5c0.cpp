// NUISystem::CText::CText(long id) -- construct a UI text component: draggable base, empty value, no font, fresh primitive handles, then read the def
// Leaf: ??0CText@NUISystem@@QAE@J@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054F5C0, 131 bytes. __fastcall, `ret 4`.
// Callees: NUISystem::CChangingStateComponent::CChangingStateComponent(long) 0x0052CC50; CWideString::CWideString() 0x0099AED0 (catalog
//          "CCharString" is a byte twin); CBaseClass::CBaseClass() 0x0099A2D0 (x2); NUISystem::CText::GetDataFromDef()
//          0x0054ED90. Vtables (RTTI .?AVCText@NUISystem@@) 0x01249CCC / 0x01249CA4 / 0x01249C9C at +0 / +4 / +0x18;
//          CEnginePrimitiveHandle vtable 0x0122F598 (render-layer handle; see owner note on graphics replacement).
// Shape: the three vtable stores, then members in declaration order (Value ctor, PFont zeroed through one `xor ebx,ebx`,
//        Handle and HandleDropShadowBottomRight each = out-of-line CBaseClass ctor + own vtable + null Data,
//        NoRenderNextFrame = 0); the body calls GetDataFromDef() and only then clears Unavailable.
// Layout: retail = Ego_r.pdb minus 0x30 (retail CChangingStateComponent is 0x15C bytes): Value +0x15C, PFont +0x160 (Data) / +0x164
//         (Info), Handle +0x168, HandleDropShadowBottomRight +0x170, Window (C2DBoxF) +0x178, ScaleText +0x188,
//         Unavailable +0x189, NoRenderNextFrame +0x18A (PDB +0x18C/+0x190/+0x198/+0x1A0/+0x1A8/+0x1B8/+0x1B9/+0x1BA).
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // only declared: DeleteData<CFontBank> is 0x00419028
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CUIDEF
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CTEXT
#define FABLE_RETAIL_CTEXT_LAYOUT
#define FABLE_RETAIL_CTEXT_OVERRIDES
#include "engine/CDefPointer.h"
#include "engine/NUISystem_CUIDef.h"
#include "engine/CText.h"
namespace NUISystem {
CText::CText(long id)
    : CChangingStateComponent(id), NoRenderNextFrame(0)
{
    GetDataFromDef();
    Unavailable = false;
}
}