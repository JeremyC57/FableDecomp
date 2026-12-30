// CLipSyncDataBank::NotifyEntryAdded(unsigned long id, unsigned long index, const CArray<char>& data) -- makes room for the entry and keeps its duration, the first float of its data
// Flags: /O2 /Oy /W3 /Gr
// Leaf: ?NotifyEntryAdded@CLipSyncDataBank@@MAEXKKABV?$CArray@D@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A42DF0, 119 bytes.
// Name: Ego_r.pdb and FableWin.pdb. The statements are those of the debug build (FableWin 0x0310D6B0).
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
#define FABLE_RETAIL_LIPSYNC_GETDATA_PASS33
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_OUTOFLINE   // 0x00A43F20
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // the deleter is the landed row (CResourceBank 0x00991E00): only declared here
#include <stddef.h>
#include <string.h>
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

void CLipSyncDataBank::NotifyEntryAdded(unsigned long id, unsigned long index, const CArray<char>& data)
{
    if (index >= Entries.size())
        Entries.resize(index + 1);
    float duration;
    memcpy(&duration, data.GetAsCArray(), sizeof(duration));
    Entries[index].Duration = duration;
    CBankFile::NotifyEntryAdded(id, index, data);
}
