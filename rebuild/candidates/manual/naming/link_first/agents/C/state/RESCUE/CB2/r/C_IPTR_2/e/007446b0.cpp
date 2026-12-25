// CTCPerceiveThing::SetPerceivedThing(const CThing* thing) -- point PerceivedThing at the thing (through a temporary intelligent pointer) and add or remove the parent thing from the player GUI's perceiver drawing
// Leaf: SetPerceivedThing
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007446B0, 124 bytes. Callees: CBaseIntelligentPointer ctor 0x00A01B10 / SetPItem 0x00A01B90 / GetPItem 0x00A01B50 / dtor 0x00A01C10.
// Shape: `PerceivedThing = CIntelligentPointer(thing);` -- the temporary is built in the frame (vtable 0x01237F1C stored after the argument push), its inline operator= is SetPItem(other.GetPItem()), then its destructor.
//   (&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get()) @ 0x013B8790: CPlayerGui::AddPerceivingThing @ 0x004378F0 / RemovePerceivingThing @ 0x00437900 are
//   `mov ecx,[ecx+1B8h] ; jmp` forwarders to CDrawPerceivers (0x0064A2DB AddPerceivingThing / 0x0064639C); the catalog's
//   "_Cons_val<...>" labels on them are propagated.
// Shape: the CIntelligentPointer operator= names the GetPItem() CALL result (`item = other.GetPItem(); SetPItem(item);`), which
//   keeps the member's address (this of SetPItem) after the temporary's GetPItem call as retail; the inline form hoists it.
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
    PerceivedThing = CIntelligentPointer<const CThing>(thing);
    if (PerceivedThing.GetPItem())
        CPlayerGui::Get().AddPerceivingThing(GetParentThing());
    else
        CPlayerGui::Get().RemovePerceivingThing(GetParentThing());
}
