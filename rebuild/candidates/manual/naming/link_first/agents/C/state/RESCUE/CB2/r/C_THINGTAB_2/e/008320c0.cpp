// CThingAICreature::~CThingAICreature() -- AI creature dtor: drop the brain and leave any creature interaction, then the member dtors in reverse order (the suspender set, the brain and brain-output counted pointers, the debug primitive-handle list, the brain-name string, five creature/building thing pointers, the relationships-init counted pointer) and ~CThingCreatureBase
// Leaf: ??1CThingAICreature@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008320C0, 414 bytes, tail jump to the base destructor.
// Identity: the first store is vtable 0x0127293C, RTTI `.?AVCThingAICreature@@` (rtti_bases: CThingAICreature :
//   CThingCreatureBase : CThingGameObject : CThingPhysical : CThing ...); its slot 0 is the scalar deleting dtor 0x008359C0.
//   Ego_r.pdb has `??1CThingAICreature@@UAE@XZ`. The catalog label `CTCTavernGame::~CTCTavernGame` is wrong (CTCTavernGame's
//   implicit dtor is 0x005EDA50, chunk 562). The tail jump goes to 0x006661B0 (`??1CThingCreatureBase@@UAE@XZ`).
// Callees: operator delete 0x00BFE9BC (count blocks), CThingCreatureBase::RemoveFromCreatureInteraction 0x006629B0 (Ego_r
//   `?RemoveFromCreatureInteraction@CThingCreatureBase@@QAEXXZ`; its body reads PCreatureInteraction +0x12C / +0x130),
//   std::_Rb_tree<void*,void*,_Identity<void*>,less<void*>,allocator<void*> >::_M_erase 0x00834FD0 (out of line, recursive,
//   frees each node), free 0x00BFEA14 (tree header, list sentinel), std::_List_base<CEnginePrimitiveHandle>::clear
//   0x00834F90 (out of line: each element's slot-0 destructor, then the node free), ~CCharString 0x0099EAE0,
//   ~CBaseIntelligentPointer 0x00A01C10 (five times), CThingCreatureBase::~CThingCreatureBase 0x006661B0 (tail jump);
//   indirect calls: each count block's DeleteFunc on the last release.
// Layout: engine/CThingAICreature.h (retail STLport sizes, sizeof 0x1D8) gives every offset used here: RelationshipsInit
//   +0x160, HomeBuilding +0x168, WorkBuilding +0x170, Father/Mother/SpouseCreature +0x178/+0x180/+0x188,
//   OverridingBrainName +0x190, DebugRenderHandles +0x194, PCurrentBrainOutput +0x1A0, PBrain +0x1A8, Suspenders +0x1CC;
//   engine/CThingCreatureBase.h gives PCreatureInteraction +0x12C. Both headers flatten the vptr into a data member, so they
//   cannot drive a virtual destructor chain: local models with the same offsets (NOTES.md "Header debt").
// Shape: user-written dtor `PBrain.Reset(0); if (!PCreatureInteraction.IsNull()) RemoveFromCreatureInteraction();`.
//   CCountedPointer::Reset(0) inlines to the release then `Info = 0; Data = 0;` (Info first), the member dtor to the
//   release then `Data = 0; Info = 0;`. STLport ~_Rb_tree is the inline clear() then the header free.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGBODYREORIENTER_DTOR_DECL
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONDIE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONKILL
#define FABLE_RETAIL_CTHINGCREATUREBASE_SAVE
#define FABLE_RETAIL_CTHINGCREATUREBASE_WORLDUPDATE
#define FABLE_RETAIL_CTHINGCREATUREBASE_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGCREATUREBASE_CONSTRUCT
#define FABLE_RETAIL_CTHINGCREATUREBASE_ONCOLLISION
#define FABLE_RETAIL_CREATURE_ONCREATE_PASS27
#define FABLE_RETAIL_CTHINGCREATUREBASE_TYPED_MEMBERS
#define FABLE_RETAIL_CTHINGCREATUREBASE_OVERRIDES
#define FABLE_RETAIL_CTHINGCREATUREBASE_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // only declared: DeleteData<CAIBrain> is 0x00834A10
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_SET_EMPTY
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_ERASE_KEY_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_DECL_ONLY
#define FABLE_RETAIL_CTHINGCREATUREBASE_INTERACTION
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_CTOR
#define FABLE_RETAIL_CTHINGAICREATURE_TYPED_MEMBERS
#define FABLE_RETAIL_CTHINGAICREATURE_SUSPENDERS
#define FABLE_RETAIL_CTHINGAICREATURE_ONCOLLISION
#define FABLE_RETAIL_CTHINGAICREATURE_OVERRIDES
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThingAICreature.h"

CThingAICreature::~CThingAICreature()
{
    PBrain.Reset(0);
    if (!PCreatureInteraction.IsNull())
        RemoveFromCreatureInteraction();
}