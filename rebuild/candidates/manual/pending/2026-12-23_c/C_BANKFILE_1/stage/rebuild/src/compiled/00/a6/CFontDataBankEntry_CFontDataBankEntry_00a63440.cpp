// CFontDataBankEntry::CFontDataBankEntry(unsigned long type, unsigned long index, CFontDataBank* bank) -- an entry of the bank without a font
// Leaf: ??0CFontDataBankEntry@@QAE@KKPAVCFontDataBank@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A63440, 49 bytes; stores the class table 0x0129DA70.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callee: CBaseClassNonCopyable's constructor 0x0099A2F0. Nothing calls it: CFontDataBank::NotifyEntryAdded 0x00A636C0 has it expanded.
// Unit: CFontDataBank::NotifyEntryAdded 0x00A636C0 has this constructor expanded, so both stood in one source file; its row includes this file.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_VT_CFONTDATABANKENTRY
#define FABLE_RETAIL_CBANKSTATEBLOCK_INLINE_DTOR
#define FABLE_RETAIL_CFONTBANKSTATEBLOCK
#define FABLE_RETAIL_CFONTBANKSTATEBLOCK_IMPLICIT_DTOR
#define FABLE_RETAIL_VT_CFONTDATABANK
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include "fable_string.h"
#include "engine/CFontDataBank.h"
#include "engine/CFontDataBankEntry.h"

CFontDataBankEntry::CFontDataBankEntry(unsigned long type, unsigned long index, CFontDataBank* bank)
    : Bank(bank), Index(index), DataType(type)
{
}

void CFontDataBank::NotifyEntryAdded(unsigned long type, unsigned long index, const CArray<char>& info)
{
    while (index >= Fonts.size())
        Fonts.push_back(0);
    CFontDataBankEntry* entry = 0;
    if (type == 0)
        entry = new CFontDataBankEntry(type, index, this);
    Fonts[index] = entry;
    CBankFile::NotifyEntryAdded(type, index, info);
}
