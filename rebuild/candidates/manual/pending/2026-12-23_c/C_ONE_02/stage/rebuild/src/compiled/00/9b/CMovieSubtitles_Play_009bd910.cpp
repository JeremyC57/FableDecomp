// CMovieSubtitles::Play(float time, bool display) -- per-frame movie subtitle update: lay the subtitle window out in the bottom of the render target (10% side margins, 300..30 pixels up) in virtual pixels; when the front subtitle's start time is reached format its text into the window and play its "SND_" sample, when its end time is reached drop it; draw the current text centred when asked; count the frame
// Leaf: ?Play@CMovieSubtitles@@QAEXM_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009BD910, 496 bytes, thiscall `ret 8`. PDB ?Play@CMovieSubtitles@@QAEXM_N@Z;
//   single caller 0x00628C56 (the movie player, subtitles at +0x30). Catalog label
//   "CEngineInternalPrimitiveBase_UpdateSubtitleDisplay" is descriptive.
// Sound manager (agentSND2, 2026-11-10): the member PSoundManager is a CASoundManager* of engine/CASoundManager.h -- GetPSoundBank(const
//   CCharString&) 0x009917E0 (FABLE_RETAIL_CASOUNDMANAGER_BANKLOOKUP), slot 9 Get2DEmitter and the emitter's slot 3 PlaySample;
//   engine/CASoundBank.h GetSoundIndexFromSymbol and engine/CSoundInit.h (inline ctor opt-in); was a local CASoundManager /
//   CASoundPlayer / CSoundInit / CASoundBank model.
// Callees: GFGetSystemManager 0x009A4EC0, CDisplayManager::GetRenderTargetDimensions 0x009BEDC0 (hidden C2DExtentsI),
//   GFABoxToVBox 0x009E2020, NGameText::CTextEntry::GetText 0x009C7A40, FormatTextForVWindow 0x009BC9D0, ~CWideString
//   0x0099B510, the sound-bank lookup 0x009917E0 on PSoundManager (ICF-shared with CSymbolMap::FindFirstSymbolWithVal),
//   CCharString copy 0x0099EC30 / operator+ 0x0099F690 ("SND_" 0x01239ED4) / dtor 0x0099EAE0,
//   CASoundBank::GetSoundIndexFromSymbol 0x00A01920, PSoundManager virtual +0x24 then that object's virtual +0x0C
//   (bank, sample, 1, init, 0), list<CSubTitle>::pop_front 0x009BE100, DisplayCenteredText 0x009BCA20.
// Globals: the subtitle font bank pointer 0x013CA7F8; 0.1f 0x0122EE58.
// Layout: CMovieSubtitles / CSubTitle as the landed constructor 0x009BDBA0 (retail STLport list = the sentinel pointer);
//   NGameText::CTextEntry BankName +0x1c / SoundName +0x24 (landed 0x0066BA80); CSoundInit = Ego_r.pdb.
// Shape: GFGetSystemManager() is a named local (retail calls it before pushing the extents' hidden pointer); the screen box
//   is a named C2DBoxF built from two C2DVector temporaries (top-left, bottom-right) -- the 4-float constructor keeps the
//   width on the x87 stack where retail spills it and stores the bottom edge through a float temporary; the font reference
//   is a named local read before GetText(); CSoundInit's inline default constructor assigns in the 0x0041C930 order
//   (PlaybackType last) and GainFaderBits = 8 overrides its zero; size() is the STLport counting walk.
typedef unsigned short wchar_t;

class CCharString {
public:
    void* PStringData;
    CCharString(const CCharString& other);                  // 0x0099EC30
    ~CCharString();                                         // 0x0099EAE0
};
CCharString __fastcall operator+(const char* left, const CCharString& right);   // 0x0099F690
class CWideString {
public:
    void* PStringData;
    ~CWideString();                                         // 0x0099B510
};

class C2DExtentsI { public:
    long Width, Height;
    C2DExtentsI() { }
};
class C2DVector { public:
    float X, Y;
    C2DVector(float x, float y) : X(x), Y(y) { }
};
class C2DBoxF { public:
    float TLX, TLY, BRX, BRY;
    C2DBoxF() { }
    C2DBoxF(const C2DVector& tl, const C2DVector& br) : TLX(tl.X), TLY(tl.Y), BRX(br.X), BRY(br.Y) { }
    C2DBoxF(float tlx, float tly, float brx, float bry) : TLX(tlx), TLY(tly), BRX(brx), BRY(bry) { }
};

class CDisplayManager {
public:
    const C2DExtentsI GetRenderTargetDimensions();          // 0x009BEDC0
};
class CSystemManager {
public:
    unsigned char _pad00[0x60];
    CDisplayManager* PDisplayManager;                       // +0x60
};
CSystemManager* __fastcall GFGetSystemManager();            // 0x009A4EC0
void __fastcall GFABoxToVBox(const C2DBoxF& abox, C2DBoxF& vbox);   // 0x009E2020

class CFontBank;
#define FABLE_RETAIL_CSOUNDINIT_INLINE_CTOR_TYPE_LAST   // same body as the landed CSoundInit::CSoundInit 0x0041C930
#include "engine/CCountedPointer.h"
bool __fastcall FormatTextForVWindow(const C2DBoxF& box, const CFontBank& font, const CWideString& text,
                                     CWideString& outText, C2DBoxF& outBox);   // 0x009BC9D0
void __fastcall DisplayCenteredText(const CFontBank& font, const CWideString& text, const C2DBoxF& box);   // 0x009BCA20

namespace NGameText {
class CTextEntry {
public:
    unsigned char _pad00[0x1c];
    CCharString BankName;                                   // +0x1c
    unsigned char _pad20[0x24 - 0x20];
    CCharString SoundName;                                  // +0x24
    CWideString GetText() const;                            // 0x009C7A40
};
}
template <class T> class CIVCountedPointer {
public:
    T* Data;
    T* operator->() const { return Data; }
};

struct CSubTitle {                                          // 0x1c bytes
    CIVCountedPointer<const NGameText::CTextEntry> TextEntry;   // +0x00
    CWideString FormattedText;                              // +0x04
    CCharString Sound;                                      // +0x08
    long        FrameStart;                                 // +0x0c
    long        FrameEnd;                                   // +0x10
    float       StartTime;                                  // +0x14
    float       EndTime;                                    // +0x18
};

namespace std {
template <class T> struct _List_node {
    _List_node* _M_next;
    _List_node* _M_prev;
    T           _M_data;
};
template <class _Tp> class allocator; template <class T, class _Alloc = allocator<T> > class list {
public:
    _List_node<T>* _M_node;
    unsigned int size() const
    {
        unsigned int n = 0;
        for (_List_node<T>* p = _M_node->_M_next; p != _M_node; p = p->_M_next)
            ++n;
        return n;
    }
    T& front() { return _M_node->_M_next->_M_data; }
    void pop_front();                                       // 0x009BE100
};
}

#define FABLE_RETAIL_CASOUNDBANK_SOUNDINDEX
#define FABLE_RETAIL_CASOUNDMANAGER_BANKLOOKUP
#define FABLE_RETAIL_CSOUNDINIT_INLINE_CTOR
#include "engine/CASoundBank.h"
#include "engine/CSoundInit.h"
#include "engine/CASoundManager.h"
class CDataBank;

class CMovieSubtitles {
public:
    std::list<CSubTitle> SubTitles;                         // +0x00
    const CDataBank*     pTextBank;                         // +0x04
    long                 Fps;                               // +0x08
    CASoundManager*      PSoundManager;                     // +0x0c
    bool                 IsSubtitleTime;                    // +0x10
    CWideString          FormattedText;                     // +0x14
    C2DBoxF              VSubtitleWindow;                   // +0x18
    long                 FrameCounter;                      // +0x28
    void Play(float time, bool display);
protected:
    static CCountedPointer<CFontBank> PFont;                // 0x013CA7F8 (Ego_r / FableWin protected static)
public:
};

// Literal (NF420, 2026-11-25): made-up data symbol(s) replaced by retail's pooled literal (/GF-merged ??_C@) at each use site:
//   g_szSoundPrefix_01239ed4 (table ?g_szSoundPrefix_01239ed4@@3QBDB -> 0x01239ED4) -> "SND_"

void CMovieSubtitles::Play(float time, bool display)
{
    CSystemManager* systemManager = GFGetSystemManager();
    C2DExtentsI dims = systemManager->PDisplayManager->GetRenderTargetDimensions();
    float width = (float)dims.Width;
    float margin = width * 0.1f;
    C2DBoxF screenBox(C2DVector(margin, (float)(dims.Height - 300)), C2DVector(width - margin, (float)(dims.Height - 30)));
    GFABoxToVBox(screenBox, VSubtitleWindow);
    if (SubTitles.size() != 0) {
        CSubTitle& subtitle = SubTitles.front();
        if (!IsSubtitleTime) {
            if (time >= subtitle.StartTime) {
                IsSubtitleTime = true;
                const CFontBank& font = *PFont;
                C2DBoxF box;
                FormatTextForVWindow(VSubtitleWindow, font, subtitle.TextEntry->GetText(), FormattedText, box);
                CASoundBank* bank = PSoundManager->GetPSoundBank(subtitle.TextEntry->BankName);
                long sample = 0;
                if (bank) {
                    CCharString soundName = subtitle.TextEntry->SoundName;
                    sample = bank->GetSoundIndexFromSymbol(soundName);
                    if (sample == 0)
                        sample = bank->GetSoundIndexFromSymbol("SND_" + soundName);
                }
                CSoundInit init;
                init.GainFaderBits = 8;
                PSoundManager->Get2DEmitter().PlaySample(*bank, sample, true, init, false);   // retail passes the (possibly null) bank pointer
            }
        }
        else if (time >= subtitle.EndTime) {
            IsSubtitleTime = false;
            SubTitles.pop_front();
        }
    }
    if (IsSubtitleTime && display)
        DisplayCenteredText(*PFont, FormattedText, VSubtitleWindow);
    ++FrameCounter;
}
// Naming (NF504 item 3a, F503-1): the stand-in global ?g_pSubtitleFont@@3PAVCFontBank@@A respelled onto the datum's PDB name
//   ?PFont@CMovieSubtitles@@1V?$CCountedPointer@VCFontBank@@@@A (0x013CA7F8; NF503 t2 unit 0x01224080 / 0x0122A700 defines it): a
//   protected static member of the local CMovieSubtitles model (R481-6, non-virtual), typed by engine/CCountedPointer.h; `*PFont` is
//   the header's operator* (`*Data`, Data at +0), the same load the stand-in pointer made.
