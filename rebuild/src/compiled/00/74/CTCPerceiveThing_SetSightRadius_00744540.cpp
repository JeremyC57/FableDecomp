// CTCPerceiveThing::SetSightRadius(float radius) -- an explicit radius is stored as is; -1 means "use the def's SightRadius" and raises ExtendedSightRadius to it when it is larger
// Retail: Fable.exe (TLC, VC7.1) @ 0x00744540, 59 bytes. No callees. 0x0122DEE0 = -1.0f.
// Layout: engine/CTCPerceiveThing.h (PDef_Object +0x34, SightRadius +0x40, ExtendedSightRadius +0x44) and
//   engine/CPerceivedThingDef.h (SightRadius +0x30).
// Shape: `radius != -1` with its own return; the def value compared against ExtendedSightRadius with `fcom` before the `fst`
//   into SightRadius, the larger value stored from the x87 (`fstp`) or popped (`fstp st(0)`): the comparison uses the def value.
// Leaf: ?SetSightRadius@CTCPerceiveThing@@QAEXM@Z
// NF547 (2026-11-30; NF545 lead, item 1, port_onto_header R522-7, unit 00744ed0): was ?SetSightRadius@CTCPerceiveThing_Methods@@QAEXM@Z
//   (a row-local `_Methods` carrier with a GetDef() cast of PDef_Object); now the member of engine/CTCPerceiveThing.h in the preamble of
//   the landed OnCreate 0x00744ED0 (FABLE_RETAIL_CTCPERCEIVETHING + _AWARENESS + _RADII: the typed PDef +0x34), whose same-TU copy of this
//   body (expanded in OnCreate) becomes `inline` in the same unit; this row defines it `inline` too and emits its pick-any copy through
//   the anonymous-namespace helper below (NF535-1 / NF540-3 row-carried form, as the landed 0x007AA840), so both copies are COMDAT. Ego_r.pdb / FableWin.pdb ?SetSightRadius@CTCPerceiveThing@@QAEXM@Z.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CPERCEIVEDTHINGDEF
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CTCPERCEIVETHING_RADII
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CPerceivedThingDef.h"
#include "engine/CTCPerceiveThing.h"

// 0x0122DEE0 is the compiler's -1.0f literal __real@bf800000 (NF239, 2026-11-22, coordinator ruling 4 nf237: ?g_fMinusOne@@3MA is
//   in no PDB; was `extern float g_fMinusOne`).

inline void CTCPerceiveThing::SetSightRadius(float radius)
{
    if (radius != -1.0f) {
        SightRadius = radius;
        return;
    }
    SightRadius = PDef->SightRadius;
    if (SightRadius > ExtendedSightRadius)
        ExtendedSightRadius = SightRadius;
}

namespace {
class CTCPerceiveThingEmit { public: static void Use(CTCPerceiveThing& perceive, float radius); };
// Fidelity: scaffolding, not retail: makes VC7.1 emit the inline public member (the row's leaf) as a pick-any COMDAT; internal to this TU,
//   never called.
#pragma inline_depth(0)
void CTCPerceiveThingEmit::Use(CTCPerceiveThing& perceive, float radius)
{
    perceive.SetSightRadius(radius);
}
#pragma inline_depth()
}
