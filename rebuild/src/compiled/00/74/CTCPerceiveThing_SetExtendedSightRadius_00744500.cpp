// CTCPerceiveThing::SetExtendedSightRadius(float radius) -- an explicit radius is stored as is; -1 means "use the def's ExtendedSightRadius, but never less than SightRadius"
// Retail: Fable.exe (TLC, VC7.1) @ 0x00744500, 57 bytes (catalogued as SetSightRadius; it writes ExtendedSightRadius +0x44 -- the
//   0x00744540 twin writes SightRadius +0x40). No callees. 0x0122DEE0 = -1.0f.
// Layout: engine/CTCPerceiveThing.h (PDef_Object +0x34, SightRadius +0x40, ExtendedSightRadius +0x44) and
//   engine/CPerceivedThingDef.h (ExtendedSightRadius +0x34).
// Shape: `radius != -1` (fucompp, `test ah,44h ; jnp`) with its own return; the def value stored with `fst` and compared
//   against SightRadius (`test ah,5 ; jp` = `<`), the clamp copying SightRadius as a dword.
// Leaf: ?SetExtendedSightRadius@CTCPerceiveThing@@QAEXM@Z
// NF547 (2026-11-30; NF545 lead, item 1, port_onto_header R522-7, unit 00744ed0): was ?SetExtendedSightRadius@CTCPerceiveThing_Methods@@QAEXM@Z
//   (a row-local `_Methods` carrier with a GetDef() cast of PDef_Object); now the member of engine/CTCPerceiveThing.h in the preamble of
//   the landed OnCreate 0x00744ED0 (FABLE_RETAIL_CTCPERCEIVETHING + _AWARENESS + _RADII: the typed PDef +0x34), whose same-TU copy of this
//   body (expanded in OnCreate) becomes `inline` in the same unit; this row defines it `inline` too and emits its pick-any copy through
//   the anonymous-namespace helper below (NF535-1 / NF540-3 row-carried form, as the landed 0x007AA840), so both copies are COMDAT. Ego_r.pdb / FableWin.pdb ?SetExtendedSightRadius@CTCPerceiveThing@@QAEXM@Z.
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

inline void CTCPerceiveThing::SetExtendedSightRadius(float radius)
{
    if (radius != -1.0f) {
        ExtendedSightRadius = radius;
        return;
    }
    ExtendedSightRadius = PDef->ExtendedSightRadius;
    if (ExtendedSightRadius < SightRadius)
        ExtendedSightRadius = SightRadius;
}

namespace {
class CTCPerceiveThingEmit { public: static void Use(CTCPerceiveThing& perceive, float radius); };
// Fidelity: scaffolding, not retail: makes VC7.1 emit the inline public member (the row's leaf) as a pick-any COMDAT; internal to this TU,
//   never called.
#pragma inline_depth(0)
void CTCPerceiveThingEmit::Use(CTCPerceiveThing& perceive, float radius)
{
    perceive.SetExtendedSightRadius(radius);
}
#pragma inline_depth()
}
