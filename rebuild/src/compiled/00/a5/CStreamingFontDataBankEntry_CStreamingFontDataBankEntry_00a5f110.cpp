// CStreamingFontDataBankEntry::CStreamingFontDataBankEntry(unsigned long type, unsigned long index, CStreamingFontDataBank* bank) -- an entry of the bank without a font
// Leaf: ??0CStreamingFontDataBankEntry@@QAE@KKPAVCStreamingFontDataBank@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A5F110, 49 bytes; stores the class table 0x0129D5B4.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CBaseClassNonCopyable's constructor 0x0099A2F0. Nothing calls it: CStreamingFontDataBank::NotifyEntryAdded 0x00A5F430 has it expanded.
// Unit: CStreamingFontDataBank::NotifyEntryAdded 0x00A5F430 has this constructor expanded, so both stood in one source file; its row includes this file.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_VT_CSTREAMINGFONTDATABANKENTRY
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK
#define FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK_IMPLICIT_DTOR
#define FABLE_RETAIL_VT_CSTREAMINGFONTDATABANK
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "fable_string.h"
#include "engine/CStreamingFontDataBank.h"
#include "engine/CStreamingFontDataBankEntry.h"

CStreamingFontDataBankEntry::CStreamingFontDataBankEntry(unsigned long type, unsigned long index, CStreamingFontDataBank* bank)
    : Bank(bank), Index(index), DataType(type)
{
}

void CStreamingFontDataBank::NotifyEntryAdded(unsigned long type, unsigned long index, const CArray<char>& info)
{
    while (index >= Fonts.size())
        Fonts.push_back(0);
    CStreamingFontDataBankEntry* entry = 0;
    if (type == 0 || type == 1 || type == 2)
        entry = new CStreamingFontDataBankEntry(type, index, this);
    Fonts[index] = entry;
    CBankFile::NotifyEntryAdded(type, index, info);
}
