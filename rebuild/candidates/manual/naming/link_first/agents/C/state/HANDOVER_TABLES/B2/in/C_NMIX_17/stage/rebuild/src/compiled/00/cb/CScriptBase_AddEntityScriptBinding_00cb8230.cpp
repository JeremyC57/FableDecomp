// CScriptBase::AddEntityScriptBinding(CEntityScriptBindingBase* binding) -- take ownership of an entity-script binding through a counted pointer and file it under its name in EntityScriptBindings
// Leaf: ?AddEntityScriptBinding@CScriptBase@@QAEXPAVCEntityScriptBindingBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CB8230, length 189 bytes (`ret 4`).
// Identity: Ego_r.pdb / FableWin.pdb ?AddEntityScriptBinding@CScriptBase@@QAEXPAVCEntityScriptBindingBase@@@Z.
// Callees: CEntityScriptBindingBase::GetEntityScriptName (slot 0), operator new 0x00BFEA1A (the 12-byte count block), CCountedPointer<CEntityScriptBindingBase>::DeleteData
//   0x00CB8D30 (its address goes into the block), CCharString(const CCharString&) 0x0099EC30, vector<pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > >::push_back
//   0x00CBD310, operator delete 0x00BFE9BC, ~CCharString 0x0099EAE0.
// Layout: EntityScriptBindings +0x18 (vector, Compare +0x24, Dirty +0x25).
// Shape: the counted pointer is built from the raw binding, then CVectorMap::Insert(key, value) is expanded: push_back of a pair temporary, its destruction, Dirty = true.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_SLONGMAP
#define FABLE_RETAIL_CSCRIPTBASE_TYPED_MEMBERS_PASS33
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE        // 0x00CBD310
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CScriptBase.h"
#include "engine/CEntityScriptBindingBase.h"

void CScriptBase::AddEntityScriptBinding(CEntityScriptBindingBase* binding)
{
    const CCharString& name = binding->GetEntityScriptName();
    CCountedPointer<CEntityScriptBindingBase> pointer(binding);
    EntityScriptBindings.Insert(name, pointer);
}
