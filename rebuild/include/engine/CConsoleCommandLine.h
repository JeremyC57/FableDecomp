#ifndef FABLE_ENGINE_CCONSOLECOMMANDLINE_H
#define FABLE_ENGINE_CCONSOLECOMMANDLINE_H
#include "engine/CBaseClass.h"
#include "fable_string.h"

// Original FableWin TPI and the inline subobject construction in retail 009ECD80.
class CConsoleCommandLine : public CBaseClass {
public:
    CConsoleCommandLine();
    virtual ~CConsoleCommandLine();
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
    void Reset() { CurrentEntry = ""; UserEntry = false; CursorPosition = 0; }
#endif
};
FABLE_STATIC_ASSERT_AT(16, sizeof(CConsoleCommandLine)==0x10);
#endif
