#ifndef FABLE_LIBPK_CINSTANCEMANAGER_H
#define FABLE_LIBPK_CINSTANCEMANAGER_H
// libpk's CInstanceManager, the two streams that the music system fades between; the class name comes from its trace strings (".\CInstanceManager.cpp",
// ".\CInstance.cpp"). SThemeRequest is what CSoundPlayer::Play 0x00C161A0 hands over: the file name and the members of LHA::CMusicPlayOptions in the order
// SeekType, SeekOffset, LoopCount, BalanceGain, after the fade-in time. The member names of the options are those of FableWin.pdb and Ego_r.pdb; the class
// and method names of libpk are descriptive (it has no PDB and no RTTI).
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#define FABLE_RETAIL_PKCAUTODELETEARRAY_CTOR_DECL
#include "libpk/PKCWideString.h"
#include "libpk/CInstance.h"
class PKCFileManager;
struct SThemeRequest {                               // 0x1C bytes
    float         FadeIn;                            // +0x00
    PKCWideString FileName;                          // +0x04
    unsigned int  SeekType;                          // +0x0C
    float         SeekOffset;                        // +0x10
    int           LoopCount;                         // +0x14
    float         BalanceGain;                       // +0x18
    SThemeRequest();                                 // 0x00C2D1A0; the implicit destructor is 0x00C162A0
};
struct CInstanceManager {                            // 0x340 bytes
    CInstanceManager(PKCFileManager* files, const PKCBufferedReaderParams& segment, unsigned long frames, unsigned long frameSamples,
                     unsigned long primeFrames, float gain);              // 0x00C2D2F0
    ~CInstanceManager();                                                  // 0x00C2D3B0
    void SetScale(float scale);                                           // 0x00C2D1E0
    void FadeOutAll(float time);                                          // 0x00C2D210
    void Assign(float fadeTime, const SThemeRequest* request);            // 0x00C2D5E0
#ifdef FABLE_RETAIL_CINSTANCEMANAGER_STATE           // opt-in, declarations only
    bool StartIdleInstances();                                            // 0x00C2D160: starts the idle instances; true when both have finished
    void StopAll();                                                       // 0x00C2D2D0
#endif
#ifdef FABLE_RETAIL_CINSTANCEMANAGER_INSTANCES       // opt-in, declarations only: how the manager picks and starts an instance
    void UseInstance(unsigned int index, const SThemeRequest* request);   // 0x00C2D260
    CInstance* GetCurrentInstance();                                      // 0x00C2D2B0
    int GetCurrentInfo(long* position, long* loopCount, long* length);    // 0x00C2D420
    void Update();                                                        // 0x00C2D490
    CInstance* FindQuietestInstance();                                    // 0x00C2D520
#endif
    PKCBufferedReaderParams m_segment;               // +0x000
    unsigned long          m_frames;                 // +0x00C
    unsigned long          m_frameSamples;           // +0x010
    unsigned long          m_primeFrames;            // +0x014
    CInstance              m_instances[2];           // +0x018
    long                   m_current;                // +0x318
    PKCFileManager*        m_pFiles;                 // +0x31C
    SThemeRequest          m_pending;                // +0x320
    bool                   m_bPending;               // +0x33C
};
#endif
