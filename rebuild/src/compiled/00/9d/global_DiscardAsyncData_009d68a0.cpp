//
// Body ported onto the shared headers from the Codex pass 33 unit respell/009d68a0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?DiscardAsyncData@CBankFileAsyncData@@SIXAAV?$CCountedPointer@VCBankFileAsyncData@@@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_CBANKFILEASYNC_DATA
#define FABLE_RETAIL_CBANK_DISCARD_PASS33
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#include "engine/CBankFileAsyncData.h"
#include "engine/CBankFileAsync.h"

// FableWin 02FFA890, Ego_r and the established C3DAnimation call shape.
void __fastcall CBankFileAsyncData::DiscardAsyncData(CCountedPointer<CBankFileAsyncData>& data)
{
    if (data.Get())
        data->BankFile.DiscardAsyncData(data);
}
