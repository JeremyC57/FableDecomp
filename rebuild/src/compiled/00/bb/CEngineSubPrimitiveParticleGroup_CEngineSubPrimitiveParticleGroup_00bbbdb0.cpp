// CEngineSubPrimitiveParticleGroup::CEngineSubPrimitiveParticleGroup(CEngineInternalPrimitiveBase* parent) -- the sub-primitive base (parent kept, no next sub-primitive) and this class's vtable
// Leaf: ??0CEngineSubPrimitiveParticleGroup@@QAE@PAVCEngineInternalPrimitiveBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00bbbdb0, 34 bytes, thiscall, `ret 4`, returns this.
// Identity (proven): it stores vtable 0x012A5BB0 (RTTI .?AVCEngineSubPrimitiveParticleGroup@@, bound ??_7CEngineSubPrimitiveParticleGroup@@6B@); Ego_r.pdb ??0CEngineSubPrimitiveParticleGroup@@QAE@PAVCEngineInternalPrimitiveBase@@@Z (reloc_bindings spells the parameter as a reference, AAV); callers CEnginePrimitiveManagerParticleGroup::RenderPrimitive 0x00BBBF70 and CEnginePrimitiveManager2DParticleGroup::Render2DPrimitive 0x00BE0CD0 (landed).
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0.
// Shape (family L116 = landed family K056, 0x00BB1780): CEngineSubPrimitiveBase's inline constructor (Ego_r.pdb Parent +0x0C,
//   NextSubPrimitive +0x10 cleared); the base's own vptr store is dead and dropped, leaving only 0x012A5BB0.
// The base class comes from the shared header, with its generated destructor: retail's slot 0 of the class table 0x012A5BB0, 0x00BBD480, calls ~CBaseClassNonCopyable 0x0099A300
// itself and frees through CEngineSubPrimitiveBase::operator delete 0x00BEB550.
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#include "engine/CEngineSubPrimitiveBase.h"
// Inline, as in retail: 0x00BBBF70 and 0x00BE0CD0 have this constructor expanded at their first `new` and call it at their second.
class CEngineSubPrimitiveParticleGroup : public CEngineSubPrimitiveBase {
public:
    CEngineSubPrimitiveParticleGroup(CEngineInternalPrimitiveBase* parent) : CEngineSubPrimitiveBase(parent) { }
};

// Fidelity: scaffolding, not retail. The call in it may not be expanded, so this unit emits the constructor. Never called.
namespace {
#pragma inline_depth(0)
CEngineSubPrimitiveParticleGroup* MakeParticleGroup(CEngineInternalPrimitiveBase* parent)
{
    return new CEngineSubPrimitiveParticleGroup(parent);
}
#pragma inline_depth()
}
