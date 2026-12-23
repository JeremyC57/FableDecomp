// CEngineInternalPrimitiveText::~CEngineInternalPrimitiveText() -- compiler-made: destroys the CWideString Text (+0x60), then the root base stores its vftable
// Leaf: ??1CEngineInternalPrimitiveText@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BC7A00, 19 bytes, thiscall, plain `ret`.
// Identity: its only caller is the deleting destructor of CEngineInternalPrimitive2DText (0x00BC7AE0, slot 0 of the vftable 0x012A67E4). 2DText adds one plain
//   member to CEngineInternalPrimitiveText, so its own destructor is empty and VC7.1 calls the base's from ??_G; no ~CEngineInternalPrimitive2DText is
//   emitted. The base's own ??_G (0x00BC7AB0, vftable 0x012A676C) has the same body expanded. The spelling is in the PDB name sets.
// Compiler-generated destructor (EXTRA_RULES 2026-12-19), four conditions: (1) Ego_r.pdb and FableWin.pdb both flag ~CEngineInternalPrimitiveText and ~CEngineInternalPrimitive2DText compgen=1; (2) the
//   body stores only 0x012354D0, the root base's table; (3) the class declares no destructor and the compiler's own equals retail; (4) the PDB spelling, expanded in
//   slot 0 of 0x012A676C (0x00BC7AB0) and called by slot 0 of 0x012A67E4 (0x00BC7AE0) as the base's destructor.
// Option S thin row: the landed unit 0x00BC68B0 constructs both classes and emits this destructor as a pick-any COMDAT with retail's
//   bytes; it is included below with no code of its own.
// Naming: was ??1CEngineInternalPrimitive2DText@@UAE@XZ, concluded from the caller alone; the string is a member of CEngineInternalPrimitiveText.
#include "../src/compiled/00/bc/CEnginePrimitiveManagerText_CreateInternalPrimitive_00bc68b0.cpp"
