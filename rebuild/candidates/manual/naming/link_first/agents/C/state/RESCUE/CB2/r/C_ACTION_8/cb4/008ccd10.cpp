// CCreatureAction_BalverineBreakOffFromCombatLong::CCreatureAction_BalverineBreakOffFromCombatLong() -- base CCombatActionBase(50) then this class's vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CCD10, oracle length 20 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; push 0x32 ; mov esi,ecx ; call CCombatActionBase::CCombatActionBase ; mov dword ptr [esi],offset CCreatureAction_BalverineBreakOffFromCombatLong::`vftable' ; mov eax,esi ; pop esi ; ret
// Default constructor that passes the constant 50 (0x32) to the base constructor @ 0x00857E40
// (an identifier/type code of this class in the base's scheme) and installs this class's vtable
// (0x01283CEC, named through rtti-vtables.tsv). One of 12 bodies of this shape.
// Base constructor 0x00857E40: ??0CCombatActionBase@@IAE@J@Z (Ego_r.pdb, FableWin.pdb), protected. The class is the shared header's
//   polymorphic one, the same prelude as the class's Clone row 0x008CD3D0, so the class table is the full one.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CCREATUREACTION_BALVERINEBREAKOFFFROMCOMBATLONG_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BALVERINEBREAKOFFFROMCOMBATLONG_DEFAULTCTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_KRAKEN_ROAR
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureAction_BalverineBreakOffFromCombatLong.h"

CCreatureAction_BalverineBreakOffFromCombatLong::CCreatureAction_BalverineBreakOffFromCombatLong()
    : CCombatActionBase(50)
{
}
