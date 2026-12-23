// CLipSyncDataBank::CLipSyncDataBank() -- CBankFileAsync base, empty Entries, null resource bank / phoneme bank, SkipUpdate false, SetNonCached(false), then ResourceBank takes a new CResourceBank
// Leaf: ??0CLipSyncDataBank@@QAE@XZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe 0x00A42B80, 118 bytes (plain `ret`). Vtable 0x0129D3D4 = CLipSyncDataBank (rtti-vtables); only
// caller 0x00991B17.
// Label correction: the catalog "CTCSkeletalMorph::CTCSkeletalMorph" is propagated; the vtable store names the class
// (audio/lip-sync layer: record for the later replacement work).
// Callees: CBankFileAsync::CBankFileAsync() @ 0x009D5F80, CBankFileAsync::SetNonCached(bool) @ 0x009D5230 (empty `ret 4`, called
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
#include "engine/CResourceBank.h"

CLipSyncDataBank::CLipSyncDataBank()
    : SkipUpdate(false)
    , PhonemeBank(0)
{
    SetNonCached(false);
    ResourceBank.Reset(new CResourceBank);
}