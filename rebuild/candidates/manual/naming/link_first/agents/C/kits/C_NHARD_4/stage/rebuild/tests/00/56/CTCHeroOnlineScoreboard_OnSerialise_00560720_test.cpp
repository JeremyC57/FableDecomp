// Behaviour test for 0x00560720 CTCHeroOnlineScoreboard::OnSerialise, linked with the row's object: saving puts the numbers and the scores of the map, in its order, into two vectors and hands them over under their names; loading takes both and sets each score in the map. Both vectors are let go.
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
static const long g_key[7] = { 0, 1, 2, 3, 4, 5, 6 }; static const float g_score[7] = { 1.5f, 2.25f, 0.0f, -7.0f, 100.0f, 3.125f, 8.0f };
struct SBoard { char Pad[0x1c]; void* Scores; char Pad2[0x20]; }; struct SContext { char Pad[0x18]; long Mode; char Pad2[0x20]; }; struct SVector { char* Start; char* Finish; char* End; };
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
static int g_count, g_sets; static bool g_saving; static long g_setKey[16]; static float g_set[16];
static void Transfer(int what, void* context, bool name, SVector* v, const void* data)
{
    bool ok = name; if (g_saving) ok = ok && v->Finish - v->Start == g_count * 4 && v->Finish <= v->End && memcmp(v->Start, data, g_count * 4) == 0;
    else { ok = ok && !v->Start && !v->Finish && !v->End; if (g_count) { v->Start = (char*)malloc(g_count * 4); memcpy(v->Start, data, g_count * 4); v->Finish = v->End = v->Start + g_count * 4; } }
    LOG(what, context, ok, v->Start);
}
extern "C" void __fastcall TransferInts(void* self, void*, const char* name, SVector* v) { Transfer('A', self, strcmp(name, "ActivitiesVec") == 0, v, g_key); }
extern "C" void __fastcall TransferFloats(void* self, void*, const char* name, SVector* v) { Transfer('S', self, strcmp(name, "ScoresVec") == 0, v, g_score); }
extern "C" float* __fastcall At(void* map, void*, const long& key) { g_setKey[g_sets % 16] = *(void**)map == &g_head ? key : -1; g_set[g_sets % 16] = -99.0f; return &g_set[g_sets++ % 16]; }
extern "C" void __cdecl free(void* p) { if (p) LOG('F', p, 0, 0); }       // records only: nothing is given back, nothing freed is read
#pragma NAME("??$TransferVector@H@CPersistContext@@QAEXPBDAAV?$vector@HV?$allocator@H@std@@@std@@@Z", "@TransferInts@16")
#pragma NAME("?TransferVector@CPersistContext@@QAEXPBDAAV?$vector@HV?$allocator@H@std@@@std@@@Z", "@TransferInts@16")
#pragma NAME("??$TransferVector@M@CPersistContext@@QAEXPBDAAV?$vector@MV?$allocator@M@std@@@std@@@Z", "@TransferFloats@16")
#pragma NAME("?TransferVector@CPersistContext@@QAEXPBDAAV?$vector@MV?$allocator@M@std@@@std@@@Z", "@TransferFloats@16")
#pragma NAME("??A?$map@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@MU?$less@W4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@std@@V?$allocator@U?$pair@$$CBW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@M@std@@@4@@std@@QAEAAMABW4EOnlineScoreboardActivity@CTCHeroOnlineScoreboard@@@Z", "@At@12")
extern "C" void __fastcall Serialise(SBoard* self, void*, SContext* context, int);
#pragma NAME("@Serialise@16", "?OnSerialise@CTCHeroOnlineScoreboard@@UAEXAAVCPersistContext@@_N@Z")

int main()
{
    static SBoard board; static SContext context;
    for (int count = 0; count <= 7; ++count) for (int shape = 0; shape < 3; ++shape) for (int mode = 0; mode < 5; ++mode) {
        g_case = count * 100 + shape * 10 + mode; g_calls = g_sets = 0; g_count = count; g_saving = mode == 1 || mode == 3; int i; MakeMap(g_saving ? count : 0, shape); board.Scores = &g_head; context.Mode = mode;
        Serialise(&board, 0, &context, mode & 1);
        int a = -1, s = -1, gone = 0; for (i = 0; i < g_calls; ++i) { if (g_call[i].What == 'A') a = i; if (g_call[i].What == 'S') s = i; }
        CHECK(a >= 0 && s == a + 1 && g_call[a].A == (long)&context && g_call[s].A == (long)&context && g_call[a].B == 1 && g_call[s].B == 1);      // the names, and what was in the vectors
        CHECK(g_sets == (g_saving ? 0 : count)); for (i = 0; i < g_sets; ++i) CHECK(g_setKey[i] == g_key[i] && g_set[i] == g_score[i]);
        for (i = s + 1; i < g_calls; ++i) { CHECK(g_call[i].What == 'F' && (g_call[i].A == g_call[a].C || g_call[i].A == g_call[s].C)); ++gone; } CHECK(gone == (count ? 2 : 0));
    }
    puts("00560720_TEST PASS");
    return 0;
}
