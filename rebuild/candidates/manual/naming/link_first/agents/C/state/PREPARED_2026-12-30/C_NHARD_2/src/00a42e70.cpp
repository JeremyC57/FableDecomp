// CLipSyncDataBank::NotifyBankSize(unsigned long size, const CArray<CBankFileDataTypeCount>&) -- one entry for each entry of the bank
// Flags: /O2 /Oy /W3 /Gr
// Leaf: ?NotifyBankSize@CLipSyncDataBank@@MAEXKABV?$CArray@VCBankFileDataTypeCount@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A42E70, 45 bytes.
// Name: Ego_r.pdb and FableWin.pdb. The statement is that of the debug build.
// The bodies of the vector's resize chain are visible, as in the file of the class, and called; with them and /Gr the copies equal their homes 0x00A43F20, 0x00A43CD0, 0x00A43B20.
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_COPY_BACKWARD_NOINLINE
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_RETAIL_CLIPSYNCDATABANKENTRY_CTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE   // 0x00A43F20
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // the deleter is the landed row (CResourceBank 0x00991E00): only declared here
#include <stddef.h>
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33          // CBankFileAsync() declared
#define FABLE_RETAIL_CBANKFILEASYNC_SETNONCACHED
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CLIPSYNCDATABANK_CLASS
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#define FABLE_RETAIL_SOUND_BANK_REGISTER_PASS32      // CLipSyncDataBank() declared
#define FABLE_RETAIL_LIPSYNC_BANK_CLOSE
#define FABLE_RETAIL_LIPSYNC_BANK_DTOR               // the class's own virtual functions
#define FABLE_RETAIL_CLIPSYNCDATABANK_UPDATE
#define FABLE_RETAIL_CLIPSYNCDATABANK_RTTI_DECLS
#include "engine/CLipSyncDataBank.h"

void CLipSyncDataBank::NotifyBankSize(unsigned long size, const CArray<CBankFileDataTypeCount>&)
{
    Entries.resize(size);
}
