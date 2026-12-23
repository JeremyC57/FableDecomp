// CLipSyncDataBank::GetDataFormatVersion() -- the version number of the bank's data format, 112
// Leaf: ?GetDataFormatVersion@CLipSyncDataBank@@UAEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A42790, 6 bytes.
// Identity: slot 8 of CLipSyncDataBank's vftable 0x0129D3D4 and of no other table; the spelling is in Ego_r.pdb and FableWin.pdb.
//   Was the free function CLipSyncDataBank_GetDataFormatVersion.
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CLIPSYNCDATABANK_CLASS
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#define FABLE_RETAIL_LIPSYNC_BANK_CLOSE
#define FABLE_RETAIL_LIPSYNC_BANK_DTOR               // the class's own virtual functions
#include "engine/CLipSyncDataBank.h"

unsigned long CLipSyncDataBank::GetDataFormatVersion()
{
    return 112;
}
