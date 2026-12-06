// CTCVolumeContainmentTrackerDef::Alloc() -- the def factory: new CTCVolumeContainmentTrackerDef (operator new 0x00BFEA1A, 0x30 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CTCVolumeContainmentTrackerDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004D94C8, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CTCVolumeContainmentTrackerDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x0123E0C4
//   (RTTI .?AVCTCVolumeContainmentTrackerDef@@ : CSubDefClassBase); push 0x30 = sizeof(CTCVolumeContainmentTrackerDef) (header assert).
// Shape: `return new CTCVolumeContainmentTrackerDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CTCVolumeContainmentTrackerDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CTCVolumeContainmentTrackerDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CTCVolumeContainmentTrackerDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCVOLUMECONTAINMENTTRACKERDEF_ALLOC
#define FABLE_RETAIL_CTCVOLUMECONTAINMENTTRACKERDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CTCVOLUMECONTAINMENTTRACKERDEF_RTTI_DECLS
#define FABLE_RETAIL_TC_VOLUME_CONTAINMENT_TRACKER_DEF
#include "fable_string.h"
#include "engine/CTCVolumeContainmentTrackerDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CTCVolumeContainmentTrackerDef::Alloc()
{
    return new CTCVolumeContainmentTrackerDef;
}