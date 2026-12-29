// CSoundPlayer::Play(const unsigned short* fileName, const LHA::CMusicPlayOptions& options) -- under the audio lock: hand the file and the options to the
//   instance manager, which fades the running stream out over FadeOut and starts the new one
// Leaf: ?Play@CSoundPlayer@@UAEXPBGABVCMusicPlayOptions@LHA@@@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C161A0, 212 bytes. Built under /EHsc. Slot 1 of the class table 0x012B2A74.
// Name: slot 1 of LHA::CMusicSystem in the type record of FableWin.pdb and Ego_r.pdb; the class CSoundPlayer is descriptive.
// Naming (kit C_PKTABLES_7, 2026-12-25): the self was ?LoadVolumeData@CMesh_00c161a0@@QAEXPBUCBuffer_00c161a0@@PBUCVolumeSource_00c161a0@@@Z.
#include "libpk/PKCProtectionInstance.h"
#define FABLE_RETAIL_LHA_CMUSICPLAYOPTIONS
#include "libpk/CSoundPlayer.h"
#include "libpk/CInstanceManager.h"
extern PKCCriticalSection g_soundSystemLock;                  // 0x0143BB14

void CSoundPlayer::Play(const unsigned short* fileName, const LHA::CMusicPlayOptions& options)
{
    PKCProtectionInstance lock(&g_soundSystemLock);
    SThemeRequest request;
    request.FadeIn = (float)options.FadeIn;
    request.FileName = fileName;
    request.SeekType = options.SeekType;
    request.SeekOffset = options.SeekOffset;
    request.LoopCount = options.LoopCount;
    request.BalanceGain = options.BalanceGain;
    Instances->Assign((float)options.FadeOut, &request);
}
