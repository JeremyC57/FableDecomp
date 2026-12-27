// CGameScriptThing::CGameScriptThing(CWorld&, const CThing&) (private) -- the script thing for an existing thing: base members as the empty constructor, then InitFromThing(thing)
// Leaf: ??0CGameScriptThing@@AAE@AAVCWorld@@ABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D0250, length 107 bytes (padded to 112).
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10,
//          CCharString::CCharString @ 0x0099E4B0 (x2), CGameScriptThing::InitFromThing @ 0x008CFFE0.
// Vtables: CGameScriptThing 0x012852CC, CIntelligentPointer<CThing> 0x01238C6C.
// Shape: as 0x008CFF60 but the intelligent pointer is default-constructed (no SetPItem call) and the body is a
// single InitFromThing(thing) (which fills the name and the UID itself).
// Naming: Ego_r.pdb 0x009072A0 / FableWin.pdb 0x02AFE630; the callee 0x008CFFE0 is ?InitFromThing@CGameScriptThing@@AAEXABVCThing@@@Z (Ego_r.pdb 0x00907010 / FableWin.pdb 0x02AFE9F0).
// Unit (account C, 2026-12-26): the file of the constructor 0x008CFF60 holds both constructors and emits this function (no code of its own here).
#include "../src/compiled/00/8c/CGameScriptThing_CGameScriptThing_008cff60.cpp"
