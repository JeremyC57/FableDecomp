// std::vector<CIntelligentPointer<CParticleEmitter> >::resize(unsigned int newSize) -- one-argument resize: resize(newSize, value_type()) with an empty intelligent pointer built and destroyed in the frame
// Leaf: ?resize@?$vector@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@V?$allocator@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@@std@@@std@@QAEXI@Z
// Naming (NF540 / NF541, 2026-11-30; NF536-3): Ego_r.pdb / FableWin.pdb ?resize@?$vector@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@V?$allocator@
//   V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@@std@@@std@@QAEXI@Z, the spelling the CDraw constructors 0x0064E1E4 / 0x0064E24F bind
//   on the shared STLport header (one unit with them). The row-local allocator-less std::vector model and the un-namespaced
//   CParticleEmitter move onto stlport/fable_containers.h (STLport's own `resize(n) { resize(n, _Tp()); }`, emitted by an explicit
//   instantiation of the member, as 0x00443F90) and NParticleEngine::CParticleEmitter. Was self
//   ?resize@?$vector@V?$CIntelligentPointer@VCParticleEmitter@@@@@std@@QAEXI@Z over the local three-word vector.
// Callee (NF541, NF540-2 / NF536-3): the two-argument resize is STLport's body kept out of line (FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE,
//   value by const reference), so this TU defines its pick-any COMDAT ?resize@?$vector@V?$CIntelligentPointer@VCParticleEmitter@NParticleEngine
//   @@@@V?$allocator@...@std@@@std@@QAEXIABV?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@@Z, which reads EQ (62 bytes) at 0x00656F6D.
//   Retail 0x00656F6D calls 0x00656202 (the landed vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >::erase) and 0x006568F2
//   (_M_fill_insert): it is this vector's resize, not CArray<pair<long,long> >'s (a propagated label; same 8-byte stride). erase(first,
//   last) stays declared only (FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE): the landed 0x00656202 defines it, and STLport's inline body
//   here would add NEQ __copy / erase copies.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00657037, length 50 bytes, `leave ; ret 4`. Callers: the NPlayerGui CDraw*
// constructors (0x0064E239 in the landed CDrawHealth ctor 0x0064E1E4, which names it "vector<CIntelligentPointer
// <CParticleEmitter>>::Resize @ 0x00657037" on its Effects member; 0x0064E29A, 0x00651AF7, 0x00652F89, 0x0065428F,
// 0x00654386). The two-argument resize 0x00656F6D (manifest "CArray<pair<long,...>>::push_back", propagated) strides 8
// bytes (`sar edi,3`). The manifest label (_Dest_val<allocator<pair<CCharString,CScriptInfo>>>) is propagated and wrong.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, resize(unsigned int, const value_type&)
// @ 0x00656F6D, CBaseIntelligentPointer::~CBaseIntelligentPointer() @ 0x00A01C10; vtable 0x0125A26C = CIntelligentPointer
// (rtti-vtables.tsv).
// Opt: a size TU (`#pragma optimize("s", on)`). NF541 (NF540-1): HEAD's `optimize("y", off)` is dropped (NF419 / NF534-1 form): without
//   it the leaf stays raw-equal (50 bytes) and the TU's ??_G?$CIntelligentPointer@VCParticleEmitter@NParticleEngine@@@@UAEPAXI@Z copy reads EQ
//   (28 bytes) at 0x006548A5, so no trailing restore is needed.
// Shape: the landed resize(n) form; the temporary's inline ctor (out-of-line base ctor, own vtable store scheduled after
// the argument pushes) and its compiler-generated dtor (no vtable store, out-of-line base dtor).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#include "stlport/fable_containers.h"

namespace NParticleEngine { class CParticleEmitter; }
#pragma optimize("s", on)

template void std::vector<CIntelligentPointer<NParticleEngine::CParticleEmitter> >::resize(size_t);
