// 00b98a50 CEngineSubPrimitiveBase::CEngineSubPrimitiveBase
// Leaf: ??0CEngineSubPrimitiveBase@@QAE@PAVCEngineInternalPrimitiveBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B98A50; Ego_r.pdb / FableWin.pdb ??0CEngineSubPrimitiveBase@@QAE@PAVCEngineInternalPrimitiveBase@@@Z.
// Callee: CBaseClassNonCopyable::CBaseClassNonCopyable 0x0099A2F0; vtable 0x012A3E7C. Parent (+0x0C) = parent, NextSubPrimitive (+0x10) = 0
// (engine/CEngineSubPrimitiveBase.h, the header's inline constructor). The particle-group rows that construct sub-primitives in place emit
// the same inline as pick-any copies; this row emits retail's out-of-line copy through the scaffolding below (rule-3 home change form (b):
// a constructor has no address, so the helper constructs in place with inline expansion off).
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS   // the implicit destructor, as row 0x00B9C110 (its ??_G, which this TU also emits)
#include <new>
#include "fable_compiler.h"
#include "engine/CEngineSubPrimitiveBase.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline constructor as this row's COMDAT)
#pragma inline_depth(0)
template<int N> struct CEmitSubPrimitiveBaseCtor {
    static void Construct(void* p, CEngineInternalPrimitiveBase* parent) { ::new(p) CEngineSubPrimitiveBase(parent); }
};
template struct CEmitSubPrimitiveBaseCtor<0>;
#pragma inline_depth()
}
