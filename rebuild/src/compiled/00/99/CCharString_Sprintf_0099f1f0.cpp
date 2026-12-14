// CCharString::Sprintf(const char* format, ...) -- printf-style formatting into a zeroed heap buffer (strlen(format) + 1024
//          bytes); on success the string is re-assigned from the text (left unassigned when empty)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0099F1F0, 176 bytes incl. padding (`__cdecl` member: `this` pushed first,
//          plain `ret`; the variadic arguments start right after `format`).
// Identity: Ego_r.pdb ?Sprintf@CCharString@@QAAXPBDZZ is the only variadic CCharString member; its callers fit (the
//          GFUHUGEToCharString 0x0099F930 "%I64u" formatter calls it on its result local). FINDINGS chunk 409 (landed
//          "Format_vsnprintf" is CCharString::Sprintf).
// Callees: malloc @ 0x00BFEA0E / free @ 0x00BFEA14 (the scratch buffer), _vsnprintf @ 0x00BFEDAC, CCharString::UnassignString
//          @ 0x0099E9B0, operator new @ 0x00BFEA1A + CBasicString<char>::CBasicString(const char*) @ 0x009A0590 (new block, NoRefs = 1).
// Shape: strlen and memset are the VC7.1 intrinsics; the buffer allocation is null-guarded on a zero size; the last byte
//          is forced to NUL after the call; an over-long result (count > size) leaves the string untouched.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/0099f1f0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?Sprintf@CCharString@@QAAXPBDZZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_SPRINTF
#define FABLE_RETAIL_SHOP_STRING_DATA_CTORS26
#include "fable_string.h"
#include <stdlib.h>
#include <stdarg.h>
#include <stdio.h>
void __cdecl CCharString::Sprintf(const char* format, ...)
{
    CCharString* result = this;
    long size = strlen(format) + 0x400;
    char* buffer = size ? (char*)malloc(size) : 0;
    memset(buffer, 0, size);
    va_list args;
    va_start(args, format);
    int count = _vsnprintf(buffer, size, format, args);
    va_end(args);
    buffer[size - 1] = 0;
    if (count <= size) {
        if (result->PStringData)
            result->UnassignString();
        if (buffer == 0)
            return;
        if (*buffer)
            result->PStringData = new CCharStringData(buffer);
    }
    if (buffer)
        free(buffer);
}
