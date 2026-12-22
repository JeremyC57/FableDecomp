// CFeatDef::`scalar deleting destructor'(unsigned int flags) -- the destructor, then free the object when bit 0 is set
// Leaf: ??_GCFeatDef@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F2D300.
// Identity: slot 0 of the class table 0x012FB778, which the landed copy constructor 0x00F2D270 stores; FableWin.pdb and Ego_d.pdb list the function. The class destructor is
// compiler-generated and expanded: the CDefPointeeBase table store, then ~CResource 0x009FC550.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CFEATDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CFEATDEF_EMIT_VFTABLE
#include "fable_string.h"
#include "engine/CFeatDef.h"

namespace {
// Fidelity: scaffolding, not retail -- constructs an object through the header's scaffolding constructor, so that the unit emits the
// vftable and with it the deleting destructor.
CDefClassBase* EmitDef()
{
    return new CFeatDef(static_cast<CFeatDef::EmitVftable*>(0));
}
}
