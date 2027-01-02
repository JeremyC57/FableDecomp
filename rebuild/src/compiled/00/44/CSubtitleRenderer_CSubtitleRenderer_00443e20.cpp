// CSubtitleRenderer::~CSubtitleRenderer() -- compiler-generated destructor: the member strings, the text-info queue and the six vectors in reverse order, then the CBaseClassNonCopyable base
// Leaf: ??1CSubtitleRenderer@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00443E20, 360 bytes, thiscall; ends `jmp ??1CBaseClassNonCopyable@@MAE@XZ` 0x0099A300.
// Identity: its callers are the slot-0 deleting destructor 0x004942A2 of vtable 0x012384BC, whose RTTI COL names
//   .?AVCSubtitleRenderer@@ (bases CBaseClassNonCopyable, CBaseClass; slot 0 is the only virtual), and ~CPlayerGui 0x0043A570, which holds
//   a CSubtitleRenderer by value at +0x18 (0x0043B032). No vtable store inside = compiler-generated.
// Callees: ~CWideString 0x0099B510, the out-of-line ~deque<CSubtitleRenderer::CSetTextInfo> 0x004427D0, free 0x00BFEA14, ~CBaseClassNonCopyable 0x0099A300.
// Option S thin row: VC7.1 writes the function in the object of ~CPlayerGui 0x0043A570, included below; no code of its own. Ego_r.pdb has it in player_gui.obj too, and in
//   Fable.exe it stands among the functions of that object, not among those of subtitle_renderer.obj (0x0048DB46..0x004942A2).
#include "../src/compiled/00/43/CPlayerGui_CPlayerGui_0043a570.cpp"
