// CSubtitleRenderer::SetAsInCutscene(bool inCutscene) -- enter or leave cutscene subtitles: entering starts the skip-prompt fade and resets both button captions to their defaults, leaving notifies the game, closes the skip prompt, clears the text and drops every queued text
#pragma optimize("y", off)
#pragma optimize("s", on)
// Retail: Fable.exe (TLC, VC7.1) @ 0x0049319C, 227 bytes, `ret 4`. Ego_r.pdb `?SetAsInCutscene@CSubtitleRenderer@@QAEX_N@Z`.
// Leaf: ?SetAsInCutscene@CSubtitleRenderer@@QAEX_N@Z
// NF553 (2026-11-30; F552-7 binder respell, R522-7 rename inside the row-local model): the CFadeInFadeOutBase model's 0x00434840 call is
//   CFadeInFadeOutBase::Open, the landed self ?Open@CFadeInFadeOutBase@@QAEXMMVCRGBColour@@@Z (Ego_r.pdb / FableWin.pdb; the table binds it
//   from 0x00787C35); was the stand-in Start, which no table line binds. Bytes unchanged.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Callees: PeekGuiDef @ 0x00438570 (`__fastcall`), CFadeInFadeOutBase::Open(float, float, CRGBColour) @ 0x00434840 (landed name),
//   CCharString::CCharString(const char*, long) @ 0x0099EBF0 ("" @ 0x0122D70E), ~CCharString @ 0x0099EAE0,
//   CSubtitleRenderer::SetButton1OverrideText @ 0x0048F7C0 / SetButton2OverrideText @ 0x0048F881, CSubtitleRenderer::Clear(bool)
//   @ 0x00492BAB, deque<CSubtitleRenderer::CSetTextInfo>::pop_front @ 0x00493CF5 (through the inline STLport queue::pop;
//   sweep2 1g: was a flat CSetTextInfoQueue::pop binding), virtual slot 45 (+0xB4) of the
//   main game component's +0x24 -> +0x38 object.
// Globals: (&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get()) @ 0x013B8790 (its +0x2BC flag follows !inCutscene), CMainGameComponent::Get() @ 0x013B86A0.
// Shape: frame-pointer size TU (as the landed CSubtitleRenderer rows): one zero register (bl) for the flag stores and tests,
//   the InCutscene member addressed once (`lea eax`) and re-read after the global store; the GUI def is a named local fetched
//   before the skip fade's by-value colour (user ctor R,G,B,A in its argument slot), 0.0f and the def's float; each "" caption
//   is an implicit-conversion temporary in the dead argument slot (re-addressed with `lea` after its ctor); the CRGBColour needs a user copy ctor for the in-slot build; the queue is emptied with a rotated `while (!empty()) pop();`.
// Retail layout (the landed CSubtitleRenderer rows, PDB - 8 for the flags): TextInfoQueue +0x34 (40-byte STLport deque:
//   start cursor +0x34, finish cursor +0x44), InCutscene +0xDE, CutsceneSkipped +0xDF, SkipCutsceneTimer +0xE8 (its Closing/Opening
//   bytes +0xF4 / +0xF5 set by an inline close: Opening = false, Closing = true). CPlayerGuiDef retail +0x2C4 = TextBoxCutsceneSecondsBeforeSkip (PDB +0x2D8).
class CRGBColour { public:
    unsigned char B, G, R, A;
    CRGBColour(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
    {
        R = r;
        G = g;
        B = b;
        A = a;
    }
    CRGBColour(const CRGBColour& other) : B(other.B), G(other.G), R(other.R), A(other.A) {}
};
class CPlayerGuiDef { public:
    unsigned char _pad[0x2c4];
    float         TextBoxCutsceneSecondsBeforeSkip;   // +0x2c4 (retail)
};
class CFadeInFadeOutBase { public:                            // landed layout (0x00644526)
    bool       Active;                                  // +0x00
    float      FadeInTime;                              // +0x04
    float      FadeOutTime;                             // +0x08
    bool       Closing;                                 // +0x0c
    bool       Opening;                                 // +0x0d
    float      OpenTimer;                               // +0x10
    float      CloseTimer;                              // +0x14
    CRGBColour ToColour;                                // +0x18
    void Open(float fadeInTime, float fadeOutTime, CRGBColour toColour);    // 0x00434840 (NF553: the landed self ?Open@CFadeInFadeOutBase@@QAEXMMVCRGBColour@@@Z; was Start)
    void BeginClose() { Opening = false; Closing = true; }   // inline: fade back out
};
class CCharString {
public:
    void* PStringData;
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
};
#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui { public:
    static const CPlayerGuiDef& __fastcall PeekGuiDef();          // 0x00438570
    unsigned char _pad[0x2bc];
    bool          NotInCutscene;                        // +0x2bc
};
struct CCutsceneListener {
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005();
    virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017();
    virtual void v018(); virtual void v019(); virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034(); virtual void v035();
    virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039(); virtual void v040(); virtual void v041();
    virtual void v042(); virtual void v043(); virtual void v044();
    virtual void OnCutsceneEnded();                     // slot 45 (+0xb4)
};
struct CMainGameSubsystem {
    unsigned char      _pad[0x38];
    CCutsceneListener* Listener;                        // +0x38
};
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char       _pad[0x24];
    CMainGameSubsystem* Subsystem;                      // +0x24
};

namespace std {                                         // STLport 4.6 queue over deque (40-byte retail deque)
template <class _Tp> class allocator {
};
template <class _Tp> struct _Deque_iterator {
    _Tp*  _M_cur;                                       // +0x00
    _Tp*  _M_first;                                     // +0x04
    _Tp*  _M_last;                                      // +0x08
    _Tp** _M_node;                                      // +0x0c
};
template <class _Tp, class _Alloc = allocator<_Tp> > class deque {
public:
    _Deque_iterator<_Tp> _M_start;                      // +0x00
    _Deque_iterator<_Tp> _M_finish;                     // +0x10
    _Tp**                _M_map;                        // +0x20
    unsigned int         _M_map_size;                   // +0x24
    bool empty() const { return _M_finish._M_cur == _M_start._M_cur; }
    void pop_front();                                   // 0x00493CF5
};
template <class _Tp, class _Sequence = deque<_Tp> > class queue {
public:
    _Sequence c;
    bool empty() const { return c.empty(); }
    void pop() { c.pop_front(); }
};
}

class CSubtitleRenderer {
public:
    class CSetTextInfo;                                 // Ego_r.pdb, 28 bytes (only pointers to it here)
    void*              __vftable;                       // +0x00
    unsigned char      _pad04[0x34 - 0x04];
    std::queue<CSetTextInfo> TextInfoQueue;             // +0x34
    unsigned char      _pad5c[0xde - 0x5c];
    bool               InCutscene;                      // +0xde
    bool               CutsceneSkipped;                 // +0xdf
    unsigned char      _padE0[0xe8 - 0xe0];
    CFadeInFadeOutBase SkipCutsceneTimer;               // +0xe8 (Closing +0xf4, Opening +0xf5)
    void SetButton1OverrideText(const CCharString& text);   // 0x0048F7C0
    void SetButton2OverrideText(const CCharString& text);   // 0x0048F881
    void Clear(bool flag);                              // 0x00492BAB
    void SetAsInCutscene(bool inCutscene);
};

void CSubtitleRenderer::SetAsInCutscene(bool inCutscene)
{
    InCutscene = inCutscene;
    CutsceneSkipped = false;
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().NotInCutscene = !inCutscene;
    if (InCutscene) {
        const CPlayerGuiDef* gui = &CPlayerGui::PeekGuiDef();
        SkipCutsceneTimer.Open(gui->TextBoxCutsceneSecondsBeforeSkip, 0.0f, CRGBColour(0, 0, 0, 255));
        SetButton1OverrideText("");
        SetButton2OverrideText("");
    } else {
        CMainGameComponent::Get()->Subsystem->Listener->OnCutsceneEnded();
        SkipCutsceneTimer.BeginClose();
        Clear(false);
        while (!TextInfoQueue.empty())
            TextInfoQueue.pop();
    }
}