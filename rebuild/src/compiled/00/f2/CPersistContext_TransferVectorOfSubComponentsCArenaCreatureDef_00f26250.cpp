// CPersistContext::TransferVectorOfSubComponents<CArenaCreatureDef>(const char* name, std::vector<CArenaCreatureDef>& value) -- persist a vector of CArenaCreatureDef sub-component defs: CRC-check the key, then by mode text load (through the transferable-vector wrapper) / binary load (count, resize, each element's Transfer) / binary save (count, each element) / reset pass (each element)
// Leaf: ??$TransferVectorOfSubComponents@VCArenaCreatureDef@@@CPersistContext@@QAEXPBDAAV?$vector@VCArenaCreatureDef@@V?$allocator@VCArenaCreatureDef@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F26250, 380 bytes incl. the 5-entry switch table at 0x00F263B8 (entry 1 is 0: no
//   text-save arm), `ret 8`. PDB (Ego_r): ??$TransferVectorOfSubComponents@VCArenaCreatureDef@@@CPersistContext@@QAEXPBDAAV?$vector@VCArenaCreatureDef@@V?$allocator@VCArenaCreatureDef@@@std@@@std@@@Z
// Identity (proven): (1) the sole caller is CArenaWaveDef::Transfer 0x00F261F0 (landed), which passes the key "Creatures"
//   (0x012FB3FC) and its `std::vector<CArenaCreatureDef> Creatures` member (+0x2C); (2) the element stride 0x38 (the
//   0x92492493 / sar 5 count division) is sizeof(CArenaCreatureDef) (Ego_r.pdb 56: CDefClassBase 0x28 + CreatureType,
//   NumCreatures, HUDType, DeathScore), and the element constructor / destructor / resize called here are the CArenaCreatureDef
//   ones (0x00F263D0 ??0CArenaCreatureDef@@QAE@XZ, 0x00F25E40 ??1CArenaCreatureDef@@UAE@XZ landed,
//   0x00F26490 ?resize@?$vector@VCArenaCreatureDef@@...@std@@QAEXIABVCArenaCreatureDef@@@Z). The catalog label
//   "Transfer<signed_char>" is propagated (NAME_FIXES.tsv).
// Callees: CPersistContext::CheckCRC 0x00404500, CPersistContext::TransferVectorOfSubComponentsLoadText 0x009BC120 (takes the
//   {vtable 0x012FB41C, vector*} CPersistContext_TransferableVectorOfSubComponents<CArenaCreatureDef> wrapper), CDataOutputStream::
//   WriteSLONG 0x00993EB0, CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, CArenaCreatureDef() 0x00F263D0, vector::resize(n, x)
//   0x00F26490 (STLport's inline resize(n) builds the default element and calls it), ~CArenaCreatureDef 0x00F25E40, the element's
//   virtual Transfer(CPersistContext&) (CDefClassBase slot 18, +0x48).
// Shape: the landed TransferVectorOfSubComponents<CArenaRoundDef> 0x00F349F0 template (closed-enum switch, `default: __assume(0)`,
//   cases in source order 4,3,2,0; the binary-load count read inline into the dead key-argument slot) with STLport's two-step
//   resize(n) -> resize(n, _Tp()) and the retail CDefClassBase chain from engine/CDefClassBase.h.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOROFSUBCOMPONENTS_NAMED
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERABLEVECTOROFSUBCOMPONENTSGENERICTYPE_NOVTABLE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CArenaCreatureDef.h"
#include "engine/CPersistContext.h"

template void CPersistContext::TransferVectorOfSubComponents<CArenaCreatureDef>(const char* name, std::vector<CArenaCreatureDef>& value);