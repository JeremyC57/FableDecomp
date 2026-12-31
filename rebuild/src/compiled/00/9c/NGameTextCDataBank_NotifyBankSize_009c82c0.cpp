// NGameText::CDataBank::NotifyBankSize(unsigned long noEntries, const CArray<CBankFileDataTypeCount>& counts) -- for a read-only bank, size the entry table to the bank and pre-reserve the text and group entry buffers from the per-type entry counts
// Leaf: ?NotifyBankSize@CDataBank@NGameText@@MAEXKABV?$CArray@VCBankFileDataTypeCount@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C82C0, 122 bytes (+6 int3 padding), `ret 8`.
// Name: FableWin.pdb ?NotifyBankSize@CDataBank@NGameText@@MAEXKABV?$CArray@VCBankFileDataTypeCount@@@@@Z (protected virtual,
// catalog vfunc_10); same shape as the landed CMeshDataBank::NotifyBankSize 0x00A26660.
// Callees: std::vector<CDataBankEntry*>::resize(unsigned int, CDataBankEntry* const&) @ 0x009CAEB0 (fill value = a zero pointer in the frame),
// std::vector<CDataBankTextEntry>::reserve @ 0x009CB1F0 (8-byte elements), std::vector<CDataBankGroupEntry>::reserve @ 0x009CB2A0.
// Layout: ReadOnly +0x8D (CBankFile); Ego_r.pdb CDataBank members are 0x74 above retail with 16-byte CArrays: retail
// Entries +0x1E0, TextEntryBuffer +0x1EC, GroupEntryBuffer +0x1F8 (12-byte retail CArrays; the ctor 0x009C85A0 zeroes them).
// Shape: everything under the ReadOnly test; the count walk is an index loop over 8-byte {type, count} records strength-reduced
// to a pointer and a down-counter; type 0 adds to the text total (ebp), type 1 to the group total (ebx, which is also the zero).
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
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#include "fable_string.h"
#include "engine/NGameText_CDataBank.h"
#include "engine/CBankFileDataTypeCount.h"

void NGameText::CDataBank::NotifyBankSize(unsigned long noEntries, const CArray<CBankFileDataTypeCount>& counts)
{
    if (ReadOnly) {
        Entries.resize(noEntries, 0);
        unsigned long textCount = 0;
        unsigned long groupCount = 0;
        for (unsigned long i = 0; i < counts.size(); ++i) {
            long type = counts[i].DataType;
            unsigned long count = counts[i].Count;
            if (type == 0)
                textCount += count;
            else if (type == 1)
                groupCount += count;
        }
        TextEntryBuffer.reserve(textCount);
        GroupEntryBuffer.reserve(groupCount);
    }
}
