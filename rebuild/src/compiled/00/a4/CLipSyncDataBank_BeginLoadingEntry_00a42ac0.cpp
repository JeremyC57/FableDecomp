// Leaf: ?BeginLoadingEntry@CLipSyncDataBank@@QAEXK@Z
// CLipSyncDataBank::BeginLoadingEntry(unsigned long index) -- when the bank entry exists and its record (8-byte entries at +0x164) has no object yet, start the record's asynchronous load
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A42AC0, length 42 bytes.
// Callees: CBankFile::EntryExists(unsigned long) @ 0x009CC190 (on `this`), CLipSyncDataBankEntry::BeginLoading(unsigned long, CLipSyncDataBank*) @ 0x00A42980
// (on the record: `lea ecx,[eax+edi*8]`, arguments pushed right to left: the bank, then the index). Shape: the record address is formed once for the
// null test and the call (a reference local); the index stays in edi. The chunk label "CEditWorldMap::IsMapChangeable" is propagated (the callees are
// the lip-sync bank's); the entries live at +0x164 of the retail layout (first word of a CArray).
// agentNF20 (2026-11-11): BeginLoading is Ego_r.pdb / FableWin.pdb ?BeginLoading@CLipSyncDataBankEntry@@AAEXKAAVCLipSyncDataBank@@@Z
//   (private: the bank is the friend that calls it; unsigned long index, the bank by reference).
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#include "engine/CBankFile.h"
class CLipSyncDataBank;

class CLipSyncDataBankEntry { public:                     // 8 bytes: the counted object pointer and a word
    void* m_pObject;
    long  m_state;
private:
    friend class CLipSyncDataBank;
    void BeginLoading(unsigned long index, CLipSyncDataBank& bank);   // 0x00A42980
};

// P2_BF_1: the bank derives the shared engine/CBankFile.h (0x110 bytes, its vftable word first); EntryExists is the inherited out-of-line
//   ?EntryExists@CBankFile@@QBE_NK@Z 0x009CC190 (Ego_r.pdb / FableWin.pdb; FABLE_RETAIL_CBANKFILE_ENTRYQUERY), was a CLipSyncDataBank stand-in.
class CLipSyncDataBank : public CBankFile { public:
    unsigned char          _bank_0x110[0x164 - sizeof(CBankFile)];   // +0x110 .. +0x164: the bank state
    CLipSyncDataBankEntry* m_pEntries;             // +0x164 CArray<CLipSyncDataBankEntry>::m_pFirst
    void BeginLoadingEntry(unsigned long index);
};

void CLipSyncDataBank::BeginLoadingEntry(unsigned long index)
{
    if (EntryExists(index)) {
        CLipSyncDataBankEntry& entry = m_pEntries[index];
        if (entry.m_pObject == 0)
            entry.BeginLoading(index, *this);
    }
}