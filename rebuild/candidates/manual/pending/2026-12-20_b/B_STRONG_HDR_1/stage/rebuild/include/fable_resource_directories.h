#pragma once

#include "fable_string.h"

CWideString FABLE_FASTCALL
FableGetMiscDirectoryA_0041A0A0();
CWideString FABLE_FASTCALL
FableGetMiscDirectoryB_0041A0C0();
CWideString FABLE_FASTCALL
FableGetGraphicsDirectory_0041A100();
CWideString FABLE_FASTCALL
FableGetLanguageDirectoryA_0041A120();
CWideString FABLE_FASTCALL
FableGetShadersDirectory_0041A1E0();
CWideString FABLE_FASTCALL
FableGetCacheDirectory_0041A180();
CWideString FABLE_FASTCALL
FableGetLanguageDirectoryB_0041A330();
CWideString FABLE_FASTCALL
FableGetMyDocumentsDirectory_0041A430();
CWideString FABLE_FASTCALL
FableGetAutoSaveCheckpointDirectory_0041A4C0();

namespace NResourceDirectoryNames
{
    CWideString FABLE_FASTCALL GetMyDocumentsDir();
    CWideString FABLE_FASTCALL GetSaveDir();
#ifdef FABLE_RETAIL_NRESOURCEDIRECTORYNAMES
    // Chunk 734 (row 0x004A5E90): Ego_r.pdb / FableWin.pdb ?GetDebugSaveDir@NResourceDirectoryNames@@YI?AVCWideString@@XZ (landed 0x0041A1A0).
    CWideString FABLE_FASTCALL GetDebugSaveDir();
#endif
#ifdef FABLE_RETAIL_NRESOURCEDIRECTORYNAMES_LEVELDIR
    // Opt-in (chunk 2052, row 0x004A21F0): Ego_r.pdb ?GetLevelDir@NResourceDirectoryNames@@YI?AVCWideString@@XZ, out of line at 0x0041A060.
    CWideString FABLE_FASTCALL GetLevelDir();                            // 0x0041A060
#endif
#ifdef FABLE_RETAIL_NRESOURCEDIRECTORYNAMES_TATTOODIRS
    // Opt-in (row 0x0071D3B0): Ego_r.pdb ?GetTattooUserDir@ / ?GetTattooDataDir@NResourceDirectoryNames@@YI?AVCWideString@@XZ, out of line.
    CWideString FABLE_FASTCALL GetTattooUserDir();                       // 0x0041A650
    CWideString FABLE_FASTCALL GetTattooDataDir();                       // 0x0041A6A0
#endif
#ifdef FABLE_RETAIL_NRESOURCEDIRECTORYNAMES_BONECONFIGDIR
    // NF62 opt-in (2026-11-17, row 0x006C3620 CSkeletalMorphResourceManager::GetMorphTarget): Ego_r.pdb
    // ?GetBoneConfigDir@NResourceDirectoryNames@@YI?AVCWideString@@XZ, out of line at 0x0041A290 (landed; L"Data\\Bones\\").
    CWideString FABLE_FASTCALL GetBoneConfigDir();                       // 0x0041A290
#endif
#ifdef FABLE_RETAIL_NRESOURCEDIRECTORYNAMES_SCOREBOARDIMAGECACHEDIR
    // DEF71 opt-in (2026-12-09, run sbdir; row 0x0055FC90 CTCHeroOnlineScoreboard::GetCachedImage): Ego_r.pdb 0x0042BE10 + FableWin.pdb 0x01913780
    // ?GetScoreboardImageCacheDir@NResourceDirectoryNames@@YI?AVCWideString@@XZ, out of line at 0x0041A5B0 (landed; rows on a row-local CWideString
    // model, 0x0055E850 / 0x0055EA80, declare it themselves).
    CWideString FABLE_FASTCALL GetScoreboardImageCacheDir();             // 0x0041A5B0
#endif
}
