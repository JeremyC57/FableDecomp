// CLipSyncDataBank::PrepareDataForInclusion(unsigned long, const CArray<CCharString>&, unsigned long, const CCountedPointer<CBankStateBlock>, CDataOutputStream&,
//   CDataOutputStream&) -- this bank adds no data here; only the by-value counted pointer is released
// Leaf: ?PrepareDataForInclusion@CLipSyncDataBank@@MAEXKABV?$CArray@VCCharString@@@@KV?$CCountedPointer@VCBankStateBlock@@@@AAVCDataOutputStream@@2@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A42940, `ret 1Ch`.
// Identity: slot 16 of CLipSyncDataBank's vftable 0x0129D3D4 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
//   Was the free function CLipSyncDataBank_PrepareDataForInclusion.
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLIPSYNCDATABANK_CLASS
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#define FABLE_RETAIL_LIPSYNC_BANK_CLOSE
#define FABLE_RETAIL_LIPSYNC_BANK_DTOR               // the class's own virtual functions
#include "engine/CLipSyncDataBank.h"

void CLipSyncDataBank::PrepareDataForInclusion(unsigned long, const CArray<CCharString>&, unsigned long, const CCountedPointer<CBankStateBlock>, CDataOutputStream&, CDataOutputStream&)
{
}
