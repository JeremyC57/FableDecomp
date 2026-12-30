// CTCPerceiveThing::SetPerceivedThing(const CThing* thing) -- point PerceivedThing at the thing (through a temporary intelligent pointer) and add or remove the parent thing from the player GUI's perceiver drawing
// Leaf: ?SetPerceivedThing@CTCPerceiveThing@@QAEXPBVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007446B0, 124 bytes. Callees: CBaseIntelligentPointer ctor 0x00A01B10 / SetPItem 0x00A01B90 / GetPItem 0x00A01B50 / dtor 0x00A01C10.
// Shape: `PerceivedThing = CIntelligentPointer(thing);` -- the temporary is built in the frame (vtable 0x01237F1C stored after the argument push), its inline operator= is SetPItem(other.GetPItem()), then its destructor.
//   (&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get()) @ 0x013B8790: CPlayerGui::AddPerceivingThing @ 0x004378F0 / RemovePerceivingThing @ 0x00437900 are
//   `mov ecx,[ecx+1B8h] ; jmp` forwarders to CDrawPerceivers (0x0064A2DB AddPerceivingThing / 0x0064639C); the catalog's
//   "_Cons_val<...>" labels on them are propagated.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_PERCEIVERS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCPerceiveThing.h"
#include "engine/CPlayerGui.h"

void CTCPerceiveThing::SetPerceivedThing(const CThing* thing)
{
    PerceivedThing = thing;
    if (PerceivedThing.GetPItem())
        CPlayerGui::Get().AddPerceivingThing(GetParentThing());
    else
        CPlayerGui::Get().RemovePerceivingThing(GetParentThing());
}
