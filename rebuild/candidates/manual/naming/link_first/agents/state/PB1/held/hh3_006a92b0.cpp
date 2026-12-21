// CRecord_006a92b0::CRecord_006a92b0(long, long, long, long, unsigned char) -- four dword arguments and one byte copied into a 20-byte record
// Leaf: ??0CInitRumble@CJoystick@@QAE@MMMM_N@Z
// Name fix (PB1, kit PB1_HDRHOME_3): self respelt from ??0CRecord_006a92b0@@QAE@JJJJE@Z to the Ego_r.pdb + FableWin.pdb spelling
//   ??0CInitRumble@CJoystick@@QAE@MMMM_N@Z that the landed caller(s) already bind (wrong binding: they bound a non-row pick-any copy). The
//   row emits the body from the copy owner 0x006AB0E0's own declarations as the pick-any COMDAT through the address-of helper (rule-3 inline
//   + address-of home); comdat_cmp IDENTICAL to 0x006AB0E0's copy, grade MATCH.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A92B0, length 39 bytes.
// Callees: none. `ret 14h` = five argument slots (the byte is passed in a full slot and read with `mov cl`);
// the loads alternate between ecx and edx (the scheduler pipelines the copy). The manifest label
// "CDateAndTime::CDateAndTime" is propagated from a same-length body (CDateAndTime has seven dwords and
// no byte), so the class is named by address.
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_CCREATUREACTION_SPIRITHITRESPONSE_PASS26
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_ONHIT_PASS26
#define FABLE_RETAIL_CPLAYERGUI_ONHEROHIT_PASS26
#define FABLE_RETAIL_CTCCARRYING_PLAYERHIT_PASS26
#define FABLE_RETAIL_CJOYSTICK_INITRUMBLE_BODY_PASS26
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGGAMEOBJECT_ONHIT
#define FABLE_RETAIL_CTHINGCREATUREBASE_SETATTACKEDBYCREATURE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_CHITPARAMETERS_VECTOR_MEMBERS
#define FABLE_RETAIL_CJOYSTICK
#define FABLE_RETAIL_CJOYSTICK_VIRTUALS
#define FABLE_RETAIL_CINPUTMANAGER_JOYSTICKS
#define FABLE_RETAIL_CTCENEMY_ARETHINGSENEMIES
#define FABLE_RETAIL_CTCCARRYING_ISTHINGCARRYINGMELEEWEAPON
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_ADDEVENT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_NENTITYEVENTS_BASE_ORIGINAL_PASS26
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CMODEBASE_ORIGINAL_GETTYPE_PASS26
#include "engine/CThingPlayerCreature.h"
#include "engine/CInputManager.h"
#include "engine/CHitParameters.h"
#include "engine/CTCEnemy.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_CEventHitThing.h"
#include "engine/CCreatureAction_SpiritHitResponse.h"
#include "engine/NCreatureMode.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/ThingAlive.h"
#include "engine/CPlayerGui.h"
extern CInputManager* PInputManager;

namespace {
// Construction scaffolding (rule 3 home helper): the out-of-line construction makes VC7.1 emit the inline constructor's COMDAT
//   in this unit (retail 0x006A92B0 is that out-of-line copy); file-local, never called.
#pragma inline_depth(0)
CJoystick::CInitRumble* ConstructOne(float a0, float a1, float a2, float a3, bool a4)
{
    return new CJoystick::CInitRumble(a0, a1, a2, a3, a4);
}
#pragma inline_depth()
}