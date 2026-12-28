#ifndef FABLE_ENGINE_CCONSOLECOMMANDLINE_H
#define FABLE_ENGINE_CCONSOLECOMMANDLINE_H
#include "engine/CBaseClass.h"
#include "fable_string.h"

// Original FableWin TPI and the inline subobject construction in retail 009ECD80.
class CConsoleCommandLine : public CBaseClass {
public:
    CConsoleCommandLine();
#ifdef FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD
    // Opt-in (the rows of the CConsoleCommandLine table 0x0129C400): the special members as the class records of Ego_r.pdb and FableWin.pdb
    // flag them. Three constructors written by hand; the virtual destructor is compiler-generated, so it is not declared (its deleting form
    // 0x009EE390 stores no vtable).
    CConsoleCommandLine(const CConsoleCommandLine& other);                   // 0x009EA2E0
    CConsoleCommandLine(const CCharString& entry);                           // 0x009EEA10
#else
    virtual ~CConsoleCommandLine();
#endif
private:
    CCharString CurrentEntry;
    bool UserEntry;
    long CursorPosition;
#ifdef FABLE_RETAIL_CCONSOLECOMMANDLINE_SETSTRING
    // Opt-in (agent DEF, 2026-12-06, row 0x009EC710 CConsole::RunTextCommand): Ego_r.pdb + FableWin.pdb
    // ?SetString@CConsoleCommandLine@@AAEXABVCCharString@@@Z and ?Reset@CConsoleCommandLine@@AAEXXZ (private; CConsole is the caller, so a
    // friend), inline in retail: 0x009EC7AB..0x009EC7C5 store the entry (operator= 0x0099EFB0) and the argument's length into
    // CursorPosition; 0x009EC7CD..0x009EC7E7 reset to "" / false / 0. Bodies only, no layout change.
    friend class CConsole;
    void SetString(const CCharString& string) { CurrentEntry = string; CursorPosition = string.GetLength(); }
#ifdef FABLE_RETAIL_CCONSOLECOMMANDLINE_RESET_DECL
    void Reset();                                                            // 0x009EA4F0, an ordinary function (lib_console2.cpp 401-405 in FableWin.pdb)
#else
    void Reset() { CurrentEntry = ""; UserEntry = false; CursorPosition = 0; }
#endif
#endif
#ifdef FABLE_RETAIL_CCONSOLECOMMANDLINE_GETSTRING
    // Opt-in (row 0x009EB2C0 CConsole::SetHelpBarString): all three PDBs ?GetString@CConsoleCommandLine@@ABE?AVCCharString@@XZ (private; CConsole is the
    // caller, so a friend). lib_console2.cpp 383-385 in FableWin.pdb: an ordinary function there; Fable.exe has it expanded in
    // SetHelpBarString (0x009EB2C8..0x009EB2D0); its own copy in Fable.exe is 0x009EA4B0, which has no row yet. No layout change.
    friend class CConsole;
    CCharString GetString() const { return CurrentEntry; }
#endif
};
FABLE_STATIC_ASSERT_AT(16, sizeof(CConsoleCommandLine)==0x10);
#ifdef FABLE_RETAIL_CCONSOLECOMMANDLINE_CTOR_BODIES
// Opt-in, with FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD: the bodies of 0x009EA2B0 and 0x009EA2E0, which retail expands in other functions of the
// same unit (0x009ECD80; 0x009EE180, 0x009EEB00). Both leave the base to CBaseClass() 0x0099A2D0.
inline CConsoleCommandLine::CConsoleCommandLine() : CurrentEntry(""), UserEntry(false), CursorPosition(0) { }
inline CConsoleCommandLine::CConsoleCommandLine(const CConsoleCommandLine& other)
    : CurrentEntry(other.CurrentEntry), UserEntry(other.UserEntry), CursorPosition(other.CursorPosition) { }
#endif
#ifdef FABLE_RETAIL_CCONSOLECOMMANDLINE_TEXT_CTOR_BODY
// Opt-in, with FABLE_RETAIL_CCONSOLECOMMANDLINE_RECORD: the body of 0x009EEA10, written in the header (lib_console2.hpp line 235 in FableWin.pdb,
// 0x030AC600). Fable.exe expands it in CConsole::SendMessageToUser 0x009EB260.
inline CConsoleCommandLine::CConsoleCommandLine(const CCharString& entry)
    : CurrentEntry(entry), UserEntry(false), CursorPosition(entry.GetLength()) { }
#endif
#endif
