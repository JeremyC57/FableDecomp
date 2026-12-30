// Behaviour test for 0x0055F480 CTCHeroOnlineScoreboard::CreateStringFromMyScores, linked with the row's object: the game line and the upload line, the signed-in user and the session, then for every score of the map its number, LIB or HIB and the value to six digits, each on a line of its own; every string made on the way goes again.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>

#define NAME(plain, full) comment(linker, "/alternatename:" plain "=" full)     // the plain name stands for the full one of the engine
static int g_case;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (case %d, %d calls)\n", __LINE__, #c, g_case, g_calls); return 1; } } while (0)
struct SCall { int What; long A, B, C; };                               // a call of the row, in its order
static SCall g_call[256]; static int g_calls;
static void Log(int what, long a, long b, long c) { SCall& r = g_call[g_calls++ % 256]; r.What = what; r.A = a; r.B = b; r.C = c; }
#define LOG(what, a, b, c) Log(what, (long)(a), (long)(b), (long)(c))
static bool Is(int i, int what, long a, long b, long c) { const SCall& r = g_call[i]; return i < g_calls && r.What == what && r.A == a && r.B == b && r.C == c; }
#define IS(i, what, a, b, c) Is(i, what, (long)(a), (long)(b), (long)(c))
struct SText { const char* Text; };                                      // the string classes: the test keeps plain texts, made once and never given back
static const long g_key[7] = { 0, 1, 2, 3, 4, 5, 6 }; static const float g_score[7] = { 1.5f, 2.25f, 0.0f, -7.0f, 100.0f, 3.125f, 8.0f };
struct SBoard { char Pad[0x1c]; void* Scores; char Pad2[8]; char* Activities; char Pad3[8]; SText Session; };
struct SNode { long Color; SNode* Parent; SNode* Left; SNode* Right; long Key; float Value; };      // a node of the score map
static SNode g_head, g_nodes[7];
static SNode* Build(int lo, int hi, int shape, SNode* parent)           // the nodes lo..hi-1: a balanced tree, or a chain to the right or to the left
{
    if (lo >= hi) return 0;
    int mid = shape == 1 ? lo : shape == 2 ? hi - 1 : (lo + hi) / 2; SNode* n = g_nodes + mid; n->Color = 1; n->Parent = parent; n->Left = Build(lo, mid, shape, n); n->Right = Build(mid + 1, hi, shape, n); return n;
}
static void MakeMap(int count, int shape)
{
    for (int i = 0; i < count; ++i) { g_nodes[i].Key = g_key[i]; g_nodes[i].Value = g_score[i]; }
    g_head.Color = 0; g_head.Parent = Build(0, count, shape, &g_head); g_head.Left = count ? g_nodes : &g_head; g_head.Right = count ? g_nodes + count - 1 : &g_head;
}
static int g_live; static char g_text[65536]; static char* g_next;
static SText* Set(SText* to, const char* a, const char* b = "")
{
    ++g_live; char* at = g_next; size_t n = strlen(a), m = strlen(b); memmove(at, a, n); memcpy(at + n, b, m + 1); g_next += n + m + 1; to->Text = at; return to;
}
extern "C" SText* __fastcall FromText(SText* self, void*, const char* text, long length) { return Set(self, length == -1 ? text : "?"); }
extern "C" SText* __fastcall CopyText(SText* self, void*, const SText& from) { return Set(self, from.Text); }
extern "C" void __fastcall DestroyText(SText* self) { --g_live; self->Text = "gone"; }
extern "C" const SText* __fastcall Append(SText* self, void*, const SText& more) { Set(self, self->Text, more.Text); --g_live; return self; }
extern "C" SText* __fastcall Join(SText* result, const SText& a, const SText& b) { return Set(result, a.Text, b.Text); }
extern "C" SText* __fastcall JoinText(SText* result, const SText& a, const char* b) { return Set(result, a.Text, b); }
extern "C" SText* __fastcall ToNarrow(SText* self, void*, SText* result) { return Set(result, self->Text); }
extern "C" SText* __fastcall FromInt(SText* result, long value) { char b[32]; sprintf(b, "%d", value); return Set(result, b); }
extern "C" SText* __fastcall FromFloat(SText* result, double value, long digits) { char b[64]; sprintf(b, "%.*f", digits, value); return Set(result, b); }
static struct { char Pad[0x110]; SText User; } g_profile;
extern "C" void* __fastcall Profile() { g_profile.User.Text = "player"; return &g_profile; }
extern "C" float* __fastcall At(void* map, void*, const long& key) { static float none; for (int i = 0; i < 7; ++i) if (g_nodes[i].Key == key && *(void**)map == &g_head) return &g_nodes[i].Value; return &none; }
#pragma NAME("??0CCharString@@QAE@PBDJ@Z", "@FromText@16")
#pragma NAME("??0CCharString@@QAE@ABV0@@Z", "@CopyText@12")
#pragma NAME("??0CWideString@@QAE@ABV0@@Z", "@CopyText@12")
#pragma NAME("??1CCharString@@QAE@XZ", "@DestroyText@4")
#pragma NAME("??1CWideString@@QAE@XZ", "@DestroyText@4")
#pragma NAME("??YCCharString@@QAEABV0@ABV0@@Z", "@Append@12")
#pragma NAME("??H@YI?AVCCharString@@ABV0@0@Z", "@Join@12")
#pragma NAME("??H@YI?AVCCharString@@ABV0@PBD@Z", "@JoinText@12")
#pragma NAME("?ToCharString@CWideString@@QBE?AVCCharString@@XZ", "@ToNarrow@12")
#pragma NAME("?GFIntToCharString@@YI?AVCCharString@@J@Z", "@FromInt@8")
#pragma NAME("?GFFloatToCharString@@YI?AVCCharString@@NJ@Z", "@FromFloat@16")
#pragma NAME("?Get@CUserProfileManager@@SIAAV1@XZ", "@Profile@0")
#pragma NAME("??A?$map@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@MU?$less@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@std@@V?$allocator@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@@4@@std@@QAEAAMABW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@Z", "@At@12")
extern "C" SText* __fastcall Create(SBoard* self, void*, SText* result);
#pragma NAME("@Create@12", "?CreateStringFromMyScores@CTCHeroOnlineScoreboard@@AAE?AVCCharString@@XZ")

int main()
{
    static SBoard board; static char activities[8][16]; char want[1024]; SText result;
    for (int count = 0; count <= 7; ++count) for (int shape = 0; shape < 3; ++shape) for (int lower = 0; lower < 2; ++lower) {
        g_case = count * 100 + shape * 10 + lower; g_live = 0; g_next = g_text; int i; MakeMap(count, shape);
        for (i = 0; i < 8; ++i) { memset(activities[i], 1, 16); activities[i][13] = (char)((i + lower) % 2); }
        board.Scores = &g_head; board.Activities = (char*)activities; board.Session.Text = "session"; result.Text = "untouched";
        SText* r = Create(&board, 0, &result);
        strcpy(want, "Fable1.5\r\nVersion 1\r\nUPLOAD_SCORES\r\nplayer\r\nsession\r\n");
        for (i = 0; i < count; ++i) sprintf(want + strlen(want), "%d\r\n%s\r\n%.6f\r\n", g_key[i], (g_key[i] + lower) % 2 ? "LIB" : "HIB", g_score[i]);
        CHECK(r == &result && strcmp(result.Text, want) == 0 && g_live == 1 && strcmp(board.Session.Text, "session") == 0);
    }
    puts("0055f480_TEST PASS");
    return 0;
}
