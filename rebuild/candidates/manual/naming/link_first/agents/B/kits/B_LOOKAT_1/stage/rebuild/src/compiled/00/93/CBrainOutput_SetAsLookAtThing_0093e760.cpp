// Leaf: ?SetAsLookAtThing@CBrainOutput@@QAEXABVCThing@@J@Z
// CBrainOutput::SetAsLookAtThing(const CThing& thing, long lookFlags) -- add the look-at type, point LookAtThing at the thing through a
//   temporary intelligent pointer, record the flags.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0093E760, length 85 bytes.
// Names: ?SetAsLookAtThing@CBrainOutput@@QAEXABVCThing@@J@Z (FableWin.pdb ai_state_group_actions.obj + Ego_r.pdb; retail symbol map);
//   the thing is a const reference. Was the local stand-in spelling ?SetAsLookAtThing@CBrainOutput@@QAEXPBVCThing@@J@Z (pointer), so the
//   six callers that spell the PDB name (0x00955620, 0x00963A50, 0x0097D6F0, 0x0097E380, 0x0097E890, 0x0097EC00) resolved to 0x00972CC0's
//   pick-any copy (link-first group 2).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, ::SetPItem @ 0x00A01B90 (x2), ::GetPItem @ 0x00A01B50,
//   ::~CBaseIntelligentPointer @ 0x00A01C10 -- all on the 8-byte temporary in the frame and on LookAtThing (+0x40).
// Shape: the body is engine/campfire_types.h's inline (FABLE_RETAIL_CBRAINOUTPUT_INLINE; `Types |= 4`, the temporary
//   CIntelligentPointer<const CThing> in a nested scope so its destructor runs before the LookFlags store). Other objects (0x00972CC0,
//   0x0093DDE0) emit this as a pick-any COMDAT, so this row is its home in rule-3 form (b): the header's inline body, emitted here through
//   an address-of helper (pick-any, comdat_cmp IDENTICAL to 0x00972CC0's copy). A strong definition here would collide (LNK2005).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CBRAINOUTPUT_ONLY
#define FABLE_RETAIL_CBRAINOUTPUT_ACTION_CALLED_PASS24
#define FABLE_RETAIL_CBRAINOUTPUT_INLINE
#include "engine/campfire_types.h"
namespace {
// Fidelity: scaffolding, not retail: the address of the header's inline SetAsLookAtThing, so this TU emits its pick-any COMDAT (the
// home). Internal to this TU.
typedef void (CBrainOutput::*SetAsLookAtThingPtr)(const CThing&, long);
template<SetAsLookAtThingPtr F> struct CAddressOfSetAsLookAtThing { static SetAsLookAtThingPtr Get() { return F; } };
template struct CAddressOfSetAsLookAtThing<&CBrainOutput::SetAsLookAtThing>;
}
