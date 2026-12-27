// CPersistContext::Transfer<CHeroSoulsCreatureDef>(const char* name, vector<CHeroSoulsCreatureDef>& value) -- persist a vector of 0x34-byte sub-component records (the "Creatures" member of its owner): CRC-check the key, then by mode text load / binary load (count, resize, each element's Transfer) / binary save (count, each element) / per-element pass
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F274D0 (the 5-entry switch table at 0x00F27638 follows the code; entry 1
// is 0: there is no text-save arm), `ret 8`. Called from 0x00F274C1 with the key "Creatures" (0x012FB3FC) and the
// owner's vector at +0x2C.
// Callees: CPersistContext::CheckCRC 0x00404500, the sub-component text-load helper 0x009BC120 (takes the
// {vtable 0x012FB570, vector*} transferable-vector wrapper), CDataOutputStream::WriteSLONG 0x00993EB0,
// CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, the element's ctor 0x00F27650 / dtor 0x00F270D0 (vtable
// 0x012FB500, two CCharString members at +0x28/+0x2C; the script module has no RTTI, so the element class name is
// descriptive), vector<T>::resize(n, const T&) 0x00F27710, the element's virtual Transfer(CPersistContext&) (slot 18,
// +0x48). The manifest's "Transfer<signed_char>" label is propagated.
// Shape: the landed Transfer<CQuestActivityRecord> (0x00569F20) closed-enum switch (`default: __assume(0)`, cases in
// source order 4,3,2,0) with the landed TransferVectorOfSubComponents<CUIStateDef> (0x00632E00) arms: binary load reads
// the count inline, resizes with a default-constructed temporary and transfers each element; binary save writes the
// count first; mode 4 transfers each element only.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x009BC120 ?TransferVectorOfSubComponentsLoadText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableVectorOfSubComponentsGenericType@@@Z (was ?TransferSubComponentVectorLoadText@CPersistContext@@QAEXPBDAAVCPersistContext_TransferableVectorGenericType@@@Z)
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00f274d0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$TransferVectorOfSubComponents@VCHeroSoulsCreatureDef@@@CPersistContext@@QAEXPBDAAV?$vector@VCHeroSoulsCreatureDef@@V?$allocator@VCHeroSoulsCreatureDef@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3
// The Creatures field in CHeroSoulsWaveDef is a vector of 52-byte CHeroSoulsCreatureDef objects.
// Its named transfer is the two-argument CPersistContext member template.
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_TRANSFER_AND_SIZE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOROFSUBCOMPONENTS_NAMED
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERABLEVECTOROFSUBCOMPONENTSGENERICTYPE_NOVTABLE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CHeroSoulsCreatureDef.h"
#include "engine/CPersistContext.h"

template void CPersistContext::TransferVectorOfSubComponents<CHeroSoulsCreatureDef>(
    const char*, std::vector<CHeroSoulsCreatureDef>&);
