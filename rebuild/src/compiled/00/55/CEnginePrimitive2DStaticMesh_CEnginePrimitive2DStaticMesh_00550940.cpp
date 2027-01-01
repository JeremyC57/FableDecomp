// CEnginePrimitive2DStaticMesh::CEnginePrimitive2DStaticMesh -- constructs mesh index, clip box, alpha, orientation, invalid bounding sphere and tint; retail00550940 192bytes. PDB wrapper layout0x6c confirmed at offsets0xc/0x10/0x20/0x24/0x58/0x68; no matching wrapper or composite headers exist. Orientation copy installs class vtable01239824; other members copied fieldwise.
// Leaf: ??0CEnginePrimitive2DStaticMesh@@QAE@_KKABVC2DBoxF@@ABVC3DOrientationInterpolator@@W4EEngineInterpolationSet@@EVCRGBColour@@@Z
// Flags: /O2 /Oy /W3 /Os
// Option S thin row (owner ruling 2026-11-24): the constructor is defined in the class (engine_primitive.hpp 1256 in FableWin.pdb), and Ego_r.pdb has it in ui_mesh.obj beside
//   NUISystem::CMesh::Draw. The landed unit 0x005502E0 (Draw) makes this primitive and emits the constructor as a pick-any COMDAT whose bytes and relocations equal retail's;
//   it is included below with no code of its own, and compiled with that unit's catalog flags.
#include "../src/compiled/00/55/NUISystemCMesh_Draw_005502e0.cpp"
