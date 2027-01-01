//T vector<CMinimapData>::erase(first, last): every member of the tail moves down by its own assignment, the entries at the end are destroyed once
//P heap
struct Entry { int X, Y, Themes[3], Surface[4], Texture[2], Flag, Colours[3]; }; static int g_calls[4], g_ended; static const int DEAD = 0x0DEAD;
extern "C" void* __fastcall SetThemes(int* to, void*, const int* from) { ++g_calls[0]; *to = *from; return to; }
extern "C" void* __fastcall SetSurface(int* to, void*, const int* from) { ++g_calls[1]; *to = *from; return to; }
extern "C" void* __fastcall SetTexture(int* to, void*, const int* from) { ++g_calls[2]; *to = *from; return to; }
extern "C" void* __fastcall SetColours(int* to, void*, const int* from) { ++g_calls[3]; *to = *from; return to; }
extern "C" void __fastcall EndEntry(Entry* e) { CHECK(e->X != DEAD); e->X = DEAD; ++g_ended; }
//A 0082c980 SetThemes 12
//A 009f2e70 SetSurface 12
//A 009fa1c0 SetTexture 12
//A 0045baaa SetColours 12
//A 00642a60 EndEntry 4
extern "C" Entry* __fastcall Function(Vec* self, void*, Entry* first, Entry* last);
//OWN 16
static bool Is(const Entry* e, int k) { return e->X == k && e->Y == k + 1 && e->Themes[0] == k + 2 && e->Surface[0] == k + 3 && e->Texture[0] == k + 4 && e->Flag == k + 5 && e->Colours[0] == k + 6; }
int main()
{
    CHECK(sizeof(Entry) == 0x3C);
    for (int turn = 0; turn < 4000; ++turn) {
        int n = Random(12), from = Random(n + 1), to = from + Random(n - from + 1), i, key[12]; static Entry item[13]; memset(item, 0x5B, sizeof item); memset(g_calls, 0, sizeof g_calls); g_ended = 0;
        for (i = 0; i < n; ++i) { int k = key[i] = 0x10000 + Random(100000) * 8; Entry* e = &item[i]; e->X = k; e->Y = k + 1; e->Themes[0] = k + 2; e->Surface[0] = k + 3; e->Texture[0] = k + 4; e->Flag = k + 5; e->Colours[0] = k + 6; }
        Vec v = { (char*)item, (char*)(item + n), (char*)(item + 13) }; CHECK(Function(&v, 0, item + from, item + to) == item + from);
        int gone = to - from, left = n - gone; for (i = to; i < n; ++i) key[i - gone] = key[i];
        CHECK(v.First == (char*)item && v.Last == (char*)(item + left) && v.End == (char*)(item + 13) && g_ended == gone); for (i = 0; i < 4; ++i) CHECK(g_calls[i] == n - to);
        for (i = 0; i < left; ++i) CHECK(Is(&item[i], key[i]) && item[i].Themes[1] == 0x5B5B5B5B && item[i].Surface[1] == 0x5B5B5B5B); for (; i < n; ++i) CHECK(item[i].X == DEAD); CHECK(item[n].X == 0x5B5B5B5B);
    }
