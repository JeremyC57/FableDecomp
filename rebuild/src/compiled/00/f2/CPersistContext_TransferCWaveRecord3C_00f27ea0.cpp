// CPersistContext::TransferVectorOfSubComponents<CArenaWaveDef>(const char* name, std::vector<CArenaWaveDef>& value) -- persist a vector of CArenaWaveDef sub-component defs (the "Waves" member of its owner): CRC-check the key, then by mode text load (through the transferable-vector wrapper) / binary load (count, resize, each element's Transfer) / binary save (count, each element) / per-element pass
// Leaf: ??$TransferVectorOfSubComponents@VCArenaWaveDef@@@CPersistContext@@QAEXPBDAAV?$vector@VCArenaWaveDef@@V?$allocator@VCArenaWaveDef@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00F27EA0, 364 bytes (the 5-entry switch table follows the code; entry 1 is 0:
// there is no text-save arm), `ret 8`. Called from 0x00F27E91 with the key "Waves" (0x012FB584) and the owner's vector at +0x2C.
// Callees: CPersistContext::CheckCRC 0x00404500, the sub-component text-load helper 0x009BC120 (takes the
// {vtable 0x012FB598, vector*} transferable-vector wrapper), CDataOutputStream::WriteSLONG 0x00993EB0,
// CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, vector<T>::resize(n) 0x00F280A0 (out of line: it builds the
// default element and calls resize(n, x) itself), the element's virtual Transfer(CPersistContext&) (slot 18, +0x48).
// The script module has no RTTI (the element class is identified below). The manifest's
// "Transfer<signed_char>" label is propagated; its twin 0x00F28610 is the same template over the other wave record.
// HEAD shape: the landed Transfer<CCreatureEntry> 0x00F274D0 template verbatim (closed-enum switch, `default: __assume(0)`,
// cases in source order 4,3,2,0; the count of the binary load is read inline into the dead key-argument slot),
// with the one-argument out-of-line resize(n) instead of resize(n, T()).
// Identity (wfr3 C09, 2026-12-02): the element is CArenaWaveDef (was the descriptive CWaveRecord3C): the PDB spelling above is the tracker's
//   pdb_spelling for this address and the table line its caller already binds (witness 0x00F27E60); sizeof(CArenaWaveDef) is the element
//   stride and its owner's Waves vector is the "Waves" key. The wrapper vtable 0x012FB598 is
//   CPersistContext_TransferableVectorOfSubComponents<CArenaWaveDef> (its Size / AreDefaultValsApplied / SetDefaultValsApplied / Transfer
//   selves are bound under that class name); vector<CArenaWaveDef>::resize(n) is 0x00F280A0.
// Shape: the shared engine/CPersistContext.h named body (FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOROFSUBCOMPONENTS_NAMED, the landed
//   0x00F334E0 form) instantiated for CArenaWaveDef (engine/CArenaWaveDef.h) over the STLport std::vector, with the one-argument resize declared
//   only (FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL: retail calls it out of line). Replaces the row-local models.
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
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CArenaWaveDef.h"
#include "engine/CPersistContext.h"

// Scaffolding, not retail. Slot 1 of the wrapper table is the home 0x00F28550: declared only, so this object holds no copy of it.
template <> void CPersistContext_TransferableVectorOfSubComponents<CArenaWaveDef>::Resize(long size);
template void CPersistContext::TransferVectorOfSubComponents<CArenaWaveDef>(const char* name, std::vector<CArenaWaveDef>& value);
