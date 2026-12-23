// CCreatureActionHeroJump::CCreatureActionHeroJump(CThingCreatureBase&) -- base CCombatActionBase(owner, 2, zeroed CSoundPair)
// Leaf: ??0CCreatureActionHeroJump@@QAE@AAVCThingCreatureBase@@@Z
// Naming (NF541, 2026-11-30): Ego_r.pdb / FableWin.pdb; the owner is a reference (was a pointer, only dereferenced; R489-3). No engine
//   header declares this constructor (NF533-1). Was ??0CCreatureActionHeroJump@@QAE@PAVCThingCreatureBase@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0085BB60, oracle length 50 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,8 ; xor eax,eax ; push esi ; mov [esp+4],eax ; mov [esp+8],eax ; lea eax,[esp+4] ; push eax ; mov esi,ecx ; mov ecx,[esp+14h] ; push 0x2 ; push ecx ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase ; mov dword ptr [esi],offset vftable ; mov eax,esi ; pop esi ; add esp,8 ; ret 4
// Combat-action constructor: the base @ 0x00858030 takes the owner, the action code 2 (0x2)
// and a two-dword sound pair built zeroed on the stack by its inline constructor (register-zeroed
// stores: an embedded object's inline ctor), then this class's vtable (0x012766A4,
// rtti-vtables.tsv).
// One of 6 bodies of this shape.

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


class CCreatureActionHeroJump : public CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual bool IsClearingMovementVector() const;
    virtual bool IsPreventingNormalMovement() const;
    virtual void Initialise();
    virtual void FinishAction();
    virtual void FrameUpdate();
 public:
    CCreatureActionHeroJump(CThingCreatureBase& owner);
};

CCreatureActionHeroJump::CCreatureActionHeroJump(CThingCreatureBase& owner)
    : CCombatActionBase(owner, 2, CSoundPair())
{
}