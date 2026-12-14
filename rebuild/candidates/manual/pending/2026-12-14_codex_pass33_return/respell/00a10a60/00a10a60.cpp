// Leaf: ?TokenizeW@WordWrap_String@@QAEHPAPAG@Z
// Flags: /O2 /Oy /W3
// Wordwrap.obj, FableWin stream 1258. The shared header uses the tree's unsigned-short ABI.
#define FABLE_RETAIL_WORDWRAP_PASS32
#define FABLE_RETAIL_WORDWRAP_CHARACTER_PREDICATES_PASS32
#define FABLE_RETAIL_WORDWRAP_LOCAL_BREAK_PASS33
#include "engine/WordWrap.h"
#include <stddef.h>
extern "C" size_t wcslen(const WordWrapCharacter*);
extern "C" WordWrapCharacter* wcsncpy(WordWrapCharacter*,const WordWrapCharacter*,size_t);

int WordWrap_String::TokenizeW(WordWrapCharacter** tokens)
{
    if (tokens) {
        if (m_pszFirstToken)
            operator delete(m_pszFirstToken);
        m_pszFirstToken = (char*)operator new((wcslen((const WordWrapCharacter*)m_pszSource) + m_iTokens) * sizeof(WordWrapCharacter));
    }
    WordWrapCharacter* out = (WordWrapCharacter*)m_pszFirstToken;
    const WordWrapCharacter* cursor = (const WordWrapCharacter*)(m_pszSource + 1);
    const WordWrapCharacter* tokenStart = (const WordWrapCharacter*)m_pszSource;
    int count = 0;
    for (int remaining = (int)wcslen((const WordWrapCharacter*)m_pszSource); remaining > 0; --remaining, ++cursor) {
        if (WORDWRAP_BREAK_AT(cursor, 0) || *cursor == 0) {
            if (tokens) {
                int length = (int)(cursor - tokenStart);
                *tokens = out;
                wcsncpy(out, tokenStart, length);
                (*tokens)[length] = 0;
                ++tokens;
                out += length + 1;
            }
            else
                ++count;
            tokenStart = cursor;
        }
    }
    return count;
}
