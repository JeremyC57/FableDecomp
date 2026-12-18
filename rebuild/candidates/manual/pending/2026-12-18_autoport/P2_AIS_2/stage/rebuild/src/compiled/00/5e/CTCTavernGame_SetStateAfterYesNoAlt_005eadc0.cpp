// Leaf: ?SetStateAfterYesNoAlt@CTCTavernGame@@IAEXVCWideString@@0W4ETavernGameStates@1@0101@Z
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Flags: /GS
// Grade: RELOCATION_MATCH 354/354 on the real span 0x005EADC0..0x005EAF1F (ret 1Ch), /GS
// CTCTavernGame::SetStateAfterYesNoAlt(CWideString title, CWideString text, ETavernGameStates yesState, CWideString noText,
//   ETavernGameStates noState, CWideString altText, ETavernGameStates altState) -- show a three-way (yes / no / alternative)
//   prompt and remember the three follow-up states
// Retail: Fable.exe @ 0x005EADC0, 354 bytes, `ret 1Ch` at 0x005EAF1F, /GS (cookie 0x0139C8A8, __security_check_cookie
//   0x00BFE9F9). Name and signature: Ego_r.pdb `?SetStateAfterYesNoAlt@CTCTavernGame@@IAEXVCWideString@@0W4ETavernGameStates@1@0101@Z`.
// Catalog row: only the first 22 bytes (the /GS prologue up to `cmp al,bl`); the landed source was an asm_bake of those bytes.
// Body: the three-option sibling of SetStateAfterYesNo 0x005EAF30 (the model): skip flag 0x013BAE1C -> clear it and run
//   own slot 30 (+0x78); else the selection-change sound, the subtitle renderer's five-string SetText overload 0x00492973
//   (title, "", text, noText, altText, 0x84, 0.0f, false, true), the type-9 game event with a false payload, then
//   YesState / NoState / AltState (+0xA8 / +0xAC / +0xB0) take the three state arguments and the game state moves to
//   0x2E keeping the previous one; a skip raised meanwhile takes the skip path. The four by-value CWideStrings are
//   destroyed on return. Parameter names noText / altText are descriptive (the PDB keeps only types).
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);           // 0x0099EBF0
    ~CCharString();                                            // 0x0099EAE0
};
class CWideString { public:
    void* PStringData;
    CWideString(const unsigned short* text);                   // 0x0099B6B0
    CWideString(const CWideString& other);
    ~CWideString();                                            // 0x0099B510
};
class CFontBank;
class CSubtitleRenderer { public:
    void SetText(const CFontBank& font, const CWideString& title, const CWideString& speaker, const CWideString& text,
                 const CWideString& altText, unsigned long flags, float time, bool b0, bool b1);   // 0x00492F69
    void SetText(const CFontBank& font, const CWideString& title, const CWideString& speaker, const CWideString& text,
                 const CWideString& altText, const CWideString& altText2, unsigned long flags, float time, bool b0,
                 bool b1);                                     // 0x00492973
};
struct CGameEventData {
    unsigned char Bytes[0x24];
};
// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x009F1760 ?AddData@CGameEvent@@QAEXJPBX@Z (was ?Copy@CGameEventData@@QAEXJPBX@Z)
class CGameEvent { public:
    long           Type;                                       // +0x00
    unsigned char  Flag;                                       // +0x04
    unsigned char  _pad05[0x20];
    unsigned char  B25, B26, B27;                              // +0x25..+0x27
    CGameEvent(long type) : Type(type), Flag(0xff), B25(0), B26(1), B27(0) { }
    template <class T> void SetData(T value) { reinterpret_cast<CGameEvent*>(((CGameEventData*)this))->AddData(sizeof(T), &value); }
 public: void AddData(long, void const*); };
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    unsigned char _pad[0x1614c];
    CFontBank*    PFont;                                       // +0x1614c
    void AddGameEvent(const CGameEvent& event);                      // 0x0041649C (NF166 q11995: Ego_r.pdb / FableWin.pdb by const reference)
};
struct CSubtitleOwner { unsigned char _pad[0x18]; CSubtitleRenderer Renderer; };
extern CSubtitleOwner* g_pSubtitleOwner;                       // 0x013B8790
// Naming (kit P2_AIS_2, 2026-12-18): 0x013BAE1C binds ?QuitTavernGame@CTCAIScratchpad@@2_NA (was the descriptive g_bTavernSkipYesNo): Ego_d.pdb data symbol (one PDB name set,
//   owner 2026-11-30; the CGameScriptInterface Set/Get accessors 0x0088FB00 / 0x0088FB10 write and read it); engine/CTCAIScratchpad.h declares
//   the static member under FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS.
#define CWideString CWideStringHdr   // the row keeps its own model below
#define CCharString CCharStringHdr
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS
#include "engine/ETCInterfaceType.h"
#include "engine/CTCAIScratchpad.h"
#undef CWideString
#undef CCharString
// Naming (N3 S1_SIG3): Ego_r + FableWin ?SetStateAfterYesNoAlt@CTCTavernGame@@IAEX...W4ETavernGameStates@1@...: protected, the enum nested.
class CTCTavernGame {
public:
    enum ETavernGameStates { TAVERN_STATE_YES_NO = 0x2d, TAVERN_STATE_YES_NO_ALT = 0x2e };
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004(); virtual void v005();
    virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009(); virtual void v010(); virtual void v011();
    virtual void v012(); virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016(); virtual void v017();
    virtual void v018(); virtual void v019(); virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023();
    virtual void v024(); virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void OnYesNoSkipped();                             // slot 30 (+0x78) (name descriptive)
protected:
    // NF159 (q4273): Ego_r.pdb / FableWin.pdb ?PlaySoundW@CTCTavernGame@@IAEKABVCCharString@@@Z (protected, returns the
    //   sound handle; <windows.h> renamed the source's PlaySound); was a public PlaySound.
    unsigned long PlaySoundW(const CCharString& name);                   // 0x005EA950
protected:
    void SetStateAfterYesNoAlt(CWideString title, CWideString text, ETavernGameStates yesState, CWideString noText,
                               ETavernGameStates noState, CWideString altText, ETavernGameStates altState);
public:
    unsigned char     _pad004[0xa4];
    ETavernGameStates YesState;                                // +0xa8
    ETavernGameStates NoState;                                 // +0xac
    ETavernGameStates AltState;                                // +0xb0
    unsigned char     _pad0b4[0xc];
    ETavernGameStates State;                                   // +0xc0
    ETavernGameStates PreviousState;                           // +0xc4
};
void CTCTavernGame::SetStateAfterYesNoAlt(CWideString title, CWideString text, ETavernGameStates yesState, CWideString noText,
                                          ETavernGameStates noState, CWideString altText, ETavernGameStates altState)
{
    if (CTCAIScratchpad::QuitTavernGame) {
        CTCAIScratchpad::QuitTavernGame = false;
        OnYesNoSkipped();
    } else {
        PlaySoundW("TAVERN_GAME_OBJECT_SELECTION_CHANGE");
        g_pSubtitleOwner->Renderer.SetText(*CMainGameComponent::Get()->PFont, title, L"", text, noText, altText, 0x84, 0.0f, false, true);
        CGameEvent event(9);
        event.SetData(false);
        CMainGameComponent::Get()->AddGameEvent(event);
        YesState = yesState;
        NoState = noState;
        AltState = altState;
        if (CTCAIScratchpad::QuitTavernGame) {
            CTCAIScratchpad::QuitTavernGame = false;
            OnYesNoSkipped();
        } else {
            PreviousState = State;
            State = TAVERN_STATE_YES_NO_ALT;
        }
    }
}
