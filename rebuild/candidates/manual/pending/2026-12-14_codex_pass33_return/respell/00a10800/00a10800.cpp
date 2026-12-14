// Leaf: ?WordWrap_TokenizeA@@YIHPBDPAPAD@Z
// Flags: /O2 /Oy /W3
// Wordwrap.obj, FableWin stream 1258. The shared header uses the tree's unsigned-short ABI.
#define FABLE_RETAIL_WORDWRAP_PASS32
#include "engine/WordWrap.h"
#include <stddef.h>
#ifdef _MSC_VER
#include <malloc.h>
#define WORDWRAP_STACK_ALLOC _alloca
#define WORDWRAP_IMPORT __declspec(dllimport)
#else
#include <alloca.h>
#define WORDWRAP_STACK_ALLOC alloca
#define WORDWRAP_IMPORT
#endif
extern "C" WORDWRAP_IMPORT int FABLE_STDCALL MultiByteToWideChar(unsigned,unsigned long,const char*,int,WordWrapCharacter*,int);
extern "C" WORDWRAP_IMPORT int FABLE_STDCALL WideCharToMultiByte(unsigned,unsigned long,const WordWrapCharacter*,int,char*,int,const char*,int*);
extern "C" size_t wcslen(const WordWrapCharacter*);
bool FABLE_FASTCALL WordWrap_CanBreakLineAt(const WordWrapCharacter*,const WordWrapCharacter*);

int FABLE_FASTCALL WordWrap_TokenizeA(const char* text, char** tokens)
{
    if (text == 0)
        return 0;
    long count = 0;
    int length = MultiByteToWideChar(g_uCP, 0, text, -1, 0, 0);
    int bytes = length * (int)sizeof(WordWrapCharacter);
    WordWrapCharacter* wide = (WordWrapCharacter*)WORDWRAP_STACK_ALLOC(bytes);
    bool onHeap = false;
    if (wide == 0) {
        onHeap = true;
        wide = (WordWrapCharacter*)operator new(bytes);
    }
    if (MultiByteToWideChar(g_uCP, 0, text, -1, wide, length) != 0) {
        const WordWrapCharacter* p = wide + 1;
        const WordWrapCharacter* start = wide;
        int wideLength = (int)wcslen(wide);
        if (wideLength > 0) {
            int remaining = wideLength;
            do {
                if (WordWrap_CanBreakLineAt(p, 0) || *p == 0) {
                    if (tokens != 0) {
                        int tokenLength = (int)(p - start);
                        int size = WideCharToMultiByte(g_uCP, 0, start, tokenLength, 0, 0, 0, 0);
                        *tokens = (char*)operator new(size + 1);
                        WideCharToMultiByte(g_uCP, 0, start, tokenLength, *tokens, size, 0, 0);
                        (*tokens)[size] = 0;
                        ++tokens;
                    } else
                        ++count;
                    start = p;
                }
                ++p;
            } while (--remaining != 0);
        }
    }
    if (onHeap)
        operator delete(wide);
    return count;
}
