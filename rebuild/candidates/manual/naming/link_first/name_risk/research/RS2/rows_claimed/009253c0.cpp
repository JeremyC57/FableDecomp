// CCreatureAction_KrakenReturnToWater::CCreatureAction_KrakenReturnToWater(CThingCreatureBase*) -- base CCombatActionBase(owner, 250, zeroed CSoundPair), then animation "RETURN_UNDERWATER"
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009253C0, oracle length 90 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,8 ; xor eax,eax ; push esi ; mov [esp+4],eax ; mov [esp+8],eax ; lea eax,[esp+4] ; push eax ; mov esi,ecx ; mov ecx,[esp+14h] ; push 0xfa ; push ecx ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase ; push -1 ; push offset lit ; lea ecx,[esp+18h] ; mov dword ptr [esi],offset vftable ; call CCharString::CCharString ; lea edx,[esp+10h] ; push edx ; mov ecx,esi ; call SetAnimationName ; lea ecx,[esp+10h] ; call CCharString::~CCharString ; mov eax,esi ; pop esi ; add esp,8 ; ret 4
// Combat-action constructor: the base @ 0x00858030 takes the owner, the action code 250 (0xfa)
// and a two-dword sound pair built zeroed on the stack by its inline constructor (register-zeroed
// stores: an embedded object's inline ctor), then this class's vtable (0x012906F4,
// rtti-vtables.tsv) and the animation name set through a scoped CCharString (ctor @ 0x0099EBF0, dtor @ 0x0099EAE0; the setter's manifest label is propagated, named as in family 20).
// One of 35 bodies of this shape.
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SETCOMBATANIMATION
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCREATUREACTIONBASE
#include "fable_string.h"
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;

class CThingCreatureBase;

class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};


namespace {
struct CCreatureAction_KrakenReturnToWater : CCombatActionBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCreatureActionBase *Clone() const;
    virtual void Initialise();
    virtual void FinishAction();
    virtual bool IsUsingAnimationMovement() const;

    CCreatureAction_KrakenReturnToWater(CThingCreatureBase* owner);
};

CCreatureAction_KrakenReturnToWater::CCreatureAction_KrakenReturnToWater(CThingCreatureBase* owner)
    : CCombatActionBase(*owner, 250, CSoundPair())
{
    {
        CCharString name("RETURN_UNDERWATER", -1);       // scoped named local (a bare temporary would reuse eax, GOTCHAS)
        SetCombatAnimation(name);            // 0x008574D0
    }
}
}
