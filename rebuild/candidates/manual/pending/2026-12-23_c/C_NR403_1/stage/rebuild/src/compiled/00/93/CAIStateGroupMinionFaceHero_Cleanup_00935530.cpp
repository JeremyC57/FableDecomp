// CAIStateGroup_MinionFaceHero::Cleanup() -- drop the hero pointer and stamp the cleanup frame.
// Leaf: ?Cleanup@CAIStateGroup_MinionFaceHero@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00935530, length 74 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, SetPItem @ 0x00A01B90 (twice),
// GetPItem @ 0x00A01B50, ~CBaseIntelligentPointer @ 0x00A01C10 (all on the 8-byte frame temporary), then
// CWorld::GetFrame @ 0x0049D870 (__fastcall, no arguments).
// `Hero = 0` goes through a converting CIntelligentPointer<const CThingPlayerCreature> temporary (base constructor, vtable 0x01237F14 =
// CIntelligentPointer<const CThingPlayerCreature>, SetPItem(0)) and the inline assignment `SetPItem(other.GetPItem())`
// on the member at +0x14; the temporary is destroyed before the frame read; FrameLastLookedAtHero at +0x1c.
// Class: engine/CAIStateGroup_MinionFaceHero.h, members as in Ego_r.pdb (Hero +0x14, FrameLastLookedAtHero +0x1c).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO_ALLOC_DECLS
#define FABLE_RETAIL_CAISTATEGROUP_MINIONFACEHERO_OVERRIDES
#define FABLE_RETAIL_CWORLD
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CAIStateGroup_MinionFaceHero.h"
#include "engine/CWorld.h"

void CAIStateGroup_MinionFaceHero::Cleanup()
{
    Hero = 0;
    FrameLastLookedAtHero = CWorld::GetFrame();
}
