// CPersistContext::TransferVectorOfSubComponents<NUISystem::CUIStateDef>(vector<NUISystem::CUIStateDef>& value) -- binary persist of a vector of NUISystem::NUISystem::CUIStateDef sub-components: the element count, then each element's own virtual Transfer; a binary load resizes with a default-constructed element first
// Retail: Fable.exe (TLC, VC7.1) @ 0x00632E00, 263 bytes, `ret 4`. Called from 0x00631CFC.
// Label correction: catalogued as TransferVectorOfSubComponents<CEngineLocalDetailObjectDef> (propagated); the element is
//   0x7C bytes (reciprocal multiply 0x84210843 / `sar 6` = divide by 124, stride 0x7C) and the resize temporary is built by
//   0x00630350, which stores vtable 0x0125871C = NUISystem::NUISystem::CUIStateDef (RTTI): this is the NUISystem::CUIStateDef instantiation.
// Callees: CPersistContext::CheckCRC 0x00404500 (pooled empty key 0x0122D70E), CDataOutputStream::WriteSLONG 0x00993EB0,
//   CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, NUISystem::NUISystem::CUIStateDef::NUISystem::CUIStateDef() 0x00630350 (catalogued
//   NUISystem::CUIStateDef), its destructor 0x00624DC0 (catalogued "~CCompressedMemoryDataInputStream"), vector<NUISystem::CUIStateDef>::resize(n,
//   const T&) 0x00632F10, the element's virtual Transfer(CPersistContext&) (slot 18, +0x48).
// Shape: the landed 0x0067D6B0 template with the STLport `resize(n, T())` of the binary-load arm: the temporary is built by
//   the out-of-line constructor (its returned `this` is the pushed reference) in the 0x7C bytes above the ReadLong word and
//   destroyed after the call. A switch with only `case 2` and a `default` gives `sub eax,2 ; je`.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/006224c0/respell/00632e00 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$TransferVectorOfSubComponents@VCUIStateDef@NUISystem@@@CPersistContext@@QAEXAAV?$vector@VCUIStateDef@NUISystem@@V?$allocator@VCUIStateDef@NUISystem@@@std@@@std@@@Z
// Binary persistence of NUISystem state subcomponents in their original STLport vector.
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOROFSUBCOMPONENTS
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/NUISystem_CUIStateDef.h"
#include "engine/CPersistContext.h"
template void CPersistContext::TransferVectorOfSubComponents<NUISystem::CUIStateDef>(std::vector<NUISystem::CUIStateDef>&);
