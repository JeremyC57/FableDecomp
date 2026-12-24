// C3DAnimationInfo::BeginLoading(bool) const -- if the animation data is not loaded, create it and start an asynchronous read of the whole bank entry, then register it as a bank resource
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A26730, 247 bytes (`ret 4`; the bool is unused in this build).
// Signature: Ego_r.pdb `QBEX_N` (const, bool), as declared by the landed caller 0x00693030.
// Callees: CBankFile::GetEntryDataSize(ulong) 0x009CC240, CBankFileAsync::GetAsyncEntry(ulong) 0x009D58D0
// (CCountedPointer<CBankFileAsyncEntry> by hidden pointer; catalog "CEngineWorldMap::CreateNewBankMap"),
// operator new 0x00BFEA1A (0x3C bytes), C3DAnimationInfo::CAnimationData::CAnimationData(const C3DAnimationInfo*)
// 0x00A2D5F0 (the landed ctor calls its argument `size`: it is this owner pointer), the counted data's virtual
// destroy (slot 1), CBankFileAsyncEntry::BeginReadDataAutoAlloc(ulong, ulong, EThreadedFilePriority) 0x009D6100,
// CCountedPointer<CBankFileAsyncData>::operator= 0x009A4440, CResource::SetResourceSize(ulong) 0x009FBF20,
// CResourceBank::AddToLoadingQueue(CResource&) 0x009FC3D0, operator delete 0x00BFE9BC; read priority global 0x01397244.
// Shape: as the landed NParticleEngine::CEmitterData::BeginLoading 0x00AF1360: the entry is a counted-pointer local,
// the read result an unnamed temporary assigned through the out-of-line operator= and released (long form) right
// after; the CIVCountedPointer assignment from `new` is the inline Reset (dead zero store kept) then the store.
// Bank and entry index (an unnamed base subobject in the PDB, +4/+8) are read through inline const accessors, which puts
// the bank load after the hidden-return push of GetAsyncEntry and the size straight into ebx.
// Layout: Ego_r.pdb C3DAnimationInfo: bank +4, entry index +8, Data +0x0C (CIVCountedPointer<CAnimationData>);
// CAnimationData = CResource (intrusive count +4) .. FileData +0x30; the bank's resource bank is at +0x268.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/005b9641/respell/00a26730 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?BeginLoading@C3DAnimationInfo@@QBEX_N@Z
// Flags: /O2 /Oy /W3
// 00A26730, 249 bytes. The request uses the animation bank's own queue.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DANIMATIONINFO_BUILD
#define FABLE_RETAIL_C3DANIMATIONINFO
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CMESHDATABANK
#define FABLE_RETAIL_CMESHDATABANK_CTOR
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_CBANKFILE_ENTRYDATASIZE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_INNER
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CRESOURCE_RESOURCELIST
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE_SETRESOURCESIZE
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CBANKFILEASYNC_GETASYNCENTRY
#define FABLE_RETAIL_CBANKFILEASYNCENTRY_WATER
#include "engine/C3DAnimationInfo.h"
#include "engine/CBankFileAsyncEntry.h"

extern long AnimationLoadingPriority;   // 0x01397244 ?AnimationLoadingPriority@@3JA (Ego_r.pdb / FableWin.pdb / Ego_d names; a long)

void C3DAnimationInfo::BeginLoading(bool wait) const
{
    if (!Data.IsNull())
        return;

    unsigned long size = GetBank()->GetEntryDataSize(GetIndex());
    CCountedPointer<CBankFileAsyncEntry> entry = GetBank()->GetAsyncEntry(GetIndex());
    Data.Reset(new CAnimationData(this));
    Data->FileData = entry->BeginReadDataAutoAlloc(0, size, static_cast<EThreadedFilePriority>(AnimationLoadingPriority));
    Data->SetResourceSize(size);
    GetBank()->GetAnimationResourceBank().AddToLoadingQueue(*Data);
}
