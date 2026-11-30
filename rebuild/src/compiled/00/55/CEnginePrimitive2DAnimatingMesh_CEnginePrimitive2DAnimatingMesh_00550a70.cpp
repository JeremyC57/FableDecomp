// CEnginePrimitive2DAnimatingMesh::CEnginePrimitive2DAnimatingMesh(unsigned __int64, unsigned long, const C3DAnimationBlendState&, const C2DBoxF&, const C3DBoundingSphere&, const C3DOrientationInterpolator&, EEngineInterpolationSet, unsigned char, CRGBColour) -- construct a 2D animating-mesh descriptor: primitive type 0x25, mesh index, clip box, alpha, orientation, an animation interpolator holding the given blend state at both ends, bounding sphere and tint
// Leaf: ??0CEnginePrimitive2DAnimatingMesh@@QAE@_KKABVC3DAnimationBlendState@@ABVC2DBoxF@@ABVC3DBoundingSphere@@ABVC3DOrientationInterpolator@@W4EEngineInterpolationSet@@EVCRGBColour@@@Z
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
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/C3DVector.h"
#include "engine/EEngineInterpolationSet.h"
#include <new>                                         // placement new (the scaffolding use below)
class CRightHandedSet { public: C3DVector Up,Forward; CRightHandedSet(const CRightHandedSet& o):Up(o.Up),Forward(o.Forward){} };
class C3DOrientationInterpolator : public CBaseClass { public:   // vtable 0x01239824
    CRightHandedSet StartOrientation,EndOrientation;
    C3DOrientationInterpolator(const C3DOrientationInterpolator& o):CBaseClass(o),StartOrientation(o.StartOrientation),EndOrientation(o.EndOrientation){}
};
struct CAnimationResource { void* vtable; long RefCount; };
class C3DAnimationBlendState : public CBaseClass { public:       // vtable 0x01239838
    CAnimationResource* Animation;
    C3DAnimationBlendState(const C3DAnimationBlendState& o):CBaseClass(o),Animation(o.Animation){ if (Animation) ++Animation->RefCount; }
};
class C3DAnimationInterpolator : public CBaseClass { public:     // vtable 0x01239840
    C3DAnimationBlendState StartState,EndState;
    C3DAnimationInterpolator(const C3DAnimationBlendState& state):StartState(state),EndState(state){}
};
class C2DBoxF { public: float TLX,TLY,BRX,BRY; C2DBoxF(const C2DBoxF& o):TLX(o.TLX),TLY(o.TLY),BRX(o.BRX),BRY(o.BRY){} };
class CRGBColour { public: unsigned char B,G,R,A; };
struct CMeshTint { unsigned char B,G,R,A; CMeshTint(const CRGBColour& o) { Set(o.R,o.G,o.B,o.A); } void Set(unsigned char r,unsigned char g,unsigned char b,unsigned char a) { R=r; G=g; B=b; A=a; } };
class CEnginePrimitiveThemeChannelDesc { public: unsigned char ChannelIndex0,ChannelIndex1,ChannelBlendFactor,Pad; CEnginePrimitiveThemeChannelDesc():ChannelIndex0(0),ChannelIndex1(0),ChannelBlendFactor(0){} };
class CEnginePrimitive { public: long Type,InterpolationSet; CEnginePrimitiveThemeChannelDesc ThemeChannelDesc; CEnginePrimitive(long type,long interpolation):Type(type),InterpolationSet(interpolation){} };
class C3DBoundingSphere { public: float X,Y,Z,Radius; C3DBoundingSphere(const C3DBoundingSphere& o):X(o.X),Y(o.Y),Z(o.Z),Radius(o.Radius){} };
struct CEnginePrimitive2DAnimatingMesh : CEnginePrimitive {   // PDB 0x80 bytes
    C2DBoxF ClipBox;                               // +0x0c
    unsigned long MeshIndex;                       // +0x1c
    unsigned char Alpha;                           // +0x20
    C3DOrientationInterpolator Orientation;        // +0x24
    C3DAnimationInterpolator Anim;                 // +0x58
    C3DBoundingSphere BoundingSphere;              // +0x6c
    CMeshTint TintColour;                          // +0x7c
    CEnginePrimitive2DAnimatingMesh(unsigned __int64 unused,unsigned long mesh,const C3DAnimationBlendState& anim,const C2DBoxF& box,
                                    const C3DBoundingSphere& sphere,const C3DOrientationInterpolator& orientation,EEngineInterpolationSet interpolation,
                                    unsigned char alpha,CRGBColour tint);
};
inline CEnginePrimitive2DAnimatingMesh::CEnginePrimitive2DAnimatingMesh(unsigned __int64 unused,unsigned long mesh,const C3DAnimationBlendState& anim,
    const C2DBoxF& box,const C3DBoundingSphere& sphere,const C3DOrientationInterpolator& orientation,EEngineInterpolationSet interpolation,
    unsigned char alpha,CRGBColour tint)
 : CEnginePrimitive(0x25,interpolation),ClipBox(box),MeshIndex(mesh),Alpha(alpha),Orientation(orientation),Anim(anim),
   BoundingSphere(sphere),TintColour(tint)
{ (void)unused; }

namespace {
// Fidelity: scaffolding, not retail (NF540; the NF535-1 / NF537-3 form): 0x005502E0 and 0x0064E978 emit pick-any copies of this
//   constructor (EQ at 0x00550A70), so the row defines it `inline` too and this internal, never-called use makes VC7.1 emit the leaf
//   as a pick-any COMDAT: the copies are one symbol at link. That retail compiled it as an inline member is not proven (DEBT).
#pragma inline_depth(0)
void EmitAnimatingMeshConstructor(void* where, const C3DAnimationBlendState& anim, const C2DBoxF& box, const C3DBoundingSphere& sphere,
                                  const C3DOrientationInterpolator& orientation, CRGBColour tint)
{
    new (where) CEnginePrimitive2DAnimatingMesh(0, 0, anim, box, sphere, orientation, (EEngineInterpolationSet)0, 0, tint);
}
#pragma inline_depth()
}
