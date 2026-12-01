// CCreatureAction_DiagonalStrafeBL::CCreatureAction_DiagonalStrafeBL(CThingCreatureBase&, CThingCreatureBase&) -- base CCombatActionBase(owner, target, 50, zeroed CSoundPair)
// Leaf: ??0CCreatureAction_DiagonalStrafeBL@@QAE@AAVCThingCreatureBase@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BFC40, oracle length 55 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,8 ; mov edx,[thing] ; xor eax,eax ; push esi ; mov [esp+4],eax ; mov [esp+8],eax ; lea eax,[esp+4] ; push eax ; mov esi,ecx ; mov ecx,[owner] ; push 0x32 ; push ecx ; push edx ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase ; mov dword ptr [esi],offset CCreatureAction_DiagonalStrafeBL::`vftable' ; mov eax,esi ; pop esi ; add esp,8 ; ret 8
// Two-argument combat-action constructor: the base @ 0x00857F30 takes the owner, the thing,
// the action code 50 (0x32) and a two-dword sound pair built zeroed on the stack by its inline
// constructor; then this class's vtable (0x0127F9F4, rtti-vtables.tsv).
// One of 13 bodies of this shape.
// HP36 (RHP34-3 unit 00905fd0, the ctor spellings): self respelled to the FableWin.pdb + Ego_r.pdb spelling
//   ??0CCreatureAction_DiagonalStrafeBL@@QAE@AAVCThingCreatureBase@@0@Z (owner and target both CThingCreatureBase&); was the stand-in (CThingCreatureBase*, CThing*).
//   The row-local base declaration is unchanged; the target reaches it as the same pointer.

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
};

class CCreatureAction_DiagonalStrafeBL : public CCombatActionBase { public:
    virtual void v00();
    CCreatureAction_DiagonalStrafeBL(CThingCreatureBase& owner, CThingCreatureBase& target);
};

CCreatureAction_DiagonalStrafeBL::CCreatureAction_DiagonalStrafeBL(CThingCreatureBase& owner, CThingCreatureBase& target)
    : CCombatActionBase(&owner, (CThing*)&target, 50, CSoundPair())
{
}