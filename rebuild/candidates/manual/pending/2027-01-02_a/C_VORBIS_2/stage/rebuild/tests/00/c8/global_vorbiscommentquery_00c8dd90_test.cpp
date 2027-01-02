// Behaviour test for libvorbis info.c row 00c8dd90 (tagcompare / vorbis_comment_query / vorbis_comment_query_count).
#include <cstdio>
#include <cstring>
#include <cctype>
extern "C" { int (__cdecl* _imp__toupper)(int) = toupper; }   // the import
struct vorbis_comment { char** user_comments; int* comment_lengths; int comments; char* vendor; };
extern "C" char* __fastcall vorbis_comment_query(vorbis_comment* vc, const char* tag, int count);          // the row's own object
static char c0[] = "ARTIST=Danny", c1[] = "title=Oakvale", c2[] = "Artist=Russell", c3[] = "ARTISTS=no";
static char* list[] = { c0, c1, c2, c3, 0 };
int main()
{
    int fail = 0;
    vorbis_comment vc = { list, 0, 4, 0 }; char* r0 = vorbis_comment_query(&vc, "artist", 0); char* r1 = vorbis_comment_query(&vc, "artist", 1);
    if (!r0 || strcmp(r0, "Danny") || !r1 || strcmp(r1, "Russell") || vorbis_comment_query(&vc, "artist", 2) != 0) fail = 1;
    if (fail) { std::printf("00c8dd90_TEST FAIL\n"); return 1; }
    std::printf("00c8dd90_TEST PASS\n");
    return 0;
}