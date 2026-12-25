// Leaf: ?AddCharacter@CEditBox@NUISystem@@UAEXG@Z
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
