// Behaviour test for libvorbis info.c row 00c8de50 (tagcompare / vorbis_comment_query / vorbis_comment_query_count).
#include <cstdio>
#include <cstring>
#include <cctype>
extern "C" { int (__cdecl* _imp__toupper)(int) = toupper; }   // the import
struct vorbis_comment { char** user_comments; int* comment_lengths; int comments; char* vendor; };
extern "C" int __fastcall vorbis_comment_query_count(vorbis_comment* vc, const char* tag);          // the row's own object
static char c0[] = "ARTIST=Danny", c1[] = "title=Oakvale", c2[] = "Artist=Russell", c3[] = "ARTISTS=no";
static char* list[] = { c0, c1, c2, c3, 0 };
int main()
{
    int fail = 0;
    vorbis_comment vc = { list, 0, 4, 0 }; if (vorbis_comment_query_count(&vc, "Artist") != 2 || vorbis_comment_query_count(&vc, "TITLE") != 1 || vorbis_comment_query_count(&vc, "album") != 0) fail = 1;
    if (fail) { std::printf("00c8de50_TEST FAIL\n"); return 1; }
    std::printf("00c8de50_TEST PASS\n");
    return 0;
}