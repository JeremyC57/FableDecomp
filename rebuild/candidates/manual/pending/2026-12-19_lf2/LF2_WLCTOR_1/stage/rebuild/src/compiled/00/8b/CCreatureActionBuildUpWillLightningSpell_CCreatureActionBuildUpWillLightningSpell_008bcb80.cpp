// CCreatureAction_BuildUpWillLightningSpell::CCreatureAction_BuildUpWillLightningSpell(CThingCreatureBase&) -- base CCombatActionBase(owner, 140, zeroed CSoundPair), then animation "WILL_LOOP_LIGHTNING"
// Leaf: ??0CCreatureAction_BuildUpWillLightningSpell@@QAE@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BCB80, oracle length 90 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,8 ; xor eax,eax ; push esi ; mov [esp+4],eax ; mov [esp+8],eax ; lea eax,[esp+4] ; push eax ; mov esi,ecx ; mov ecx,[esp+14h] ; push 0x8c ; push ecx ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase ; push -1 ; push offset lit ; lea ecx,[esp+18h] ; mov dword ptr [esi],offset vftable ; call CCharString::CCharString ; lea edx,[esp+10h] ; push edx ; mov ecx,esi ; call SetAnimationName ; lea ecx,[esp+10h] ; call CCharString::~CCharString ; mov eax,esi ; pop esi ; add esp,8 ; ret 4
// Combat-action constructor: the base @ 0x00858030 takes the owner, the action code 140 (0x8c)
// and a two-dword sound pair built zeroed on the stack by its inline constructor (register-zeroed
// stores: an embedded object's inline ctor), then this class's vtable (0x0127DC8C,
// rtti-vtables.tsv) and the animation name set through a scoped CCharString (ctor @ 0x0099EBF0, dtor @ 0x0099EAE0; the setter's manifest label is propagated, named as in family 20).
// One of 35 bodies of this shape.
// Respell (LF2_WLCTOR_1): leaf ??0CCreatureAction_BuildUpWillLightningSpell@@QAE@AAVCThingCreatureBase@@@Z, the creature by reference as
//   Ego_r.pdb 0x008F51B0 and FableWin.pdb 0x02A1EB60 both spell it (was PAV); same bytes, the reference is pushed as the pointer.
// Ported (LF2_WLCTOR_1) off its local CSoundPair / CCombatActionBase / CCreatureAction_BuildUpWillLightningSpell models onto the shared
//   headers, on the define / include set of the sibling 0x008BCBE0 (CCreatureAction_ReleaseWillLightningSpell ctor) with this class's
//   VIRTUAL_MODEL + VM_CTOR opt-ins.
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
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
#define FABLE_RETAIL_CCREATUREACTION_BUILDUPWILLLIGHTNINGSPELL_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BUILDUPWILLLIGHTNINGSPELL_VM_CTOR
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CParentDefClassBase.h"
#include "engine/CDefString.h"
#include "engine/CSpecialAbilitiesLightningSpellDef.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CCreatureAction_BuildUpWillLightningSpell.h"

CCreatureAction_BuildUpWillLightningSpell::CCreatureAction_BuildUpWillLightningSpell(CThingCreatureBase& creature)
    : CCombatActionBase(creature, 140, CSoundPair())
{
    {
        CCharString name("WILL_LOOP_LIGHTNING", -1);       // scoped named local (a bare temporary would reuse eax, GOTCHAS)
        SetCombatAnimation(name);            // 0x008574D0
    }
}
