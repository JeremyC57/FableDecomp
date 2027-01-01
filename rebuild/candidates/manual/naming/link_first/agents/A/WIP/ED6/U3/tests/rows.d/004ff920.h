//T CWorldMap::Update sets the things near the camera moving through CThingSearchTools::ForEachInRoughArea<CThingPhysical>: every live thing of the area once, in the order of the cells; true if one call said so
//P heap maps
struct Thing { char Head[0x6C]; unsigned char State; char Rest[3]; }; static Thing g_things[THINGS]; static int g_called[THINGS], g_calls, g_answer[THINGS];
extern "C" bool __fastcall Each(Thing* t) { int i = t - g_things; CHECK(i >= 0 && i < THINGS && g_calls < THINGS); g_called[g_calls++] = i; return g_answer[i] != 0; }
typedef bool (__fastcall *Call)(Thing*); extern "C" int __fastcall ForEach(const void* tools, void*, const Box* area, const void* filter, const Call* call);
//X 00518130 ForEach 20
int main()
{
    CHECK(sizeof(Entry) == 0x50 && sizeof(Size) == 20 && sizeof(Grid) == 12); int all = 0; static const Call call = Each;
    for (int turn = 0; turn < 6000; ++turn) {
        for (int i = 0; i < THINGS; ++i) { g_things[i].State = (unsigned char)(Random(3) ? Random(256) | 3 : Random(256)); g_answer[i] = Random(8) == 0; } NewMaps((char*)g_things, sizeof(Thing)); Box b = NewBox(); g_box = &b; int order[THINGS], n = Search(&b, order), m = 0, want = 0; unsigned int search = g_search, lookups = g_lookups; g_calls = 0;
        int got = ForEach(&g_tools, 0, &b, 0, &call) & 0xFF; for (int k = 0; k < n; ++k) if ((g_things[order[k]].State & 3) == 3) { CHECK(m < g_calls && g_called[m] == order[k]); ++m; want |= g_answer[order[k]]; }
        CHECK(m == g_calls && got == want && g_search == search + 1 && g_lookups == lookups + 1 && g_scanned == 0 && g_tools.Found.Last == g_tools.Found.First); all += m; if (g_fails > 10) break;
    }
    CHECK(all > 4000);
