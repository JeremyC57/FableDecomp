// NUISystem::NUISystem::CUIStateDef::~NUISystem::CUIStateDef() -- free the two owned buffers (+0x6c, then +0x29), then the inlined CDefPointeeBase destructor stores its vtable and tail-calls ~CResource
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00624DC0, length 49 bytes.
// Callees: free @ 0x00BFEA14 (x2, each under an explicit null test; the result dropped with `add esp,4`), CResource::~CResource
// @ 0x009FC550 (tail call; the manifest labels it "~CMemoryBlock", a propagated name). Vtable
// 0x01230BA0 = CDefPointeeBase (rtti-vtables.tsv): the inlined empty intermediate destructor's store.
// The class is NUISystem::NUISystem::CUIStateDef: its scalar deleting destructor @ 0x00625160 (slot 0 of vtable 0x0125871C) inlines this exact body (+0x6c then +0x29), and this plain destructor is called on a stack object @ 0x00632EDD; the manifest label "~CCompressedMemoryDataInputStream" is propagated.
// Same shape as the landed 0x004D9861 / 0x004E27E0: the most-derived class is `__declspec(novtable)`
// (abstract, its own vtable store never appears), its two buffer members are destroyed in reverse
// declaration order by an inline `if (p) free(p)` destructor, and a non-virtual destructor beside a
// virtual function keeps the lander on the plain `??1` body. The def-class layout is byte packed
// (the second buffer sits at the unaligned +0x29, as every CParentDefClassBase-derived def).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/006224c0/respell/00624dc0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
// Leaf: ??1CUIStateDef@NUISystem@@UAE@XZ
// Flags: /Gr
#define FABLE_RETAIL_STLP_VECTOR_ORIGINAL_RESIZE_INSERT_CHAIN_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_FILL_INSERT_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_PDCB_TYPED_MEMBERS
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CUISTATEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/NUISystem_CUIStateDef.h"


template void std::vector<NUISystem::CUIStateDef>::resize(unsigned);
