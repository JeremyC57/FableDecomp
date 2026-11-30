// std::vector<CIntelligentPointer<CParticleEmitter> >::resize(unsigned int newSize) -- one-argument resize: resize(newSize, value_type()) with an empty intelligent pointer built and destroyed in the frame
// Leaf: ?resize@?$vector@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@V?$allocator@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@@std@@@std@@QAEXI@Z
// Naming (NF540, 2026-11-30; NF536-3): Ego_r.pdb / FableWin.pdb ?resize@?$vector@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@V?$allocator@
//   V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@@std@@@std@@QAEXI@Z, the spelling the CDraw constructors 0x0064E1E4 / 0x0064E24F bind
//   on the shared STLport header (one unit with them). The row-local allocator-less std::vector model and the un-namespaced
//   CParticleEmitter move onto stlport/fable_containers.h (STLport's own `resize(n) { resize(n, _Tp()); }`, emitted by an explicit
//   instantiation of the member, as 0x00443F90) and NParticleEngine::CParticleEmitter; the two-argument resize stays declared only
//   (FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY: called out of line at 0x00656F6D, value by const reference). Was self
//   ?resize@?$vector@V?$CIntelligentPointer@VCParticleEmitter@@@@@std@@QAEXI@Z over the local three-word vector.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00657037, length 50 bytes, `leave ; ret 4`. Callers: the NPlayerGui CDraw*
// constructors (0x0064E239 in the landed CDrawHealth ctor 0x0064E1E4, which names it "vector<CIntelligentPointer
// <CParticleEmitter>>::Resize @ 0x00657037" on its Effects member; 0x0064E29A, 0x00651AF7, 0x00652F89, 0x0065428F,
// 0x00654386). The two-argument resize 0x00656F6D (manifest "CArray<pair<long,...>>::push_back", propagated) strides 8
// bytes (`sar edi,3`). The manifest label (_Dest_val<allocator<pair<CCharString,CScriptInfo>>>) is propagated and wrong.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, resize(unsigned int, const value_type&)
// @ 0x00656F6D, CBaseIntelligentPointer::~CBaseIntelligentPointer() @ 0x00A01C10; vtable 0x0125A26C = CIntelligentPointer
// (rtti-vtables.tsv).
// Opt: the CDraw region's frame-pointer size TU (GOTCHAS: `#pragma optimize("y", off)` + `("s", on)`).
// Shape: the landed resize(n) form; the temporary's inline ctor (out-of-line base ctor, own vtable store scheduled after
// the argument pushes) and its compiler-generated dtor (no vtable store, out-of-line base dtor).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "stlport/fable_containers.h"

namespace NParticleEngine { class CParticleEmitter; }
#pragma optimize("y", off)
#pragma optimize("s", on)

template void std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >::resize(size_t);
// Opt (NF540): the frame pointer is off for this resize only. The compiler-generated members this TU emits after it (the
//   temporary's vftable and ??_G?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@UAEPAXI@Z) take the pragma state at the end
//   of the TU: with "y" restored they are the size-optimised frameless copy that reads EQ at 0x006548A5 (28 bytes); left off, the
//   copy is a 31-byte frame-pointer body that reads NEQ there.
#pragma optimize("y", on)
