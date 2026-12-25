// Leaf: ??0CCreatureAction_NymphTeleportLimboBase@@QAE@AAVCThingCreatureBase@@@Z
// CCreatureAction_NymphTeleportLimboBase::CCreatureAction_NymphTeleportLimboBase(CThingCreatureBase&) -- base CCombatActionBase(owner, 150, zeroed CSoundPair)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CA780, oracle length 53 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,8 ; xor eax,eax ; push esi ; mov [esp+4],eax ; mov [esp+8],eax ; lea eax,[esp+4] ; push eax ; mov esi,ecx ; mov ecx,[esp+14h] ; push 0x96 ; push ecx ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase ; mov dword ptr [esi],offset vftable ; mov eax,esi ; pop esi ; add esp,8 ; ret 4
// Combat-action constructor: the base @ 0x00858030 takes the owner, the action code 150 (0x96)
// and a two-dword sound pair built zeroed on the stack by its inline constructor (register-zeroed
// stores: an embedded object's inline ctor), then this class's vtable (0x01282754,
// rtti-vtables.tsv).
// One of 13 bodies of this shape.
// Naming (NF457, r454b): the constructor takes `CThingCreatureBase&`, ??0CCreatureAction_NymphTeleportLimboBase@@QAE@AAVCThingCreatureBase@@@Z as both PDB name sets (Ego_r + FableWin) spell it (was ??0CCreatureAction_NymphTeleportLimboBase@@QAE@PAVCThingCreatureBase@@@Z); a reference passes the same pointer, so the object is unchanged.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
// File: the constructors of the three classes stand in one source file (combat_action_nymph.obj in Ego_r.pdb and FableWin.pdb), written out of line in this
//   order; the compiler expands the first one in the two derived constructors. The rows 0x008CA7C0, 0x008CA800 and 0x008CA860 include this file.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_NYMPHTELEPORTLIMBOBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_NYMPHTELEPORTLIMBOBASE_CONSTRUCTORS
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_NymphTeleportIntoLimbo.h"
#include "engine/CCreatureAction_NymphTeleportOutOfLimbo.h"
CCreatureAction_NymphTeleportLimboBase::CCreatureAction_NymphTeleportLimboBase(CThingCreatureBase& owner)
    : CCombatActionBase(owner, 150, CSoundPair())
{
}
CCreatureAction_NymphTeleportLimboBase::CCreatureAction_NymphTeleportLimboBase(CThingCreatureBase& owner, CThingCreatureBase& target)
    : CCombatActionBase(owner, target, 150, CSoundPair())
{
}
CCreatureAction_NymphTeleportIntoLimbo::CCreatureAction_NymphTeleportIntoLimbo(CThingCreatureBase& owner)
    : CCreatureAction_NymphTeleportLimboBase(owner)
{
    {
        CCharString name("TELEPORT_INTO_LIMBO", -1);
        SetCombatAnimation(name);
    }
}
CCreatureAction_NymphTeleportOutOfLimbo::CCreatureAction_NymphTeleportOutOfLimbo(CThingCreatureBase& owner, const C3DVector* newPos)
    : CCreatureAction_NymphTeleportLimboBase(owner)
    , NewPos(newPos ? *newPos : owner.GetPos())
{
}
