//T CAIStateGroup_HoverHornetQueen::SetUpCirclePoints finds its markers with CThingSearchTools::GetPFirstThingInRoughArea<CThing>: the first thing of the area with the script name, each looked at once; false and nothing written without one
//P heap maps
static int g_things[THINGS], g_calls; static char g_filter[4];
extern "C" int __fastcall HasName(const void* filter, void*, const int* thing) { CHECK(filter == g_filter && thing >= g_things && thing < g_things + THINGS); ++g_calls; return *thing | 0x3300; }
//A 006a7e30 HasName 12
extern "C" int __fastcall First(const void* tools, void*, const Box* area, const void* filter, int** out);
//X 007fd110 First 20
int main()
{
    int found = 0, none = 0;
    for (int turn = 0; turn < 6000; ++turn) {
        for (int i = 0; i < THINGS; ++i) g_things[i] = Random(4) == 0; NewMaps((char*)g_things, sizeof(int)); Box b = NewBox(); g_box = &b; int order[THINGS], n = Search(&b, order), k = 0; unsigned int search = g_search, lookups = g_lookups; g_calls = 0; while (k < n && !g_things[order[k]]) ++k;
        int mark, *out = &mark, got = First(&g_tools, 0, &b, g_filter, &out) & 0xFF; CHECK(got == (k < n) && out == (k < n ? &g_things[order[k]] : &mark) && g_calls == (k < n ? k + 1 : n) && g_search == search + 1 && g_lookups == lookups + 1 && g_scanned == 0 && (got || g_tools.Found.Last == g_tools.Found.First)); if (got) ++found; else ++none; if (g_fails > 10) break;
    }
    CHECK(found > 1000 && none > 1000);
