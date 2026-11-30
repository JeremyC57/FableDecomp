// CLipSyncDataBank::GetLipSyncData(long index) -- make sure entry `index` is decoded (start loading it when the bank holds it, build it), touch it in its resource list and return its counted data pointer
// Name (NF143, q4942 / q4943): ListRemove 0x009FBFB0 / ListInsert 0x009FBF90 are private CResource members in Ego_r.pdb / FableWin.pdb
//   (?ListRemove@CResource@@AAEXXZ / ?ListInsert@CResource@@AAEXPAV1@0@Z); the row's local CResource declares them private and the
//   touch (FableWin.pdb's inline CResource::TouchResource body) is a public inline CResource member, the 0x00A262B0 form (was public
//   QAE declarations and a Touch on the derived class).
// Leaf: ?GetLipSyncData@CLipSyncDataBank@@QBE?AV?$CCountedPointer@VCLipSyncSampleData@@@@K@Z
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
class CResourceList;

class CResource { public:
    virtual void v00();
    unsigned long IVRefCount;                  // +4
    CResourceList* ResourceList;           // +8
    CResource* PrevResource;               // +0xc
    CResource* NextResource;               // +0x10
    unsigned long ResourceSize;            // +0x14
    unsigned long LastUsedFrame;           // +0x18
private:
    void ListRemove();                     // 0x009FBFB0
    void ListInsert(CResource* prev, CResource* next);   // 0x009FBF90
public:
    void Touch();
    void AddToResourceList();              // 0x009FC440
};

class CResourceList { public:
    long m_pad0;                           // +0
    CResource Head;                        // +4
    unsigned long ResourceCount;           // +0x20
    long AllocatedMemory;                  // +0x24
    long MaximumMemory;                    // +0x28
    unsigned long CurrentFrame;            // +0x2c
};
inline void CResource::Touch()
{
    if (ResourceList && LastUsedFrame != ResourceList->CurrentFrame) {
        ListRemove();
        ListInsert(ResourceList->Head.PrevResource, &ResourceList->Head);
        LastUsedFrame = ResourceList->CurrentFrame;
    }
}

#include "engine/CCountedPointer.h"


class CLipSyncSampleData;
class CLipSyncDataBank;

struct CLipSyncEntryData : CResource {
    CCountedPointer<CLipSyncSampleData> LipSync;       // +0x1c
    void BuildLipSync();                               // 0x00A42EA0
};

// agentNF20 (2026-11-11): BeginLoading is Ego_r.pdb / FableWin.pdb ?BeginLoading@CLipSyncDataBankEntry@@AAEXKAAVCLipSyncDataBank@@@Z
//   (private: the bank is the friend that calls it; unsigned long index, the bank by reference).
class CLipSyncDataBankEntry { public:
    CLipSyncEntryData* Data;               // +0 CIVCountedPointer<CData>
    float Duration;                        // +4
private:
    friend class CLipSyncDataBank;
    void BeginLoading(unsigned long index, CLipSyncDataBank& bank);   // 0x00A42980
};

#include "engine/CArray.h"

class CLipSyncDataBank { public:
    virtual void v00();
    unsigned char _body[0x160];            // +0x004 .. +0x163 (CBankFile base and bank state)
    CArray<CLipSyncDataBankEntry> Entries; // +0x164
    bool EntryExists(long index);          // 0x009CC190 (CBankFile)
    CCountedPointer<CLipSyncSampleData> GetLipSyncData(unsigned long index) const;
};

CCountedPointer<CLipSyncSampleData> CLipSyncDataBank::GetLipSyncData(unsigned long index) const
{
    CLipSyncDataBank& bank = const_cast<CLipSyncDataBank&>(*this);
    CLipSyncDataBankEntry* entry = &bank.Entries[index];
    if (bank.EntryExists(index)) {
        CLipSyncDataBankEntry& slot = bank.Entries[index];
        if (slot.Data == 0)
            slot.BeginLoading(index, bank);
    }
    if (entry->Data->LipSync.Data == 0)
        entry->Data->BuildLipSync();
    entry->Data->Touch();
    return entry->Data->LipSync;
}