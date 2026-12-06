// CThingTrackNode::WorldUpdate() -- a track node does nothing per frame: returns false
// Leaf: ?WorldUpdate@CThingTrackNode@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008384F0, 3 bytes: xor al,al ; ret. ??_7CThingTrackNode 0x01272CE4 slot 19.
// Respell (agent BEH25, 2026-12-06, the 0x00837C70 unit): was the made-up non-virtual ?WorldUpdate@CThingTrackNode@@QAE_NXZ over a local class;
//   FableWin.pdb (0x027FC290) ?WorldUpdate@CThingTrackNode@@UAE_NXZ (one PDB set), the public virtual override of CThing's slot 19, declared by
//   engine/CThingTrackNode.h FABLE_RETAIL_CTHINGTRACKNODE_OVERRIDES (the ctor row 0x00837C70's opt-in set).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#define FABLE_RETAIL_CTHINGTRACKNODE
#define FABLE_RETAIL_CTHINGTRACKNODE_CTOR
#define FABLE_RETAIL_CTHINGTRACKNODE_OVERRIDES
#include "fable_string.h"
#include "engine/CThingTrackNode.h"

bool CThingTrackNode::WorldUpdate()
{
    return false;
}
