// GFRemoveComments(char* string, const char* start_token, const char* end_token) -- remove every start_token..end_token comment
//   from string in place (end_token empty: cut from start_token to the end); each removed comment leaves its newlines behind
// Leaf: ?GFRemoveComments@@YIXPADPBD1@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A60410, 245 bytes, __fastcall (`YI`): string in ecx, start_token in edx, end_token on
//   the stack; `ret 4`.
// Identity: Ego_r.pdb / FableWin.pdb ?GFRemoveComments@@YIXPADPBD1@Z. Callers: CDefinitionManager::CreateSymbolsFromPathList
//   0x009AEF60 and CDefinitionManager::DoCompilePathList 0x009AF480 (both landed). TU-mates: GFRemoveCommentsLeavingNewlines
//   0x00A60200 and GFGetSubString 0x00A60390 (landed).
// Text: the FableWin.pdb /Od body: do/while(do_another_search), Ego_d local names (string_length, search_begin, string_end,
//   comment_start, comment_end, end_token_length, no_returns), the same-TU helper GFCountNewLines, memmove of the tail and the
//   string_end adjustment.
// Helper: GFCountNewLines -- Ego_r.pdb ?GFCountNewLines@@YIJPBD0@Z (Ego_r 0x00C00160), FableWin.pdb 0x033B9230; retail inlines
//   both calls here. Its out-of-line retail copy is the 18-byte manifest gap 0x00A603F0 (in GFGetSubString's span, no callers).
// Callees: strstr 0x00BFEB3A, memmove 0x00BFEAE6 (CRT).
// Pick-any: the object also emits GFCountNewLines (18 bytes), EQ to retail 0x00A603F0; the leaf does not reference it and it is
//   not bound at HEAD (no row, no self symbol). If 0x00A603F0 becomes a row, it owns this body and this row needs an R3 debt line.
#include <string.h>

long __fastcall GFCountNewLines(const char* start, const char* end)
{
    long no_returns = 0;
    for (const char* ch = start; ch < end; ++ch)
        if (*ch == '\n')
            ++no_returns;
    return no_returns;
}

void __fastcall GFRemoveComments(char* string, const char* start_token, const char* end_token)
{
    long string_length = strlen(string);
    char* search_begin = string;
    char* string_end = string + string_length + 1;
    bool do_another_search;
    do {
        do_another_search = false;
        char* comment_start = strstr(search_begin, start_token);
        if (comment_start) {
            if (*end_token) {
                char* comment_end = strstr(comment_start, end_token);
                if (comment_end) {
                    long end_token_length = strlen(end_token);
                    comment_end += end_token_length;
                    long no_returns = GFCountNewLines(comment_start, comment_end + 1);
                    for (char* ch = comment_start; ch < comment_start + no_returns; ++ch)
                        *ch = '\n';
                    comment_start += no_returns;
                    memmove(comment_start, comment_end, string_end - comment_end);
                    string_end -= comment_end - comment_start;
                    search_begin = comment_start;
                    do_another_search = true;
                }
            } else {
                long no_returns = GFCountNewLines(comment_start, string_end);
                for (char* ch = comment_start; ch < comment_start + no_returns; ++ch)
                    *ch = '\n';
                comment_start += no_returns;
                *comment_start = 0;
            }
        }
    } while (do_another_search);
}