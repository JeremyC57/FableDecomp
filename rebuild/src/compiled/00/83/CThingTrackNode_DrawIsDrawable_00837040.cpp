// CThingTrackNode::DrawIsDrawable() const -- a track node is drawn only while the editor is active: CThing::PeekComponent() 0x004C7A70, then
//   CMainGameComponent::IsEditorActive (vftable slot 9, a tail jump through [edx+24h])
// Leaf: ?DrawIsDrawable@CThingTrackNode@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00837040, 12 bytes: call 0x004C7A70 ; mov edx,[eax] ; mov ecx,eax ; jmp [edx+24h].
//   ??_7CThingTrackNode 0x01272CE4 slot 27.
// Respell (agent BEH25, 2026-12-06, the 0x00837C70 unit): was the made-up non-virtual ?DrawIsDrawable@CThingTrackNode@@QAE_NXZ over local
//   CThingTrackNode / CDisplayEngine models, binding a made-up ?GetDisplayEngine@CThingTrackNode@@QAEPAVCDisplayEngine@@XZ at 0x004C7A70 and an
//   unnamed slot 9. Now Ego_r.pdb (0x0082AB90) + FableWin.pdb (0x027FF4C0) ?DrawIsDrawable@CThingTrackNode@@UBE_NXZ (public virtual const,
//   engine/CThingTrackNode.h _OVERRIDES); the call binds 0x004C7A70's self ?PeekComponent@CThing@@QBEABVCMainGameComponent@@XZ (Ego_r + FableWin,
//   engine/CThing.h) and the slot call is Ego_r ?IsEditorActive@CMainGameComponent@@UBE_NXZ (engine/CMainGameComponent.h _EDITOR, slot 9
//   0x004197B0), as CThingTrackNode::ConstructFromLevelScript 0x00837EED calls it.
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
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_EDITOR
#include "fable_string.h"
#include "engine/CThingTrackNode.h"
#include "engine/CMainGameComponent.h"

bool CThingTrackNode::DrawIsDrawable() const
{
    return PeekComponent().IsEditorActive();
}
