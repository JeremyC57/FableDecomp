// Member getter at this+0xac. __fastcall this=ecx. pack(1) keeps the field at
// Leaf: ?GetObservedThingCurrentMeshHeight@CScriptedControl@NCameraModes@@UBEMXZ
// the retail byte offset (natural alignment would shift an odd one).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL
#define FABLE_RETAIL_CGAMEPLAYERINTERFACE_CTOR
#include "engine/NCameraModes_CScriptedControl.h"

float NCameraModes::CScriptedControl::GetObservedThingCurrentMeshHeight() const
{
    return ObservedThingMeshHeightOnInit;
}
