// std::__uninitialized_copy for CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph> -- STLport 4.6: copy-construct [first, last) into raw storage at result and return the end
// Leaf: ??$__uninitialized_copy@PAV?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@PAV1@@std@@YIPAV?$CVectorMap@KVCTextureMorph@CRandomAppearanceMorph@@V?$CKeyPairCompareLess@KVCTextureMorph@CRandomAppearanceMorph@@@@@@PAV1@00ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0086D530, 52 bytes, __fastcall (first ecx, last edx; result and the tag reference on the
//   stack, `ret 8`); CTextureMorphMap = CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph,
//   CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTextureMorph> > (16 bytes).
// Identity: the callers are the landed vector<CTextureMorphMap>::_M_insert_overflow 0x0086E1C0 (head and tail copies,
//   `__uninitialized_copy(this->_M_start, __position, ...)` -- non-const pointers) and the landed _M_fill_insert 0x0086E4B0
//   (the `__old_finish - __n` tail move); both are instantiated over the per-body-part texture-morph maps (Ego_r.pdb
//   CRandomAppearanceMorph::BodyPartTextureMorphs, FableWin.pdb ?resize@?$vector@V?$CVectorMap@KVCTextureMorph@... of
//   the landed 0x0086EA80). The callee 0x00673E10 is the map base's vector<pair<unsigned long, CTextureMorph> > copy
//   constructor (bound). Already the bound spelling of reloc_bindings.tsv (from 0x0086E1C0); the second binding
//   ?UninitCopy@@YIPAUElement_0086e4b0@@... (from 0x0086E4B0) was a stand-in; that row now binds this spelling. The twin 0x00674CE0 is the
//   const-source instantiation __uninitialized_copy<const CTextureMorphMap*, CTextureMorphMap*> (bound PBV; its callers are
//   _M_allocate_and_copy 0x00674EB0 and operator= 0x006753F0, which copy from a const vector), so the two bodies are two
//   COMDATs. The manifest "_Uninit_copy<CFeatDef*,...>" is propagated (CFeatDef is 100 bytes).
// Form: explicit instantiation of the shared stlport/fable_containers.h template on the real element type.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#include "stlport/fable_containers.h"
#include "engine/CRandomAppearanceMorph.h"
typedef CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph> TMap;
typedef TMap TElement;
template TElement* std::__uninitialized_copy<TElement*,TElement*>(TElement*, TElement*, TElement*, const std::__false_type&);
