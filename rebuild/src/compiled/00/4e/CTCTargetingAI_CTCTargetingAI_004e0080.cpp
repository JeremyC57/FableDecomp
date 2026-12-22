// CTCTargetingAI::~CTCTargetingAI() -- the implicit destructor: ThingsToNotAttack (+0x48) through ~_List_base<CIntelligentPointer<CThing> > 0x004B8940, PScriptTargetOverride (+0x40) and PBestEnemyCreatureForAttack (+0x38) through ~CBaseIntelligentPointer 0x00A01C10, then ~CTCTargetingBase 0x004DA8B7 (tail jump)
// Leaf: ??1CTCTargetingAI@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E0080, length 35 bytes; thiscall, size-optimised TU.
// Identity (agentNF69, found while porting q10855's binders): its only caller is the CTCTargetingAI ??_G 0x004E0064 (slot 0 of the
//   CTCTargetingAI vtable; RTTI CTCTargetingAI : CTCTargetingBase), and the members it destroys are Ego_r.pdb's CTCTargetingAI members
//   (struct_layouts_egor.tsv: CIntelligentPointer<CThingCreatureBase> PBestEnemyCreatureForAttack 56, PScriptTargetOverride 64,
//   list<CIntelligentPointer<CThing> > ThingsToNotAttack 72) at the same offsets; Ego_r.pdb / FableWin.pdb ??1CTCTargetingAI@@UAE@XZ.
//   Was the generated _unattributed::~CAggregate_004e0080 stand-in (CMember_004da8b7 / CMember_004b8940 members).
// Layout: engine/CTCTargetingAI.h (FABLE_RETAIL_CTCTARGETINGAI_ATTACK) on engine/CTCTargetingBase.h (FABLE_RETAIL_UPDATE_NEAREST_INTERESTING).
// Shape: no vtable store, the implicit destructor (hdr/ overlay opt-ins FABLE_RETAIL_CTCTARGETINGAI_IMPLICIT_DTOR and
//   FABLE_RETAIL_CTCTARGETINGBASE_IMPLICIT_DTOR leave out the PDB-generated user declarations); ~_List_base out of line
//   (it calls ~_List_base 0x004B8940, a speed-mode copy); DestroyOne (a destruction by name, ungraded) makes VC7.1 emit
//   the out-of-line implicit ??1.
// B_LISTSWAP_1 (2026-12-22): the call was spelt ~list; with the ordinary inline header bodies this size-mode TU expands ~list and calls ~_List_base.
#pragma optimize("s", on)
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_UPDATE_NEAREST_INTERESTING
#define FABLE_RETAIL_CTCTARGETINGBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CTCTARGETINGAI_ATTACK
#define FABLE_RETAIL_CTCTARGETINGAI_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE            // clear 0x004B8050 stays a call in the copies
#define FABLE_RETAIL_STLP_LIST_CTHING_POINTER_DTORS_SPEED_BODY   // speed-mode copies of ~list and ~_List_base, as in their homes (0x004B96F0, 0x004B8940)
#include "engine/CThing.h"
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_containers.h"
#pragma optimize("s", on)   // the opt-in above ends in the command-line mode; this row and its end-of-TU copies are size-mode
#include "engine/CTCTargetingAI.h"

// Emission helper: destroying the object by name is what makes VC7.1 emit the out-of-line implicit ??1.
void DestroyOne(CTCTargetingAI* object)
{
    object->CTCTargetingAI::~CTCTargetingAI();
}
