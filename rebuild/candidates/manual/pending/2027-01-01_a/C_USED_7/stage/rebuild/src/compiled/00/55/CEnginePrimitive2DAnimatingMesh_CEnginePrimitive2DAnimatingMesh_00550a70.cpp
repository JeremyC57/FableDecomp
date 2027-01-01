// CEnginePrimitive2DAnimatingMesh::CEnginePrimitive2DAnimatingMesh(unsigned __int64, unsigned long, const C3DAnimationBlendState&, const C2DBoxF&, const C3DBoundingSphere&, const C3DOrientationInterpolator&, EEngineInterpolationSet, unsigned char, CRGBColour) -- construct a 2D animating-mesh descriptor: primitive type 0x25, mesh index, clip box, alpha, orientation, an animation interpolator holding the given blend state at both ends, bounding sphere and tint
// Leaf: ??0CEnginePrimitive2DAnimatingMesh@@QAE@_KKABVC3DAnimationBlendState@@ABVC2DBoxF@@ABVC3DBoundingSphere@@ABVC3DOrientationInterpolator@@W4EEngineInterpolationSet@@EVCRGBColour@@@Z
// Flags: /O2 /Oy /W3 /Os
// Naming (NF538, 2026-11-30; NF533-1): Ego_r.pdb / FableWin.pdb ??0CEnginePrimitive2DAnimatingMesh@@QAE@_KKABVC3DAnimationBlendState@@ABVC2DBoxF@@ABVC3DBoundingSphere@@
//   ABVC3DOrientationInterpolator@@W4EEngineInterpolationSet@@EVCRGBColour@@@Z (the interpolation set is the EEngineInterpolationSet enum, from
//   engine/EEngineInterpolationSet.h), the spelling the landed 0x005BC1B0 binds here; engine/CEnginePrimitive2DAnimatingMesh.h declares
//   the constructor with EEngineInterpolationSet (mangles to the new self; NF533-1). Was ...ABVC3DOrientationInterpolator@@JEVCRGBColour@@@Z.
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00550A70, length 272 bytes (`ret 28h`: the unused 64-bit id + 8 arguments).
// Label correction: the manifest calls this "CEnginePrimitiveAnimation::CEnginePrimitiveAnimation" (4 parameters); the stores
// match the PDB CEnginePrimitive2DAnimatingMesh (0x80 bytes) exactly: ClipBox +0x0c, MeshIndex +0x1c, Alpha +0x20,
// Orientation +0x24, Anim +0x58, BoundingSphere +0x6c, TintColour +0x7c; type 0x25 (the 2D static mesh is 0x24).
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0 (the animation interpolator's base). Vtables: 0x01239824 C3DOrientationInterpolator,
// 0x01239840 C3DAnimationInterpolator, 0x01239838 C3DAnimationBlendState.
// Model: the landed sibling CEnginePrimitive2DStaticMesh::CEnginePrimitive2DStaticMesh 0x00550940 (CEnginePrimitive base with the
// zeroing theme-channel ctor, member-wise copy ctors, CMeshTint::Set(r, g, b, a)). The animation interpolator is built from
// one blend state (`StartState(s), EndState(s)`, each an add-ref'ing copy of the counted animation pointer) after its
// out-of-line CBaseClass constructor; the orientation copy needs no base call (the base copy is implicit).
// Option S thin row (owner ruling 2026-11-24): the constructor is defined in the class (engine_primitive.hpp 1283 in FableWin.pdb). The landed unit 0x005502E0
//   before it in retail (NUISystem::CMesh::Draw) makes this primitive and emits the constructor and the animation destructors 0x004C2DF0 and 0x004C3CD0 as
//   pick-any COMDATs whose bytes and relocations equal retail's (the place by address order, no PDB names the file); it is included below with no code of its
//   own, and compiled with that unit's catalog flags. The row's own class model, which left the destructor out, is gone with it.
#include "../src/compiled/00/55/NUISystemCMesh_Draw_005502e0.cpp"
