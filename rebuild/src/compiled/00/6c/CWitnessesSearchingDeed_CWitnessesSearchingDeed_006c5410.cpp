// CWitnessesSearchingDeed::CWitnessesSearchingDeed(long handle, EOpinionDeedType type, CThingAICreature* recipient, EOpinionPostDeedType postType, CFaction* faction, bool reverseFactionSearch) -- an opinion deed waiting for witnesses: handle, deed type, the recipient (intelligent pointer), post type, faction and the reverse-faction-search flag
// Retail: Fable.exe (TLC, VC7.1) @ 0x006C5410, 73 bytes (+7 int3 padding), thiscall, `ret 18h`.
// Layout: Ego_r.pdb CWitnessesSearchingDeed (28 bytes): DeedHandle +0x00, DeedType +0x04, Recipient
//   (CIntelligentPointer<CThingAICreature>, 8 bytes) +0x08, PostType +0x10, PFaction +0x14, ReverseFactionSearch +0x18.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, ::SetPItem 0x00A01B90 (names as the landed
//   CThingSoundEmitter::~CThingSoundEmitter 0x00836A50); CIntelligentPointer<CThingAICreature> vtable 0x0123E7E0.
// Shape: init list; the pointer member's inline ctor runs the base ctor out of line, stores its own vtable, then
//   SetPItem(recipient). No EH frame (the deed is built in a TU without /EHsc).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/007bb1f0/respell/006c5410 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ??0CWitnessesSearchingDeed@@QAE@JW4EOpinionDeedType@@PAVCThingAICreature@@W4EOpinionPostDeedType@@PBVCFaction@@_N@Z
#define FABLE_RETAIL_POST_DEED_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_C3DVECTOR
class CThing;
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#include "engine/CThingAICreature.h"
#include "engine/CWitnessesSearchingDeed.h"

CWitnessesSearchingDeed::CWitnessesSearchingDeed(long handle, EOpinionDeedType type,
    CThingAICreature* recipient, EOpinionPostDeedType post, const CFaction* faction, bool reverse)
    : DeedHandle(handle), DeedType(type), Recipient(recipient), PostType(post),
      PFaction(faction), ReverseFactionSearch(reverse)
{
}
