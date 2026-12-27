// CBankFileAsyncEntry::CBankFileAsyncEntry(CBankFileAsync& bank_file, unsigned long index) -- one entry of a bank, with its size rounded up as the bank stores it
// Leaf: ??0CBankFileAsyncEntry@@AAE@AAVCBankFileAsync@@K@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009D5260, 52 bytes; stores the class table 0x0129B880.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBaseClassNonCopyable's constructor 0x0099A2F0, CBankFile::GetEntryDataSize 0x009CC240, CBankFile::Align 0x009CBB90.
// Unit: CBankFileAsync::GetAsyncEntry 0x009D58D0 has this constructor expanded, so both stood in one source file; its row includes this file.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_ENTRYDATASIZE
#define FABLE_RETAIL_CBANKFILE_ALIGN
#define FABLE_RETAIL_CBANKFILEASYNCENTRY_WATER
#define FABLE_RETAIL_CBANKFILEASYNCENTRY_INLINE_DTOR
#define FABLE_RETAIL_CBANKFILEASYNC_GETASYNCENTRY
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#include "fable_string.h"
#include "engine/CBankFileAsyncEntry.h"

CBankFileAsyncEntry::CBankFileAsyncEntry(CBankFileAsync& bank_file, unsigned long index)
    : BankFile(bank_file), Index(index)
{
    PaddedSize = BankFile.Align(BankFile.GetEntryDataSize(index));
}

CCountedPointer<CBankFileAsyncEntry> CBankFileAsync::GetAsyncEntry(unsigned long index)
{
    CCountedPointer<CBankFileAsyncEntry> entry(new CBankFileAsyncEntry(*this, index));
    return entry;
}
