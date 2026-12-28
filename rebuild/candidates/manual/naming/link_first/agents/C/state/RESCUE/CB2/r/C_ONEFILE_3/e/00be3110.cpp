// CEngineLandscapeMeshBuilder::BuildSharedIndexBuffers() -- for every power-of-two patch size 2..16 x 2..16 build the index list into a temporary CArray, copy it into a new 16-bit triangle-strip index buffer and keep it in SharedIndexBuffers[x][y]
// Leaf: ?BuildSharedIndexBuffers@CEngineLandscapeMeshBuilder@@AAEXXZ
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BE3110, 386 bytes, thiscall, plain `ret`; 8-aligned frame (the C2DCoordI[289] local).
// Identity: Ego_r.pdb ?BuildSharedIndexBuffers@CEngineLandscapeMeshBuilder@@AAEXXZ (private); its one callee is BuildSharedIndexBufferGenerationTables 0x00BE2CD0
//   (Ego_r ?BuildSharedIndexBufferGenerationTables@CEngineLandscapeMeshBuilder@@QAEXPAVC2DCoordI@@PAG1JJAAJ@Z).
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (STLport vector storage), BuildSharedIndexBufferGenerationTables 0x00BE2CD0
//   (same-TU stand-in body below), operator new 0x00BFEA1A, CEngineResourceManager::GetIndexBufferUsage 0x00B3B060 /
//   GetIndexBufferMemPool 0x00B3B0A0, CIndexBuffer::CIndexBuffer 0x00AC2010 / Lock 0x00AC1FB0 / Unlock 0x00AC1F00; memcpy
//   intrinsic; NEngineInternal::GPResourceManager 0x01436E98.
// Stand-in: BuildSharedIndexBufferGenerationTables is a same-TU noinline stand-in for the real retail callee (its writes through
//   the index pointer keep VC7.1 from dropping the vector's zero-fill stores); it is not part of this row.
#include "../src/compiled/00/be/CEngineLandscapeMeshBuilder_BuildSharedIndexBufferGenerationTables_00be2cd0.cpp"
