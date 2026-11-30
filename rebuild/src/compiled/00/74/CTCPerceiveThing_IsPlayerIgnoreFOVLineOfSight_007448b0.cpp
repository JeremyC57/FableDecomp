// CTCPerceiveThing::IsPlayerIgnoreFOVLineOfSight() -- the perceived thing exists, is a player (type byte 2 at +0x10) and is in line of sight ignoring the field of view
// Retail: Fable.exe (TLC, VC7.1) @ 0x007448B0, 51 bytes (catalogued as IsPlayerExtendedLineOfSight: the landed twins 0x00744830 /
//   0x00744870 test LineOfSight +0x2d / ExtendedLineOfSight +0x2e, this one tests IgnoreFOVLineOfSight +0x2f).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (twice, on PerceivedThing +0x0c).
// Layout: engine/CTCPerceiveThing.h (PerceivedThing +0x0c, IgnoreFOVLineOfSight +0x2f); CThing +0x10 = the thing type byte.
// Shape: nested ifs with a long 0/1 result; the pointer object's address kept in esi across both GetPItem calls.
// Leaf: ?IsPlayerIgnoreFOVLineOfSight@CTCPerceiveThing@@QBE_NXZ
// NF545 (2026-11-30; item 1, NF542 screen score 2, port_onto_header R522-7): was ?IsPlayerIgnoreFOVLineOfSight@CTCPerceiveThing_Methods@@QBEJXZ
//   (the row-local _Methods carrier, a long result and a reinterpret_cast view of PerceivedThing); now defined on the real class of
//   engine/CTCPerceiveThing.h (FABLE_RETAIL_CTCPERCEIVETHING_SMELL: PerceivedThing is CIntelligentPointer<const CThing>), bool as the PDB;
//   `return a && b && c;` keeps retail's `mov eax,1` / `xor eax,eax` (nested ifs returning true give `mov al,1`).
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CTCPerceiveThing.h"

bool CTCPerceiveThing::IsPlayerIgnoreFOVLineOfSight() const
{
    return PerceivedThing.Get() && PerceivedThing.Get()->GetType() == 2 && IgnoreFOVLineOfSight;
}
