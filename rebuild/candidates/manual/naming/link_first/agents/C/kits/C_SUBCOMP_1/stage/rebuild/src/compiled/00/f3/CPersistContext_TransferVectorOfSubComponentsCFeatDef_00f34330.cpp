// CPersistContext::TransferVectorOfSubComponents<CFeatDef>(const char* name, std::vector<CFeatDef>& value) -- persist a vector of CFeatDef sub-component defs: CRC-check the key, then by mode text load (through the transferable-vector wrapper) / binary load (count, resize, each element's Transfer) / binary save (count, each element) / reset pass (each element)
// Leaf: ??$TransferVectorOfSubComponents@VCFeatDef@@@CPersistContext@@QAEXPBDAAV?$vector@VCFeatDef@@V?$allocator@VCFeatDef@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00F34330, 400 bytes incl. the 5-entry switch table at 0x00F344AC (entry 1 is 0: no
//   text-save arm), `ret 8`. PDB spelling by the Ego_r pattern of its siblings (??$TransferVectorOfSubComponents@VCArenaRoundDef@@@...):
//   ??$TransferVectorOfSubComponents@VCFeatDef@@@CPersistContext@@QAEXPBDAAV?$vector@VCFeatDef@@V?$allocator@VCFeatDef@@@std@@@std@@@Z
// Identity (proven): (1) the sole caller 0x00F332CE (the owning def's Transfer, un-catalogued, right before the landed
//   TransferVectorOfSubComponents<CArenaRoundDef> call at 0x00F332E1 with "ArenaRounds") passes the key 0x012FBA04 and the owner's
//   vector at +0x1038; (2) the element stride 0x64 (the 0x51EB851F / sar 5 count division) is sizeof(CFeatDef) (Ego_r.pdb 100:
//   CDefClassBase 0x28 + FeatName .. CO_ItemName), the wrapper vtable 0x01301C54 holds the catalogued
//   CPersistContext_TransferableVectorOfSubComponents<CFeatDef> slots (0x00F344F0 Size, 0x00F349B0 Resize, 0x00F34510
//   AreDefaultValsApplied, 0x00F34530 SetDefaultValsApplied, 0x00F34560 Transfer; Ego_r names), and the element ctor / resize are
//   0x00F344C0 (??0CFeatDef@@QAE@XZ; the catalog's CAIStateGroup_HoverHornetQueen / CVtable012fb778 labels are propagated) and
//   0x00F34580 (?resize@?$vector@VCFeatDef@@V?$allocator@VCFeatDef@@@std@@@std@@QAEXIABVCFeatDef@@@Z). CFeatDef declares no
//   destructor: the default element's implicit ~CFeatDef is expanded inline (the CDefPointeeBase vtable 0x01230BA0 store, then
//   CResource::~CResource 0x009FC550). The catalog label "Transfer<signed_char>" is propagated (NAME_FIXES.tsv).
// Callees: CPersistContext::CheckCRC 0x00404500, CPersistContext::TransferVectorOfSubComponentsLoadText 0x009BC120, CDataOutputStream::
//   WriteSLONG 0x00993EB0, CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0, CFeatDef() 0x00F344C0, vector<CFeatDef>::resize(n, x)
//   0x00F34580, CResource::~CResource 0x009FC550, the element's virtual Transfer(CPersistContext&) (CDefClassBase slot 18, +0x48).
// Shape: as the landed TransferVectorOfSubComponents<CArenaRoundDef> 0x00F349F0 template with STLport's two-step resize(n) ->
//   resize(n, _Tp()) over a def with an implicit destructor (engine/CDefClassBase.h retail chain).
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
#define FABLE_RETAIL_CFEATDEF_IMPLICIT_DTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CFeatDef.h"
#include "engine/CPersistContext.h"

template void CPersistContext::TransferVectorOfSubComponents<CFeatDef>(const char* name, std::vector<CFeatDef>& value);