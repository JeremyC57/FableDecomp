// CCreatureAction_TentacleStrikeOutOf::CCreatureAction_TentacleStrikeOutOf(CThingCreatureBase&) -- base CCombatActionBase(owner, 250, zeroed CSoundPair)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CFA10, oracle length 53 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,8 ; xor eax,eax ; push esi ; mov [esp+4],eax ; mov [esp+8],eax ; lea eax,[esp+4] ; push eax ; mov esi,ecx ; mov ecx,[esp+14h] ; push 0xfa ; push ecx ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase ; mov dword ptr [esi],offset vftable ; mov eax,esi ; pop esi ; add esp,8 ; ret 4
// Combat-action constructor: the base @ 0x00858030 takes the owner, the action code 250 (0xfa)
// and a two-dword sound pair built zeroed on the stack by its inline constructor (register-zeroed
// stores: an embedded object's inline ctor), then this class's vtable (0x0128503C,
// rtti-vtables.tsv).
// One of 13 bodies of this shape.
// Naming (NF459, r454b): the constructor takes `CThingCreatureBase&`, ??0CCreatureAction_TentacleStrikeOutOf@@QAE@AAVCThingCreatureBase@@@Z as FableWin.pdb (Ego_r inlines it: a best guess, BEST_GUESS.tsv) spell it (was ??0CCreatureAction_TentacleStrikeOutOf@@QAE@PAVCThingCreatureBase@@@Z); a reference passes the same pointer, so the object is unchanged.

#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
class CThingCreatureBase;

class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};


class CCreatureAction_TentacleStrikeOutOf : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual bool IsToEvadeAllHits() const;
    virtual bool IsUsingAnimationMovement() const;
    virtual bool IsMovementUsingPhysics() const;
    virtual bool IsOverrideableByActionOfSamePriority() const;
 public:
    CCreatureAction_TentacleStrikeOutOf(CThingCreatureBase& owner);
};

CCreatureAction_TentacleStrikeOutOf::CCreatureAction_TentacleStrikeOutOf(CThingCreatureBase& owner)
    : CCombatActionBase(owner, 250, CSoundPair())
{
}