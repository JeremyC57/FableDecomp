// CLipSyncDataBank::GetLipSyncData(long index) -- make sure entry `index` is decoded (start loading it when the bank holds it, build it), touch it in its resource list and return its counted data pointer
// Name (NF143, q4942 / q4943): ListRemove 0x009FBFB0 / ListInsert 0x009FBF90 are private CResource members in Ego_r.pdb / FableWin.pdb
//   (?ListRemove@CResource@@AAEXXZ / ?ListInsert@CResource@@AAEXPAV1@0@Z); the row's local CResource declares them private and the
//   touch (FableWin.pdb's inline CResource::TouchResource body) is a public inline CResource member, the 0x00A262B0 form (was public
//   QAE declarations and a Touch on the derived class).
// NF543 (2026-11-30; item 1, NF542 screen, NF533-1 header test): the self ?GetLipSyncData@CLipSyncDataBank@@QAE?AV?$CCountedPointer@$$CBUCLipSyncData@@@@J@Z respelled to the Ego_r.pdb / FableWin.pdb spelling
//   ?GetLipSyncData@CLipSyncDataBank@@QBE?AV?$CCountedPointer@VCLipSyncSampleData@@@@K@Z (const, unsigned long index, CCountedPointer<CLipSyncSampleData>: the row-local forward-declared
//   CLipSyncData takes its PDB name CLipSyncSampleData, the table's ??1 / Reset / DeleteData instantiation); engine/CLipSyncDataBank.h declares it so. Old spelling bound by this row only (tracker rec).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount are the header CCPPointerInfo's (same offsets).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A42FC0, 155 bytes. Callees: CBankFile::EntryExists 0x009CC190 (bool),
// CLipSyncDataBankEntry::BeginLoading 0x00A42980 (index, bank), CLipSyncDataBankEntry::CData::BuildLipSync
// 0x00A42EA0, CResource::ListRemove 0x009FBFB0, CResource::ListInsert 0x009FBF90.
// The catalog name "C3DAnimationInfo::GetAnimationStats" is propagated from the byte-similar 0x00A269C0; this
// body indexes the bank's CArray<CLipSyncDataBankEntry> (8-byte entries {CIVCountedPointer<CData> Data,
// float Duration}) at retail +0x164 (the PDB's CLipSyncDataBank puts Entries at +0x1D8) and `ret 8`
// (hidden result + index). CData derives from CResource (list +8, LastUsedFrame +0x18) and holds the
// result counted pointer at +0x1C. Shape: the entry address is a named local computed before the bank call
// (`lea ebx,[ebp*8]` kept for the re-indexed null test), the build test reads the data through the entry,
// the touch block is the inline resource-list move-to-tail, the result the add-ref copy constructor.
// The re-indexed slot is a REFERENCE local inside the `if` (`mov eax,[ecx+ebx] ; add ecx,ebx ; test eax,eax`);
// `Entries[index].Data == 0` in the condition gives `lea ecx,[ebx+eax] ; cmp [ecx],0`.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   agentNF20 (2026-11-11): BeginLoading is Ego_r.pdb / FableWin.pdb ?BeginLoading@CLipSyncDataBankEntry@@AAEXKAAVCLipSyncDataBank@@@Z
//   (private: the bank is the friend that calls it; unsigned long index, the bank by reference).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a42fc0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetLipSyncData@CLipSyncDataBank@@QBE?AV?$CCountedPointer@VCLipSyncSampleData@@@@K@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_CBANKFILE_FILENAMEINDICES
#define FABLE_RETAIL_CBANKFILE_ENTRY_VALIDITY_PASS33
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_GET
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CLIPSYNCDATABANK_CLASS
#define FABLE_RETAIL_CLIPSYNCDATABANK_ENTRIES
#define FABLE_RETAIL_CLIPSYNCDATABANK_LIPSYNCDATA
#define FABLE_RETAIL_GFPISNULL_CCOUNTEDPOINTER
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_CBANKFILEASYNCDATA_SIZEOF
#define FABLE_RETAIL_LIPSYNC_ENTRY_SIZEOF
#define FABLE_RETAIL_LIPSYNC_GETDATA_PASS33
#include "fable_string.h"
#include "engine/CResourceList.h"
#include "engine/CLipSyncDataBank.h"

CCountedPointer<CLipSyncSampleData> CLipSyncDataBank::GetLipSyncData(unsigned long index) const
{
    CLipSyncDataBank& bank = const_cast<CLipSyncDataBank&>(*this);
    CLipSyncDataBankEntry& entry = bank.Entries[index];
    if (EntryExists(index)) {
        CLipSyncDataBankEntry& slot = bank.Entries[index];
        if (!slot.Data.Get())
            slot.BeginLoading(index, bank);
    }
    if (!entry.Data->LipSyncData.Get())
        entry.Data->BuildLipSync();
    entry.Data->TouchResource();
    return entry.Data->LipSyncData;
}
