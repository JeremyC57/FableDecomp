// CCreatureAction_JackShotNear::CCreatureAction_JackShotNear(CThingCreatureBase*, CThing*) -- base CCombatActionBase(owner, thing, 250, GetSoundPair(owner, SWORD_SWING)), then the name STRIKE_SHOT_NEAR through the setter @ 0x008574D0
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00976FC0, oracle length 124 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,0Ch ; push esi ; push edi ; push -1 ; mov esi,ecx ; push offset "SWORD_SWING" ; lea ecx,[esp+10h] ; call CCharString::CCharString ; mov edi,[owner] ; lea eax,[esp+8] ; push eax ; mov edx,edi ; lea ecx,[esp+10h] ; call GetSoundPair ; mov ecx,[thing] ; push eax ; push 0xfa ; push ecx ; push edi ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase ; lea ecx,[esp+8] ; call CCharString::~CCharString ; push -1 ; push offset lit2 ; lea ecx,[esp+20h] ; mov dword ptr [esi],offset vftable ; call CCharString::CCharString ; lea edx,[esp+18h] ; push edx ; mov ecx,esi ; call setter ; lea ecx,[esp+18h] ; call CCharString::~CCharString ; pop edi ; mov eax,esi ; pop esi ; add esp,0Ch ; ret 8
// Two-argument combat-action constructor whose sound pair comes from the __fastcall
// GetSoundPair @ 0x008561A0: the name literal converts implicitly to a CCharString temporary
// (re-addressed with `lea`, GOTCHAS), the 8-byte CSoundPair result lands in a frame temporary
// through the hidden pointer in ecx and is handed by reference to the base constructor
// @ 0x00857F30 with the action code 250 (0xfa); the string temporary dies after the base
// constructor, then this class's vtable (0x012979EC, rtti-vtables.tsv) is stored and a scoped CCharString passed to the setter @ 0x008574D0 (its manifest label is propagated).
// One of 10 bodies of this shape.
// Leaf: ??0CCreatureAction_JackShotNear@@QAE@AAVCThingCreatureBase@@0@Z
// Name (NF532, 2026-11-30, PLAN2 P6 E1): Ego_r.pdb ??0CCreatureAction_JackShotNear@@QAE@AAVCThingCreatureBase@@0@Z (the PDB parameter list: CThingCreatureBase&, CThingCreatureBase&). Was ??0CCreatureAction_JackShotNear@@QAE@PAVCThingCreatureBase@@PAVCThing@@@Z on a
//   row-local model; the constructor now defines the shared engine/CCreatureAction_JackShotNear.h class (which declares it); initialiser and body unchanged
//   apart from the reference parameters (`*p` -> `p`).
#define FABLE_RETAIL_JACK_STAGE1_UPDATE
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
#include "engine/CCreatureAction_JackShotNear.h"

CCreatureAction_JackShotNear::CCreatureAction_JackShotNear(CThingCreatureBase& owner, CThingCreatureBase& thing)
    : CCombatActionBase(owner, thing, 250, GetSoundPair(owner, "SWORD_SWING"))
{
    {
        CCharString name("STRIKE_SHOT_NEAR", -1);      // scoped named local (a bare temporary would reuse eax, GOTCHAS)
        SetCombatAnimation(name);                     // 0x008574D0
    }
}