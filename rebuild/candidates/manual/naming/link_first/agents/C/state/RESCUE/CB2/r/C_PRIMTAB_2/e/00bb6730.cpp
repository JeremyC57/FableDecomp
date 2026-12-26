// CEngineClothRenderer::~CEngineClothRenderer() -- compiler-generated destructor: memory pools, index buffer, six vertex shaders and six CArray<CVertexShader> members torn down, then ~CBaseClassNonCopyable
// Leaf: ??1CEngineClothRenderer@@UAE@XZ
// Retail 0x00BB6730, 537 bytes, compiler-generated in both PDBs (compgen=1); it stores no vtable of its own.
//   Members in reverse: two CSimpleMemoryPool (~ { ClearMemoryBlocks(); } 0x00A5C600), CIndexBuffer (Uninitialise 0x00AC1EE0),
//   six CVertexShader (shared-data release), six CArray<CVertexShader> (STLport-style storage, free 0x00BFEA14), then
//   ~CBaseClassNonCopyable 0x0099A300. Ego_r CArray is 16 bytes; retail's is 12 (offsets checked against the bytes).
// Option S thin row: the unit is the row of the constructor, 0x00BB5040. Both PDBs have the two functions in one object. The class declares no destructor
//   there (FABLE_RETAIL_CENGINECLOTHRENDERER_IMPLICIT_DTOR), so the compiler writes this one. The unit is included below.
#include "../src/compiled/00/bb/CEngineClothRenderer_CEngineClothRenderer_00bb5040.cpp"
