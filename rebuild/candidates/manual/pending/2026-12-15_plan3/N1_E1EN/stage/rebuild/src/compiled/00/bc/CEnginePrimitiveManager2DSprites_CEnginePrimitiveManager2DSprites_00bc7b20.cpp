// CEnginePrimitiveManagerText::~CEnginePrimitiveManagerText() -- the implicit destructor: the four shader members in reverse order (PShaderMask +0x24,
//   PShader +0x1C, VShaderMask +0x14, VShader +0x0C; each the inline CPixelShader / CVertexShader / CShaderBase destructor), then the base chain
//   (implicit ~CEnginePrimitiveManager, ~CEnginePrimitiveRenderUtil) down to CBaseClassNonCopyable::~CBaseClassNonCopyable 0x0099A300 as a tail jump.
// Leaf: ??1CEnginePrimitiveManagerText@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BC7B20, 130 bytes; its only caller is the deleting destructor 0x00BC7B00 (slot 0 of the vftable 0x012A68B0).
// Identity: FableWin.pdb Debug Engine_Primitive_Manager_Text.obj proc 5 ??1CEnginePrimitiveManagerText@@UAE@XZ; Ego_r.pdb Release
//   Engine_Primitive_Manager_Text.obj proc 12 CEnginePrimitiveManagerText::~CEnginePrimitiveManagerText (its public is folded onto the byte-identical
//   ??1CEnginePrimitiveManager2DSprites@@UAE@XZ). Both type records mark ~CEnginePrimitiveManagerText `public virtual compiler-generated`.
//   Retail keeps two bodies: 0x00BB1900 (after 2DSprites' ??_G 0x00BB18E0) is ~CEnginePrimitiveManager2DSprites, this one (after Text's ??_G 0x00BC7B00)
//   is ~CEnginePrimitiveManagerText. The classes are siblings over CEnginePrimitiveManager with their shader members at the same offsets.
// Option S thin row: the destructor is compiler-generated, so VC7.1 emits it as a pick-any COMDAT in the unit that stores the vftable, the
//   constructor 0x00BC6B50, byte- and relocation-equal to retail here; that unit is included below with no code of its own.
// Naming kit N1_E1EN: was ??1CEnginePrimitiveManager2DSprites@@UAE@XZ (0x00BB1900's name; one name, two addresses) with a row-local model.
#include "../src/compiled/00/bc/CEnginePrimitiveManagerText_CEnginePrimitiveManagerText_00bc6b50.cpp"
