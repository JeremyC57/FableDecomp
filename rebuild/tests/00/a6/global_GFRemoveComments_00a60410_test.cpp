// 00a60410 test: GFRemoveComments -- strips each start..end comment in place, leaving one newline per newline inside the comment; an empty end token cuts to the end of the string.
#include <stdio.h>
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
static int check(const char* in, const char* s, const char* e, const char* want)
{
    char buf[256];
    strcpy(buf, in);
    GFRemoveComments(buf, s, e);
    if (strcmp(buf, want) != 0) { printf("FAIL [%s] -> [%s] want [%s]\n", in, buf, want); return 0; }
    return 1;
}
int main()
{
    int ok = 1;
    ok &= check("a/*x*/b", "/*", "*/", "ab");
    ok &= check("a/*x\ny*/b/*z*/c", "/*", "*/", "a\nbc");
    ok &= check("no comment", "/*", "*/", "no comment");
    ok &= check("a/*unterminated", "/*", "*/", "a/*unterminated");
    ok &= check("x=1 // note\n", "//", "", "x=1 \n");
    ok &= check("x=1 // note", "//", "", "x=1 ");
    ok &= check("p/*1\n\n2*/q", "/*", "*/", "p\n\nq");
    const char lines[] = "a\nb\n";
    if (GFCountNewLines(lines, lines + 4) != 2) { printf("FAIL GFCountNewLines\n"); ok = 0; }
    if (ok) printf("00a60410_TEST PASS\n");
    return ok ? 0 : 1;
}