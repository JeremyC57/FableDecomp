#ifndef FABLE_ENGINE_CINKEYBUFFER_H
#define FABLE_ENGINE_CINKEYBUFFER_H
#include "engine/CInitBaseClass.h"
class CCharEvent { public: wchar_t Char; bool Pressed; };
class CInkeyBuffer : public CInitBaseClass {
public:
    bool GetChar(wchar_t*,bool*);
#ifdef FABLE_RETAIL_CINKEYBUFFER_ADDCHAR
    // Opt-in (row 0x009A5B60 CSystemManager::WinProcedure, WM_CHAR): FableWin.pdb ?AddChar@CInkeyBuffer@@QAEX_W_N@Z, out of line at
    // 0x00A5FA70 (`push pressed ; push char ; mov ecx,offset GInkeyBuffer`). Declaration only; the lane's wchar_t mangles `G`.
    void AddChar(wchar_t character, bool pressed);                       // 0x00A5FA70
#endif
private:
    CCharEvent Buffer[100];
    unsigned long FirstChar, LastChar;
};
extern CInkeyBuffer GInkeyBuffer;
#endif
