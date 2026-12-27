// NGameText::CDataBank::CDataBank() -- an empty text bank that keeps at most 64 KB of loaded texts
// Leaf: ??0CDataBank@NGameText@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009C85A0, 141 bytes; class tables 0x0129B4D4 (CBankFileAsync part) and 0x0129B528 (CResourceBank part).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBankFileAsync's constructor 0x009D5F80, CResourceBank's constructor 0x009FC5F0, CResourceList::SetMaximumMemory 0x009FC520.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CMESHDATABANK_NOTIFY_ENTRY
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_CRESOURCELIST_MAKEFREESPACE
#define FABLE_RETAIL_NGAMETEXT_DATABANK_GROUPTEXT
#define FABLE_RETAIL_NGAMETEXT_GETPGROUPENTRY
#define FABLE_RETAIL_NGAMETEXT_CDATABANK_NOTIFYENTRYADDED
#define FABLE_RETAIL_VT_NGAMETEXT_CDATABANK
#define FABLE_RETAIL_CBANKFILE_CTOR_DECL
#define FABLE_RETAIL_WORLD_LEVEL_WAD_PASS33
#define FABLE_RETAIL_CRESOURCE_SET_MAXIMUM_PASS33
#define FABLE_RETAIL_CRESOURCELIST_SETRESOURCEUNLOADDELAY
#include "fable_string.h"
#include "engine/NGameText_CDataBank.h"

namespace NGameText {
CDataBank::CDataBank()
{
    Seed = 0;
    GetResourceList().SetMaximumMemory(0x10000);
    GetResourceList().SetResourceUnloadDelay(0);
}
}
