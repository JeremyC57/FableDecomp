// CCombatAction_StabThing::CCombatAction_StabThing(CThingCreatureBase&, CThing&) -- base CCombatActionBase(owner, thing, 150, zeroed CSoundPair), then the name "STRIKE_STEALTH_STAB_BODY" through the setter @ 0x008574D0
// Leaf: ??0CCombatAction_StabThing@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0087FDF0, oracle length 95 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,8 ; mov edx,[thing] ; xor eax,eax ; push esi ; mov [esp+4],eax ; mov [esp+8],eax ; lea eax,[esp+4] ; push eax ; mov esi,ecx ; mov ecx,[owner] ; push 0x96 ; push ecx ; push edx ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase ; push -1 ; push offset lit ; lea ecx,[esp+1Ch] ; mov dword ptr [esi],offset vftable ; call CCharString::CCharString ; lea eax,[esp+14h] ; push eax ; mov ecx,esi ; call setter ; lea ecx,[esp+14h] ; call CCharString::~CCharString ; mov eax,esi ; pop esi ; add esp,8 ; ret 8
// Two-argument combat-action constructor: the base @ 0x00857F30 takes the owner, the thing,
// the action code 150 (0x96) and a two-dword sound pair built zeroed on the stack by its inline
// constructor; then this class's vtable (0x01277E84, rtti-vtables.tsv) and a scoped CCharString passed to the setter @ 0x008574D0 (its manifest label is propagated).
// One of 11 bodies of this shape.
#include "fable_string.h"

class CThingCreatureBase;
class CThing;

class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};

class CCombatActionBase { public:
    virtual void v00();
    CCombatActionBase(CThingCreatureBase* owner, CThing* thing, long actionCode, const CSoundPair& sound);   // 0x00857F30
public:
    void SetCombatAnimation(const CCharString&);   // 0x008574D0
};

class CCombatAction_StabThing : public CCombatActionBase { public:
    virtual void v00();
    CCombatAction_StabThing(CThingCreatureBase& owner, CThing& thing);   // Ego_r / FableWin signature (references; plan 3 kit S2_03)
};

CCombatAction_StabThing::CCombatAction_StabThing(CThingCreatureBase& owner, CThing& thing)
    : CCombatActionBase(&owner, &thing, 150, CSoundPair())
{
    {
        CCharString name("STRIKE_STEALTH_STAB_BODY", -1);       // scoped named local (a bare temporary would reuse eax, GOTCHAS)
        SetCombatAnimation(name);                     // 0x008574D0
    }
}