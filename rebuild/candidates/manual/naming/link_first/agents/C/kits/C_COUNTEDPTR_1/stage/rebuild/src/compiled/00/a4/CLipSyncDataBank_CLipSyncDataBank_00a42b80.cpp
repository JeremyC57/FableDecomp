// CLipSyncDataBank::CLipSyncDataBank() -- CBankFile base, empty Entries, null resource bank / phoneme bank, SkipUpdate false, clear the static-map flag, then ResourceBank takes a new CResourceBank
// Leaf: ??0CLipSyncDataBank@@QAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe 0x00A42B80, 118 bytes (plain `ret`). Vtable 0x0129D3D4 = CLipSyncDataBank (rtti-vtables); only
// caller 0x00991B17.
// Label correction: the catalog "CTCSkeletalMorph::CTCSkeletalMorph" is propagated; the vtable store names the class
// (audio/lip-sync layer: record for the later replacement work).
// Callees: CBankFile::CBankFile() @ 0x009D5F80, CBankFile::SetIsStaticMap(bool) @ 0x009D5230 (empty `ret 4`, called
// with false; as the landed CStaticMapBankFile ctor 0x00B3ECC0), operator new @ 0x00BFEA1A (0x7C bytes),
// CResourceBank::CResourceBank() @ 0x009FC5F0, CCountedPointer<CResourceBank>::Reset(CResourceBank*) @ 0x00992170
// (manifest "CCountedPointer<CIPhysicsFacesSegmentBase const>::Reset", byte twin).
// Layout: retail CBankFile is 0x164 bytes (PDB 0x174, as the landed CParticleDataBank ctor 0x00AF1670); retail
// CLipSyncDataBank is 0x180: Entries (CArray<CLipSyncDataBankEntry>, 12 bytes) +0x164, ResourceBank
// (CCountedPointer<CResourceBank>) +0x170, SkipUpdate +0x178, PhonemeBank (CPhonemeDataBank*) +0x17C. The PDB's
// CCountedPointer<CSpeechAnalyser> SpeechAnalyser (PDB +0x1F0) is absent from the retail object.
// Shape: one shared zero register (ebx); the setter's false is that register; the new-expression's null test feeds Reset.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY   // the deleter is the landed row (CResourceBank 0x00991E00): only declared here
#include <stddef.h>
void* __cdecl operator new(size_t size);            // 0x00BFEA1A
namespace N_009d5f80 { struct CBankFile {
    virtual void v00();
    unsigned char _bankFile[0x160];                 // +0x004
    CBankFile();                                    // 0x009D5F80
    void SetIsStaticMap(bool isStaticMap);          // 0x009D5230 (empty body: `ret 4`)
}; } using N_009d5f80::CBankFile;
class CResourceBank { public:
    unsigned char _bank[0x7c];
    CResourceBank();                                // 0x009FC5F0
};
template <class T> struct _STLP_alloc_proxy {
    T* _M_data;
    _STLP_alloc_proxy(T* p) : _M_data(p) { }
};
template <class T> class CArray { public:                  // retail 12 bytes: STLport _Vector_base layout
    T* _M_start;
    T* _M_finish;
    _STLP_alloc_proxy<T> _M_end_of_storage;
    CArray() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
};
#include "engine/CCountedPointer.h"
class CLipSyncDataBankEntry;
class CPhonemeDataBank;
class CLipSyncDataBank : public CBankFile { public:               // vtable 0x0129D3D4
    CArray<CLipSyncDataBankEntry>  Entries;         // +0x164
    CCountedPointer<CResourceBank> ResourceBank;    // +0x170
    bool                           SkipUpdate;      // +0x178
    CPhonemeDataBank*              PhonemeBank;     // +0x17c
    virtual void v00();
    CLipSyncDataBank();
};

CLipSyncDataBank::CLipSyncDataBank()
    : SkipUpdate(false)
    , PhonemeBank(0)
{
    SetIsStaticMap(false);
    ResourceBank.Reset(new CResourceBank);
}