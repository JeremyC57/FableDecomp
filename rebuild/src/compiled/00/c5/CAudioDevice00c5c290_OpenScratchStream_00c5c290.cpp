// CAudioDevice_00c5c290::OpenScratchStream() -- runs the software voice base InitPlay, opens the embedded stream object at +0x1f0 on
// the 16-byte-aligned global scratch buffer (0x80 bytes, mode 2, the device's format word at +0x5c, no callbacks)
// and makes it the active stream (+0xd8).
// Leaf: ?OpenScratchStream@CAudioDevice_00c5c290@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5C290, length 55 bytes.
// Callees: CSalSwBaseVoice::InitPlay 0x00C5A2A0 (on `this`, no arguments; the manifest's "CMap::Update" label is
//          propagated), CAudioStream_00c5c290::Open 0x00C5CE00 (__fastcall on the member at +0x1f0, six arguments; the
//          manifest's nine-argument CReactionMatch constructor label is propagated garbage).
// The aligned buffer address is `(g_scratch + 15) & ~15`: VC7.1 folds the +15 into the relocation addend
// (`mov ecx, offset g_scratch+0Fh ; and ecx,0FFFFFFF0h`); the global lives at 0x0143BFA8. The chunk's
// CArenaRoundDef::Copy label does not fit (no def base, a 0x1f0+ byte audio object in the 0x00C5xxxx audio module).
// Binder port (NFB22 flipb, SalSw wave step 03, R-NFB2-2 / R-NFB4-2): the first callee 0x00C5A2A0 is spelt with its GameCODA SDK 2.10 self
// ?InitPlay@CSalSwBaseVoice@@MAEXXZ (engine/CSalSwBaseVoice.h; was a row-local stand-in method). The member is protected and virtual, so
// the call names it through a row-local derived view whose using-declaration makes it accessible; the qualified name keeps the call
// direct, as retail's `call 0x00C5A2A0`. The self and the other callee / global keep their landed stand-in spellings until their own
// cut lands (this function is slot 17 of the stream voice vtable 0x012B5D70, i.e. the stream voice's own InitPlay).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#include "engine/CSalSwBaseVoice.h"
struct CSalSwBaseVoiceInitPlayView : CSalSwBaseVoice {  // row-local access to the protected base call (declares no function)
    using CSalSwBaseVoice::InitPlay;
};

extern unsigned char g_audioScratch[];                   // 0x0143BFA8

struct CAudioStream_00c5c290 {
    unsigned char _body[0x20];
    void Open(unsigned char* buffer, unsigned long bufferSize, long mode, unsigned long format,
              void* callback, void* callbackContext);    // 0x00C5CE00
};

struct CAudioDevice_00c5c290 {
    unsigned char _pad0[0x5c];
    unsigned long Format;                                // +0x5c
    unsigned char _pad1[0x78];
    CAudioStream_00c5c290* ActiveStream;                 // +0xd8
    unsigned char _pad2[0x114];
    CAudioStream_00c5c290 ScratchStream;                 // +0x1f0
    void OpenScratchStream();
};

void CAudioDevice_00c5c290::OpenScratchStream()
{
    reinterpret_cast<CSalSwBaseVoiceInitPlayView*>(this)->CSalSwBaseVoiceInitPlayView::InitPlay();
    ScratchStream.Open((unsigned char*)(((unsigned long)g_audioScratch + 15) & ~15u), 0x80, 2, Format, 0, 0);
    ActiveStream = &ScratchStream;
}