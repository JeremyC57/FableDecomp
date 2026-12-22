// public: class CEngineSubPrimitiveRenderer::CSortElement * __thiscall std::vector<class CEngineSubPrimitiveRenderer::CSortElement, class std::allocator<class CEngineSubPrimitiveRenderer::CSortElement>>
// Leaf: ?erase@?$vector@VCSortElement@CEngineSubPrimitiveRenderer@@V?$allocator@VCSortElement@CEngineSubPrimitiveRenderer@@@std@@@std@@QAEPAVCSortElement@CEngineSubPrimitiveRenderer@@PAV34@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B85AE0; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_TINST_B1R; best evidence, one source): the retail caller 0x00B847D0 (CEngineSubPrimitiveRenderer::RadixSort) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?erase@CRetailVector_pod8@@QAEPAUSElement8@@PAU2@0@Z.
// Model: the caller 0x00B847D0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 977c45f19a).
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINESUBPRIMITIVERENDERER_RADIXSORT
#define FABLE_RETAIL_CARRAY_GETASCARRAY_START
#include "engine/CEngineSubPrimitiveRenderer.h"
#include <string.h>

template CEngineSubPrimitiveRenderer::CSortElement * std::vector<CEngineSubPrimitiveRenderer::CSortElement, std::allocator<CEngineSubPrimitiveRenderer::CSortElement> >::erase(CEngineSubPrimitiveRenderer::CSortElement *, CEngineSubPrimitiveRenderer::CSortElement *);
