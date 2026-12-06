// CPersistContext::Transfer<std::list<CReactionMatch*> >(std::list<CReactionMatch*>& value) -- the one-argument persist transfer as TLC's release persist macro calls it (CheckCRC(""), a CPersistTraits<list<CReactionMatch*> > local, MODE_LOAD_BINARY -> TransferBinaryIn, MODE_SAVE_BINARY -> TransferBinaryOut)
// Leaf: ??$Transfer@V?$list@PAVCReactionMatch@@V?$allocator@PAVCReactionMatch@@@std@@@std@@@CPersistContext@@QAEXAAV?$list@PAVCReactionMatch@@V?$allocator@PAVCReactionMatch@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067BFB0, length 108 bytes (padded to 112), `ret 4`, /O2.
// Callees: CPersistContext::CheckCRC @ 0x00404500 (the pooled empty key @ 0x0122D70E), malloc @ 0x00BFEA0E (the traits' DefaultVal list
//   head node: STLport's list default ctor inline), CPersistTraits<list<CReactionMatch*> >::TransferBinaryOut @ 0x00678250 / TransferBinaryIn
//   @ 0x006782B0, ~_List_base<CReactionMatch*> @ 0x004AB420 (the traits' DefaultVal: STLport's empty ~list() inline, the base dtor out of line).
// Identity: Ego_r.pdb + FableWin.pdb name the named form ??$Transfer@V?$list@PAVCReactionMatch@@...@CPersistContext@@QAEXPBDAAV?$list..@Z;
//   TLC's release persist macro drops the name argument (the one-argument convention of the landed Transfer<T> rows, e.g. 0x0046F8DA;
//   DEF15 ruling 3); the caller 0x00679740 (COpinionReactionManagerDef::Transfer, member Matches) binds this spelling since runs/orm.
//   The traits members are the Ego_r.pdb + FableWin.pdb spellings (?TransferBinaryIn@?$CPersistTraits@V?$list@PAVCReactionMatch@@..@@QAEXAAVCMemoryDataInputStream@@AAV..@Z,
//   ?TransferBinaryOut@..@@QAEXAAVCDataOutputStream@@ABV..@Z: FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF). 0x004AB420 is the base dtor
//   (its body is clear() + deallocate of the head; 0x0067BC90 and 0x004AC000 are 5-byte `jmp 0x004AB420` list::~list copies, as retail's
//   ~list<NUISystem::CComponent*> 0x0042B6D2 jumps to ~_List_base 0x0042ABCA), so the call is ~_List_base, visible but out of line
//   (FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE).
// PRIORITY def17 (DEF16): was the descriptive member TransferReactionMatchList_0067bfb0 on row-local CPersistContext / traits / list
//   stand-ins (DEF15 NAME_FIXES 4); now the shared one-argument body (engine/CPersistContext.h FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BINARY_BODY).
// PRIORITY def18 (DEF17): the traits' DefaultVal list head is built as retail builds it (`push 0Ch ; call malloc ; mov [eax],eax ;
//   mov [eax+4],eax ; mov [esp+8],eax`, no null store into the list before the allocation): stlport/fable_containers.h
//   FABLE_RETAIL_STLP_LIST_BASE_CTOR_NO_NULL_STORE (landing_def16_d17 ruling 2). Fixes T3 nf374 line 0x006782B0 (binder 0x0067BFB0).
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BINARY_BODY
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_EMPTY_DTOR
#define FABLE_RETAIL_CPERSISTTRAITS_BINARYOUT_CONSTREF
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE
#define FABLE_RETAIL_STLP_LIST_BASE_CTOR_NO_NULL_STORE
#include "stlport/fable_containers.h"
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
class CReactionMatch;

template void CPersistContext::Transfer<std::list<CReactionMatch*> >(std::list<CReactionMatch*>& value);
