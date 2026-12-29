#ifndef FABLE_ENGINE_CCONSOLE_H
#define FABLE_ENGINE_CCONSOLE_H
#include "engine/CTBaseSingleton.h"
#include "engine/CConsoleCommandLine.h"
#include "engine/CInputEvent.h"
#include "engine/CRGBColour.h"
#ifdef FABLE_RETAIL_CCONSOLE_STRINGBINDINGS
// (opt-in below: StringBindingMap as the Ego_r.pdb map<CCharString,CCharString>)
#include "fable_string.h"
#include "stlport/fable_map.h"
#endif
#if defined(FABLE_RETAIL_CCONSOLE_COLOUR_COMMANDS) || defined(FABLE_RETAIL_CCONSOLE_STRINGBINDINGS)
// (opt-ins below: the handlers take the console arguments as std::vector<CGenericVar>)
#include "stlport/fable_containers.h"
#include "engine/CGenericVar.h"
#endif
#ifdef FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
// (opt-in below: RegisteredConsoleInputs as the map of all three PDBs; engine/CConsoleCommandBase.h with FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29 and
// FABLE_RETAIL_CCONSOLECOMMAND_CTORS has CConsoleInputBase)
#include "stlport/fable_map.h"
#include "engine/CCountedPointer.h"
#include "engine/CConsoleCommandBase.h"
#endif
#ifdef FABLE_RETAIL_CCONSOLE_HISTORY
// (opt-in below: the command line history as an STLport list)
#include "stlport/fable_containers.h"
#endif
class CFontBank;

// FableWin complete TPI record 0xBCAD. Retail 009ECD80 gives the STLport
// offsets and the 0x9C-byte allocation at 00414C90 confirms the size.
class CConsole : public CTBaseSingleton<CConsole> {
public:
    CConsole();
    virtual ~CConsole();
    void Initialise(char, EInputKey, const CFontBank*);   // 009ED190.
    void RunScript(const CWideString&);                    // 009EC890.
#ifdef FABLE_RETAIL_FRONTEND_INPUT_PASS33
    bool ProcessInput(const CInputEvent& event);
#endif
#ifdef FABLE_RETAIL_CCONSOLE_PROCESSBINDKEYINPUT
    // Opt-in (N1_FWD1, 2026-12-16, row 0x009EA540): declaration only, no layout change. Ego_r.pdb + FableWin.pdb
    // ?ProcessBindKeyInput@CConsole@@QAE_NABVCInputEvent@@@Z (lib_console2.obj, after ProcessInput in FableWin's order); retail is the
    // 5-byte `xor al,al / ret 4` stub; its only caller, CInputProcessMain::ProcessInput 0x00687FD0, reaches it at 0x00688106.
    bool ProcessBindKeyInput(const CInputEvent& event);
#endif
#ifdef FABLE_RETAIL_CCONSOLE_ACTIVE
    // Opt-in (agent DEF, 2026-12-06, rows 0x006344C0 CPlayer::InitModeConsole / 0x0062A110 CWorld::EAConsoleToggleState): FableWin.pdb
    // ?IsActive@CConsole@@QBE_NXZ (display_engine.obj, 20 bytes at /Od) and ?SetActive@CConsole@@QAEX_N@Z (player_modes.obj, 25 bytes): one PDB
    // (not in Ego_r.pdb: inline there and in retail, the byte Active +0x78 read / stored in place, 0x0062A156 / 0x006344F8). Bodies only.
    bool IsActive() const { return Active; }
    void SetActive(bool active) { Active = active; }
#endif
#ifdef FABLE_RETAIL_CCONSOLE_KEYBINDINGS
    // Opt-in (row 0x009ECC70; needs FABLE_RETAIL_CCONSOLE_STRINGBINDINGS): KeyBindingMap as the map<char,CCharString> of the PDBs (12 bytes in
    // retail, same offset), the handler of the command BindKey and AddKeyBinding, whose body retail expands in it. No layout change.
    static void FABLE_FASTCALL ConsoleAddKeyBinding(CConsole& console, const std::vector<CGenericVar>& args);   // 0x009ECC70
private:
    void AddKeyBinding(char key, const CCharString& binding) { KeyBindingMap[key] = binding; }
    std::map<char, CCharString> KeyBindingMap;  // +0x04 TKeyBindingMap
#else
private:
    unsigned char KeyBindingMap[0xC];           // +0x04 TKeyBindingMap
#endif
#ifdef FABLE_RETAIL_CCONSOLE_STRINGBINDINGS
    // Opt-in (agent DEF, 2026-12-06, row 0x009ECD40 CConsole::ConsoleRunStringBinding): StringBindingMap typed as Ego_r.pdb types it,
    // map<CCharString,CCharString> (the retail STLport map, 12 bytes, same offset +0x10; the row looks a name up in it with the out-of-line
    // _M_find<CCharString> 0x009AB5D0 and compares the result with the header node `cmp eax,[esi]`). No layout change.
    // Needs FABLE_RETAIL_CGENERICVAR_PASS27 (engine/CGenericVar.h: the CGenericVar model itself; its default branch is empty).
    std::map<CCharString, CCharString> StringBindingMap;   // +0x10 TStringBindingMap
#else
    unsigned char StringBindingMap[0xC];        // +0x10 TStringBindingMap
#endif
    CConsoleCommandLine FrontCommandLine;       // +0x1C
    CConsoleCommandLine BackCommandLine;        // +0x2C
    CCharString HelpBarString;                  // +0x3C
#ifdef FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS
    // Opt-in (rows 0x009EB2C0, 0x009EB590): the PDBs' type of the member, same offset, and the members of CConsole that go with it. Declarations only.
    typedef std::map<CCharString, CCountedPointer<CConsoleInputBase> > TInputsMap;
    TInputsMap RegisteredConsoleInputs;         // +0x40
    void SetHelpBarString();                                                                          // 0x009EB2C0
    CConsoleInputBase* GetRegisteredConsoleInput(const CCharString& name);                            // 0x009EB220
public:
    void SendMessageToUser(const CCharString& message);                                               // 0x009EB260
    static void FABLE_FASTCALL ConsoleConsoleListContainingString(CConsole&, const std::vector<CGenericVar>&);   // 0x009EB590
private:
#else
    unsigned char RegisteredConsoleInputs[0xC]; // +0x40 TInputsMap
#endif
#if defined(FABLE_RETAIL_CCONSOLE_HISTORY) && !defined(FABLE_RETAIL_CCONSOLE_REGISTEREDINPUTS)
public:
    void SendMessageToUser(const CCharString& message);                                               // 0x009EB260
private:
#endif
#ifdef FABLE_RETAIL_CCONSOLE_HISTORY
    // Opt-in (rows 0x009EA4F0, 0x009EA5A0, 0x009EA660, 0x009EA980, 0x009EA9E0, 0x009EAB80, 0x009EAC80, 0x009EAF80, 0x009EB260): the history members as the list
    // and the list iterators of all three PDBs, same offsets, and the private members of CConsole that work on it. Declarations only.
    std::list<CConsoleCommandLine> CommandLineHistory;                     // +0x4C
    std::list<CConsoleCommandLine>::iterator VisibleHistoryStart;          // +0x50
    std::list<CConsoleCommandLine>::iterator VisibleHistoryFinish;         // +0x54
    void AddCommandLineToHistory(const CConsoleCommandLine& line);         // 0x009EAF80
    void ScrollToHistoryBeginning();                                       // 0x009EAC80
    void SetHistoryMode();                                                 // 0x009EAB80
    void PrevInHistory();                                                  // 0x009EA980
    void NextInHistory();                                                  // 0x009EA9E0
    void ResetHistory();                                                   // 0x009EAA40 (no row yet), expanded in 0x009EAB80
    void ResetCommandLineBuffers();                                        // 0x009EA5A0
    void RevertToUserEntry();                                              // 0x009EA660
#else
    unsigned char CommandLineHistory[4];        // +0x4C STLport list
    void* VisibleHistoryStart;       // +0x50 STLport list iterator
    void* VisibleHistoryFinish;      // +0x54 STLport list iterator
#endif
    long NumberOfHistoryLinesOnscreen;
    bool HistoryMode;
#ifdef FABLE_RETAIL_CCONSOLE_HISTORY
    std::list<CConsoleCommandLine>::iterator HistoryPos;                   // +0x60
#else
    void* HistoryPos;                // +0x60 STLport list iterator
#endif
    bool MovingIntoHistory;
    bool GuessMode;
    void* GuessPos;                  // +0x68 STLport tree iterator
    char ToggleChar;
    EInputKey ToggleKey;
    const CFontBank* PFont;
    bool Active;
    long ConsoleAlpha;
    CRGBColour HistoryWindowColour;
    CRGBColour ClientWindowColour;
    CRGBColour HelpWindowColour;
    CRGBColour ScrollBarColour;
    CRGBColour TextColour;
    long CursorBlink;
    long CursorBlinkRate;
#ifdef FABLE_RETAIL_CCONSOLE_COLOUR_COMMANDS
    // Opt-in (agent DEF, 2026-12-06, rows 0x009EAA50 / 0x009EAA80 / 0x009EAAB0 / 0x009EAB10): declarations only, no layout change. The five
    // colour console commands, public static __fastcall members (Ego_r.pdb + FableWin.pdb ?Set<Name>Colour@CConsole@@SIXAAV1@ABV?$vector@VCGenericVar@@
    // V?$allocator@VCGenericVar@@@std@@@std@@@Z), registered by CConsole::Initialise 0x009ED190 (landed; reloc_bindings.tsv binds all five there).
    // Needs FABLE_RETAIL_CGENERICVAR_PASS27 (engine/CGenericVar.h: the CGenericVar model itself; its default branch is empty).
    // Each writes one of the colour members above (retail +0x80 / +0x84 / +0x88 / +0x8C / +0x90).
public:
    static void FABLE_FASTCALL SetConsoleHistoryWindowColour(CConsole&, const std::vector<CGenericVar>&);   // 0x009EAA80
    static void FABLE_FASTCALL SetConsoleClientWindowColour(CConsole&, const std::vector<CGenericVar>&);    // 0x009EAAB0
    static void FABLE_FASTCALL SetConsoleHelpWindowColour(CConsole&, const std::vector<CGenericVar>&);      // 0x009EAAE0 (landed, local model)
    static void FABLE_FASTCALL SetConsoleScrollBarColour(CConsole&, const std::vector<CGenericVar>&);       // 0x009EAB10
    static void FABLE_FASTCALL SetConsoleTextColour(CConsole&, const std::vector<CGenericVar>&);            // 0x009EAA50
#endif
#ifdef FABLE_RETAIL_CCONSOLE_STRINGBINDINGS
    // (same opt-in) declarations only: Ego_r.pdb 0x00B40370 + FableWin.pdb 0x030B1230 ?ConsoleRunStringBinding@CConsole@@SIXAAV1@ABV?$vector@
    // VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z (registered by CConsole::Initialise 0x009ED190) and Ego_r.pdb 0x00B3FC50 +
    // FableWin.pdb 0x030AC6A0 ?RunTextCommand@CConsole@@QAEXABVCCharString@@@Z (out of line at 0x009EC710).
public:
    static void FABLE_FASTCALL ConsoleRunStringBinding(CConsole&, const std::vector<CGenericVar>&);   // 0x009ECD40
#ifdef FABLE_RETAIL_CCONSOLE_ADDSTRINGBINDING
    // Opt-in (agent DEF, 2026-12-06, nested; row 0x009ECCE0): Ego_r.pdb 0x00B40310 + FableWin.pdb 0x030B1160
    // ?ConsoleAddStringBinding@CConsole@@SIXAAV1@ABV?$vector@VCGenericVar@@V?$allocator@VCGenericVar@@@std@@@std@@@Z (public static). Declaration only.
    static void FABLE_FASTCALL ConsoleAddStringBinding(CConsole&, const std::vector<CGenericVar>&);   // 0x009ECCE0
#endif
    void RunTextCommand(const CCharString&);                                                          // 0x009EC710
#endif
#ifdef FABLE_RETAIL_CCONSOLE_RUNCOMMANDLINE
    // Opt-in (agent DEF, 2026-12-06, row 0x009EC710 CConsole::RunTextCommand): Ego_r.pdb + FableWin.pdb ?RunCommandLine@CConsole@@AAEXXZ
    // (private), out of line at 0x009EB430 (landed). Declaration only.
private:
    void RunCommandLine();                                                                            // 0x009EB430
public:
#endif
#ifdef FABLE_RETAIL_CCONSOLE_HP7_DECLS   // HP7 (2026-11-29): add-only member declarations (both PDB sets), defined by no landed row
public:
    void Draw(class C2DBoxF const &);   // 0x009EA550 Ego_r.pdb / FableWin.pdb
#endif
};
FABLE_STATIC_ASSERT_AT(46, sizeof(CConsole)==0x9c);
#endif
