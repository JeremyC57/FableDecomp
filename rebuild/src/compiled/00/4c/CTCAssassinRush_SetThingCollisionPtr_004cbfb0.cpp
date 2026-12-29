// CTCAssassinRush::SetThingCollisionPtr(CThing* thing) -- unless the trail delay has started, CollidedThing is pointed at the thing (through a converting CIntelligentPointer<CThing> temporary)
// Leaf: ?SetThingCollisionPtr@CTCAssassinRush@@QAEXPAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004CBFB0, length 78 bytes.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, SetPItem @ 0x00A01B90 (twice), GetPItem @ 0x00A01B50,
// ~CBaseIntelligentPointer @ 0x00A01C10. Vtable 0x01238C6C = CIntelligentPointer<CThing> (rtti-vtables.tsv). Ego_r.pdb:
// `?SetThingCollisionPtr@CTCAssassinRush@@QAEXPAVCThing@@@Z`; StartTrailDelay +0x2c, PositionStartedFrom +0x2d (unaligned
// C3DVector), CollidedThing +0x39 (unaligned CIntelligentPointer<CThing>) -- the retail body uses the PDB offsets.
// Shape: the assignment of a CThing* builds a temporary CIntelligentPointer<CThing> (base constructor, class table 0x01238C6C, SetPItem),
//   the inline operator= copies it (GetPItem, SetPItem) and the temporary is destroyed by the base destructor
// The class and its members come from the shared header.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CDEFPOINTER
#define FABLE_RETAIL_CTCASSASSINRUSH_SETTHINGCOLLISIONPTR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CThing.h"
class CSpecialAbilitiesAssassinRushDef;
class CCreatureActionBase;
class CThingCreatureBase;
class CTCPhysicsBase;
#include "engine/CTCAssassinRush.h"

void CTCAssassinRush::SetThingCollisionPtr(CThing* thing)
{
    if (!StartTrailDelay)
        CollidedThing = thing;
}
