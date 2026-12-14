// Leaf: ?WordWrap_TokenizeW@@YIHPBGPAPAG@Z
// Flags: /O2 /Oy /W3
// Wordwrap.obj, FableWin stream 1258. The shared header uses the tree's unsigned-short ABI.
#define FABLE_RETAIL_WORDWRAP_PASS32
#define FABLE_RETAIL_WORDWRAP_CHARACTER_PREDICATES_PASS32
#define FABLE_RETAIL_WORDWRAP_LOCAL_BREAK_PASS33
#include "engine/WordWrap.h"
#include <stddef.h>
extern "C" size_t wcslen(const WordWrapCharacter*);
extern "C" WordWrapCharacter* wcsncpy(WordWrapCharacter*,const WordWrapCharacter*,size_t);

int FABLE_FASTCALL WordWrap_TokenizeW(const WordWrapCharacter* text, WordWrapCharacter** tokens)
{
    if (text == 0)
        return 0;
    const WordWrapCharacter* cursor = text + 1;
    const WordWrapCharacter* tokenStart = text;
    long count = 0;
    for (long remaining = wcslen(text); remaining > 0; --remaining, ++cursor) {
        if (WORDWRAP_BREAK_AT(cursor, 0) || *cursor == 0) {
            if (tokens) {
                long length = cursor - tokenStart;
                *tokens = new WordWrapCharacter[length + 1];
                wcsncpy(*tokens, tokenStart, length);
                (*tokens)[length] = 0;
                ++tokens;
            }
            else
                ++count;
            tokenStart = cursor;
        }
    }
    return count;
}
