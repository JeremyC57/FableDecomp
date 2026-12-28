// CScriptGameResourceObjectScriptedThingBase::CScriptGameResourceObjectScriptedThingBase(const CScriptGameResourceObjectScriptedThingBase& other) -- copy constructor: CBaseObject copy, own vtable, add-ref copy of the PImp counted pointer
// Leaf: ??0CScriptGameResourceObjectScriptedThingBase@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00905330, length 45 bytes.
// Callees: CBaseObject::CBaseObject(const CBaseObject&) @ 0x0099A390 (stores the CBaseObject vtable
// 0x0129A7D8 and clears the intelligent-pointer link at +4: a copied object starts unlinked).
// Vtable: 0x0127094C (CScriptGameResourceObjectScriptedThingBase, rtti-vtables.tsv).
// Shape: `other` loaded into edi and pushed for the base copy constructor; the derived vtable store
// follows the base call, then the counted pointer at +8 {Data, Info} is copied by its own inline copy
// constructor (a member object, so it is scheduled after the vtable store) and the shared count block
#define FABLE_RETAIL_BASE_OBJECT
#include <new>
#include "engine/CCountedPointer.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"

// Fidelity: scaffolding, not retail. These helpers use the handle and its implicit copy constructor, so that the compiler writes them.
namespace {
void ReferenceScriptedThingHandleCtor()
{
    CScriptGameResourceObjectScriptedThingBase handles[2];
}
void CopyHandle(void* where, const CScriptGameResourceObjectScriptedThingBase& other)
{
    new (where) CScriptGameResourceObjectScriptedThingBase(other);
}
}
