// NUISystem::CEditBox::AddCharacter(unsigned short c) -- type one character into the edit box: backslashes, a leading space when disallowed, characters
//   outside the allowed set or inside the forbidden set and control characters are ignored; a pending delete-all clears the text; backspace removes the
//   character before the cursor, anything else is inserted at the cursor while the text is below its maximum length; the display text is then refreshed.
// Leaf: ?AddCharacter@CEditBox@NUISystem@@UAEXG@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0053FE50, length 719 bytes (`ret 4`).
// Callees: CWideString ctor(const wchar_t*) 0x0099B6B0, ctor() 0x0099AED0, operator+=(unsigned short) 0x0099B9A0, Contains 0x0099AF20, GetLength
//   0x0099B220, operator=(const wchar_t*) 0x0099B800, GetSubString(start, end) 0x0099BDB0 (by value), operator=(const CWideString&) 0x0099B7D0,
//   ~CWideString 0x0099B510, operator+(CWideString, CWideString) 0x0099BE70 and operator+(CWideString, unsigned short) 0x0099C120 (both __fastcall, hidden
//   result first); UpdateDisplayText (own vtable slot 147, +0x24c). Strings L"\\" 0x01246B44, L"" 0x0122D70C.
// Layout: Ego_r.pdb CEditBox members sit 0x40 lower in retail (Text +0x164 for the PDB's +0x1a4; CursorPos +0x168, DisallowSpaceAsFirstChar +0x17b,
//   DeleteAllOnKeyPress +0x17c, MaxLength +0x180, AllowedCharacters +0x184, ForbiddenCharacters +0x188).
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CWIDESTRING_SUBSTRING
#define FABLE_RETAIL_CWIDESTRING_ADDCHAR
#include "fable_string.h"
#define FABLE_RETAIL_CWSTRINGPARSER_ICONTEXT_PASS30
#include "engine/CWideStringOperators.h"
#include "engine/NUISystem_CEditBox.h"
namespace NUISystem {
void CEditBox::AddCharacter(wchar_t c)
{
    CWideString backslash(L"\\/:*?\"<>|");
    CWideString character;
    character += c;
    if (backslash.Contains(character))
        return;
    if (DisallowSpaceAsFirstChar && CursorPos == 0 && c == ' ')
        return;
    if (c != 8) {
        if (AllowedCharacters.GetLength() != 0 && !AllowedCharacters.Contains(character))
            return;
        if (ForbiddenCharacters.GetLength() != 0 && ForbiddenCharacters.Contains(character))
            return;
        if (c < ' ')
            return;
    }
    if (DeleteAllOnKeyPress) {
        Text = L"";
        CursorPos = 0;
        DeleteAllOnKeyPress = false;
    }
    if (c == 8) {
        CWideString before;
        CWideString after;
        if (CursorPos > 0)
            before = Text.GetSubString(0, CursorPos - 1);
        if (CursorPos < (long)Text.GetLength())
            after = Text.GetSubString(CursorPos, Text.GetLength());
        Text = before + after;
        if (--CursorPos < 0)
            CursorPos = 0;
    } else {
        if ((long)Text.GetLength() >= MaxLength)
            return;
        CWideString before;
        CWideString after;
        if (CursorPos > 0)
            before = Text.GetSubString(0, CursorPos);
        if (CursorPos < (long)Text.GetLength())
            after = Text.GetSubString(CursorPos, Text.GetLength());
        Text = before + c + after;
        ++CursorPos;
    }
    UpdateDisplayText();
}
}
