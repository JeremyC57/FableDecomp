// CScriptGameResourceObjectScriptedThingBase::CScriptGameResourceObjectScriptedThingBase(const CScriptGameResourceObjectScriptedThingBase& other) -- copy constructor: CBaseObject copy, own vtable, add-ref copy of the PImp counted pointer
// Leaf: ??0CScriptGameResourceObjectScriptedThingBase@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00905330, length 45 bytes.
// Callees: CBaseObject::CBaseObject(const CBaseObject&) @ 0x0099A390 (stores the CBaseObject vtable
// 0x0129A7D8 and clears the intelligent-pointer link at +4: a copied object starts unlinked).
// Vtable: 0x0127094C (CScriptGameResourceObjectScriptedThingBase, rtti-vtables.tsv).
// Shape: `other` loaded into edi and pushed for the base copy constructor; the derived vtable store
// follows the base call, then the counted pointer at +8 {Data, Info} is copied by its own inline copy
// constructor (a member object, so it is scheduled after the vtable store) and the shared count block
// is add-ref'd in place (`test eax,eax ; mov [esi+0Ch],eax ; je ; inc dword ptr [eax]`).
// Layout: engine/CScriptGameResourceObjectScriptedThingBase.h (PImp +8 {Data, Info}, sizeof 0x10); the inline copy of the base class
// CScriptGameResourceObjectBase leaves only the CBaseObject copy call.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_COPY   // defined below
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"   // implicit destructor: ??_G 0x007E7520 and ~ 0x007E74D0 as retail

CScriptGameResourceObjectScriptedThingBase::CScriptGameResourceObjectScriptedThingBase(const CScriptGameResourceObjectScriptedThingBase& other)
    : CScriptGameResourceObjectBase(other), PImp(other.PImp)
{
}
namespace {
// Fidelity: scaffolding, not retail; never called. VC7.1 expands the implicit destructor in the class table's ??_G (0x007E7520) only when the unit also uses it directly.
template <class T> void DestroyDirectly(T* object) { object->T::~T(); }
template void DestroyDirectly<CScriptGameResourceObjectScriptedThingBase>(CScriptGameResourceObjectScriptedThingBase*);
}
