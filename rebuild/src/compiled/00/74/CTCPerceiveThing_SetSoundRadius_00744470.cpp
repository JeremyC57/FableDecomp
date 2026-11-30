// CTCPerceiveThing::SetSoundRadius(float radius) -- an explicit radius is stored as is; -1 means "use the def's SoundRadius" (use the definition default for the -1 sentinel)
// Leaf: ?SetSoundRadius@CTCPerceiveThing@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00744470, thiscall, `ret 4`. No callees.
// Layout: engine/CTCPerceiveThing.h (PDef +0x34, SoundRadius +0x3c) and engine/CPerceivedThingDef.h (SoundRadius +0x38).
// NF549 (2026-11-30; F547-2, ruling NF547-2, unit 00744ed0): the row defined the PDB spelling strong on a renaming-include
//   CTCPerceiveThing view (`#define CTCPerceiveThing CTCPerceiveThing_HeaderLayout`, a reinterpret_cast of PDef_Object), beside OnCreate
//   0x00744ED0's strong same-TU copy (two strong definitions of one symbol). Now the member of engine/CTCPerceiveThing.h in OnCreate's
//   preamble (FABLE_RETAIL_CTCPERCEIVETHING + _AWARENESS + _RADII: the typed PDef +0x34), whose same-TU copy becomes `inline` in the
//   same unit; this row defines it `inline` too and emits its pick-any copy through the anonymous-namespace helper below (NF535-1 /
//   NF540-3 row-carried form, as the landed 0x00744500 / 0x00744540), so both copies are COMDAT. Ego_r.pdb / FableWin.pdb
//   ?SetSoundRadius@CTCPerceiveThing@@QAEXM@Z.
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

inline void CTCPerceiveThing::SetSoundRadius(float radius)
{
    if (radius != -1.0f)
        SoundRadius = radius;
    else
        SoundRadius = PDef->SoundRadius;
}

namespace {
class CTCPerceiveThingEmit { public: static void Use(CTCPerceiveThing& perceive, float radius); };
// Fidelity: scaffolding, not retail: makes VC7.1 emit the inline public member (the row's leaf) as a pick-any COMDAT; internal to this TU,
//   never called.
#pragma inline_depth(0)
void CTCPerceiveThingEmit::Use(CTCPerceiveThing& perceive, float radius)
{
    perceive.SetSoundRadius(radius);
}
#pragma inline_depth()
}
