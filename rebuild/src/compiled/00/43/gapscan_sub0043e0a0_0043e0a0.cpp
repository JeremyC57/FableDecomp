// CMiniMapDisplay::CMarkerInfo::~CMarkerInfo() -- the implicit destructor: the only member with a destructor is the intelligent pointer PThing at +0, reached by a tail jump
// Leaf: ??1CMarkerInfo@CMiniMapDisplay@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0043E0A0, 5 bytes: `jmp 0x00A01C10`. No call, jump or reference reaches it: a pick-any copy that the linker kept.
// Name: FableWin.pdb has this spelling (object debug/player_gui.obj, symbol 893). The two next symbols of that object are ~CEnginePrimitive2DText and
//   ~NPlayerGui::CStatBar::CChangeText; the two next functions here are 0x0043E0B0 (`add ecx,24h ; jmp ~CWideString`) and 0x0043E0C0 (`add ecx,10h ; jmp ~CWideString`),
//   and Ego_r.pdb gives CMarkerInfo PThing +0 and CEnginePrimitive2DText Text +0x24. The deleting destructors of the three classes stand in the same order at
//   0x0043F700, 0x0043F720, 0x0043F750. It is not ~CIntelligentPointer<CThing>: that one belongs to global_console.obj (FableWin symbols 84 and 85), which is linked before
//   player_gui.obj and has the pair of 5-byte jumps 0x00437180 / 0x00437190. The closest rival is ~CIntelligentPointer<const CThing>, the type of PThing: the same 5-byte jump, symbol 889 of
//   player_gui.obj. Symbols 890 to 892 behind it are destructors of list nodes (value at +8, so the strings would be at +2Ch and +18h); the +24h and +10h of 0x0043E0B0 and 0x0043E0C0
//   fit only symbols 894 and 895, so the function before them is symbol 893.
// Callees: ??1CBaseIntelligentPointer@@UAE@XZ 0x00A01C10.
// Was the generated stand-in _ForwardCall_0043e0a0.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object by name, so that VC7.1 emits the implicit destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMINIMAPDISPLAY
#include "engine/CMiniMapDisplay.h"

namespace {
void EmitCMarkerInfoDestructor(CMiniMapDisplay::CMarkerInfo* p)
{
    p->CMiniMapDisplay::CMarkerInfo::~CMarkerInfo();
}
}
