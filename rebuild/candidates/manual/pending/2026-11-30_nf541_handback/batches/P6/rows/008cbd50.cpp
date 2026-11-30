// CCreatureAction_SummonerSummonOutOf::CCreatureAction_SummonerSummonOutOf(CThingCreatureBase&) -- base CCombatActionBase(owner, 50, zeroed CSoundPair)
// Leaf: ??0CCreatureAction_SummonerSummonOutOf@@QAE@AAVCThingCreatureBase@@@Z
// Naming (NF541, 2026-11-30): Ego_r.pdb / FableWin.pdb; the owner is a reference (was a pointer, only dereferenced; R489-3). No engine
//   header declares this constructor (NF533-1). Was ??0CCreatureAction_SummonerSummonOutOf@@QAE@PAVCThingCreatureBase@@@Z.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CBD50, oracle length 50 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  sub esp,8 ; xor eax,eax ; push esi ; mov [esp+4],eax ; mov [esp+8],eax ; lea eax,[esp+4] ; push eax ; mov esi,ecx ; mov ecx,[esp+14h] ; push 0x32 ; push ecx ; mov ecx,esi ; call CCombatActionBase::CCombatActionBase ; mov dword ptr [esi],offset vftable ; mov eax,esi ; pop esi ; add esp,8 ; ret 4
// Combat-action constructor: the base @ 0x00858030 takes the owner, the action code 50 (0x32)
// and a two-dword sound pair built zeroed on the stack by its inline constructor (register-zeroed
// stores: an embedded object's inline ctor), then this class's vtable (0x01282F8C,
// rtti-vtables.tsv).
// One of 6 bodies of this shape.

class CThingCreatureBase;

class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};

class CCombatActionBase { public:
    virtual void v00();
    // NF123 (2026-11-20, q6404): creature by reference, Ego_r.pdb ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z (0x00858030; was PAV).
    CCombatActionBase(CThingCreatureBase& owner, long actionCode, const CSoundPair& sound);   // 0x00858030
};

class CCreatureAction_SummonerSummonOutOf : public CCombatActionBase { public:
    virtual void v00();
    CCreatureAction_SummonerSummonOutOf(CThingCreatureBase& owner);
};

CCreatureAction_SummonerSummonOutOf::CCreatureAction_SummonerSummonOutOf(CThingCreatureBase& owner)
    : CCombatActionBase(owner, 50, CSoundPair())
{
}