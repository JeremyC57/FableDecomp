#ifndef FABLE_ENGINE_CXMVPLAYER_H
#define FABLE_ENGINE_CXMVPLAYER_H
// Chunk 2051 (row 0x0042EC7C CNewFrontendGameComponent::Run). Only the two static setters the front end uses: Ego_r.pdb
// ?SetClearColour@CXMVPlayer@@SIXVCRGBColour@@@Z (uncalled inline copy 0x0042DB80: `mov eax,[esp+4] ; mov [13961E0h],eax ; ret 4`)
// and ?SetSkipOnAnyButton@CXMVPlayer@@SIX_N@Z (uncalled copy 0x0042DB90: `mov [13CA7E9h],cl ; ret`; of the three CXMVPlayer static
// bool setters, SetLeftAlignText / SetNoHangulWordWrap are the called copies 0x009BC890 / 0x009BC8A0 fed from the start-up config
// bytes 0x013B861B / 0x013B861C, this one is set only around the front-end movies). The two statics have no PDB data symbol:
// descriptive names.
#include "engine/CRGBColour.h"
#ifdef FABLE_RETAIL_CXMVPLAYER_GETCHARWIDTHW
#include "engine/CCountedPointer.h"
class CFontBank;
#endif
#ifdef FABLE_RETAIL_CXMVPLAYER_CLASS
// Opt-in (rows 0x009BDB00, 0x009BDB40, 0x009BE1B0): the whole class, 0x78 bytes. Class table 0x0129B3BC: its own destructor, then the two functions of the base class.
// Bases, members and the two special members: Ego_r.pdb and FableWin.pdb; the list has STLport's 4 bytes. Needs FABLE_RETAIL_CSUBTITLE_STRUCT and
// FABLE_RETAIL_MOVIE_PARSE_PASS29 (CSubTitle with its members).
#include "engine/Win32Types.h"
#include "engine/CThreadedFileCallback.h"
#include "engine/CCountedPointer.h"
#include "engine/CMovieSubtitles.h"
class CThreadedFile;
class CTexture;
class CXMVPlayer : public CThreadedFileCallback {
public:
    CXMVPlayer(bool allow_skipping, unsigned long flags);                    // 0x009BDB00
    virtual ~CXMVPlayer();                                                   // 0x009BDB40
#else
class CXMVPlayer {
public:
#endif
    static void __fastcall SetClearColour(CRGBColour colour) { ClearColour = colour; }
    static void __fastcall SetSkipOnAnyButton(bool skip) { SkipOnAnyButton = skip; }
#ifdef FABLE_RETAIL_CXMVPLAYER_TEXTLAYOUT_SETTERS
    // b24c4 opt-in (row 0x00402510 GFMain): Ego_r.pdb ?SetLeftAlignText@CXMVPlayer@@SIX_N@Z /
    // ?SetNoHangulWordWrap@CXMVPlayer@@SIX_N@Z, out of line in retail (0x009BC890 / 0x009BC8A0). Declarations only.
    static void __fastcall SetLeftAlignText(bool left_align);          // 0x009BC890
    static void __fastcall SetNoHangulWordWrap(bool no_wrap);          // 0x009BC8A0
#endif
private:
    static CRGBColour ClearColour;                                           // 0x013961E0 (descriptive)
    static bool SkipOnAnyButton;                                             // 0x013CA7E9 (descriptive)
#ifdef FABLE_RETAIL_CXMVPLAYER_GETCHARWIDTHW
    // Opt-in (w23 e15, row 0x009BCE70): Ego_r.pdb ?GetCharWidthW@CXMVPlayer@@SII_W@Z (public static __fastcall; retail VC7.1 wide char =
    // unsigned short -> SIIG) and Ego_d.pdb's private static CCountedPointer<CFontBank> PlayerFont (LF_STMEMBER; `dynamic initializer
    // for 'CXMVPlayer::PlayerFont'`), 0x013CA7F0 (read only by 0x009BCE70 and its atexit destructor 0x0122A6C0 (initializer 0x01224070)). Needs engine/CCountedPointer.h.
public:
    static unsigned int __fastcall GetCharWidthW(unsigned short c);                 // 0x009BCE70
private:
    static CCountedPointer<CFontBank> PlayerFont;                            // 0x013CA7F0
#endif
#ifdef FABLE_RETAIL_CXMVPLAYER_CLASS
    _RTL_CRITICAL_SECTION          CriticalSection;                          // +0x04
    void*                          ReadCompletionEvent;                      // +0x1c
    char*                          InputBuffer;                              // +0x20
    char*                          PlaybackBuffer;                           // +0x24
    bool                           NewInputReady;                            // +0x28
    bool                           ReadyToRead;                              // +0x29
    long                           BufferSize;                               // +0x2c
    long                           MaxPacketSize;                            // +0x30
    long                           CurrentPacketSize;                        // +0x34
    long                           NextPacketPosition;                       // +0x38
    long                           InputBufferLength;                        // +0x3c
    long                           PlaybackBufferLength;                     // +0x40
    CCountedPointer<CThreadedFile> PThreadedFile;                            // +0x44
    long                           FilePosition;                             // +0x4c
    bool                           AllowSkipping;                            // +0x50
    long                           LocalXMVPlayerRefCount;                   // +0x54
    std::list<CSubTitle>           SubTitles;                                // +0x58
    CTexture*                      ExternalWorkingTextureDraw;               // +0x5c
    CTexture*                      ExternalWorkingTextureShow;               // +0x60
    unsigned long                  MyFps;                                    // +0x64
    const NGameText::CDataBank*    pTextBank;                                // +0x68
    double                         TimeSinceMovieStarted;                    // +0x70
#endif
};
#ifdef FABLE_RETAIL_CXMVPLAYER_CLASS
FABLE_STATIC_ASSERT(sizeof(CXMVPlayer) == 0x78);
#endif
#endif
