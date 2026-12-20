// CCreatureAction_StabbedToDeath::FinishAction() -- the base action's FinishAction, then kill the stabbed creature (CThing::Kill(true) on PCreature)
// Leaf: ?FinishAction@CCreatureAction_StabbedToDeath@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0087E840, 27 bytes, `ret`.
// Identity (LF18, kit LF18_STABFINISH_1): slot 4 of CCreatureAction_StabbedToDeath's vftable 0x01277B74 (RTTI .?AVCCreatureAction_StabbedToDeath@@
//   : CCreatureActionBase; rebuild/manifest/rtti-vtables-full.tsv), named in two PDB sets: Ego_r.pdb / FableWin.pdb
//   ?FinishAction@CCreatureAction_StabbedToDeath@@UAEXXZ (Ego_r combat_action_stealth.obj 0x00841EE0, right after PerformAction 0x00841ED0, as
//   retail's slot 3 0x0087E830 PerformAction precedes it). Was CCreatureAction_Die's spelling (the Die override 0x008ED830, slot 4 of
//   0x01287FC4, is byte-identical: both call the base FinishAction and kill PCreature), a group-1 collision.
// Callees: CCreatureActionBase::FinishAction 0x00694430, CBaseIntelligentPointer::GetPItem 0x00A01B50 (PCreature +0x08), CThing::Kill 0x004C9B80.
// Model: the shared engine/CCreatureAction_StabbedToDeath.h virtual model (FABLE_RETAIL_CCREATUREACTION_STABBEDTODEATH_VIRTUAL_MODEL) over
//   engine/CCreatureActionBase.h with its PCreature member (FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE, Ego_r +0x08); replaces the row-local
//   Base / CCreatureAction_Die / RetObj / SubObj models.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_PCREATURE
#define FABLE_RETAIL_CCREATUREACTION_STABBEDTODEATH_VIRTUAL_MODEL
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCreatureAction_StabbedToDeath.h"

void CCreatureAction_StabbedToDeath::FinishAction()
{
    CCreatureActionBase::FinishAction();
    PCreature->Kill(true);
}
