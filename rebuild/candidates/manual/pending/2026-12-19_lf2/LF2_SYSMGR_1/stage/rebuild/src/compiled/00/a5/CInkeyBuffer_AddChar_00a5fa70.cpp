// CInkeyBuffer::AddChar(wchar_t character, bool pressed) -- append one character event to the 100-entry ring unless it is full
// Leaf: ?AddChar@CInkeyBuffer@@QAEXG_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A5FA70.
// Respell + port (kit LF2_SYSMGR_1): Ego_r.pdb + FableWin.pdb ?AddChar@CInkeyBuffer@@QAEX_W_N@Z (wchar_t, bool), in the lane's VC7.1 wchar_t mangling `G`
//   (descriptive line, basis best-evidence:pdb-name-wchar-mangling, as 0x00540320). Was ?AddChar@CInkeyBuffer@@QAEXGE@Z (unsigned char
//   flags) on a local model, which left the landed caller WinProcedure 0x009A5B60's ?AddChar@CInkeyBuffer@@QAEXG_N@Z unresolved.
//   Now on engine/CInkeyBuffer.h (ADDCHAR opt-in): Buffer +0x08 (CCharEvent {Char, Pressed}, 4 bytes), FirstChar +0x198, LastChar +0x19C.
#define FABLE_RETAIL_CINKEYBUFFER_ADDCHAR
#include <stddef.h>                  // wchar_t (VC7.1 default: a typedef of unsigned short)
#include "engine/CInkeyBuffer.h"

void CInkeyBuffer::AddChar(wchar_t character, bool pressed)
{
    if ((LastChar + 1) % 100 != FirstChar) {
        Buffer[LastChar].Char = character;
        Buffer[LastChar].Pressed = pressed;
        LastChar = (LastChar + 1) % 100;
    }
}
