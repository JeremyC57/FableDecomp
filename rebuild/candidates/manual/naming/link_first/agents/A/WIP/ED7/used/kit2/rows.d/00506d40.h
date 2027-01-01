//T CWorldMap::LoadRegionGraph: reads the graph text from the misc folder; a graph that goes releases every connection node it counts and frees its own table
//P heap string file
struct Info { int Count; void (__fastcall *Delete)(void*); void* Object; }; struct Entry { int Key; void* Node; Info* Count; }; struct Graph { Entry *First, *Last, *End; char Compare, Dirty; };
static bool g_exists; static int g_nodes, g_inits; static char g_world[0x60]; static const char* const g_misc = "misc";
extern "C" Str* __fastcall MiscDir(Str* result) { StrMake(result, 0, g_misc, 0); return result; }
//A 0041a0a0 MiscDir 4
extern "C" Str* __fastcall Plus(Str* result, const Str* a, const Str* b) { CHECK(a->Text == g_misc); StrMake(result, 0, b->Text, 0); return result; }
//A 0099be70 Plus 12
extern "C" bool __fastcall Exists(const Str* name) { CHECK(name->Text == g_text[3]); return g_exists; }
//A 00999230 Exists 4
extern "C" void __fastcall LoadText(Str* s, void*, void* file, void* process, long length) { CHECK(g_files == 1 && process == 0 && length == -1); s->Text = "graph"; }
//A 0099f2e0 LoadText 20
extern "C" void __fastcall InitGraph(Graph* g, void*, const Str* text, void* world) { CHECK(world == g_world && !strcmp(text->Text, "graph")); ++g_inits; }
//A 00828710 InitGraph 16
extern "C" void __fastcall Function(void* self, void*, const Str* name);
//OWN 12
static void __fastcall EndNode(void* node) { CHECK(SizeOf(node) == 20); --g_nodes; free(node); }
static Info* NewNode(Entry* e, int key) { e->Key = key; e->Node = malloc(20); ++g_nodes; Info* i = e->Count = (Info*)malloc(12); i->Count = 1; i->Delete = EndNode; i->Object = e->Node; return i; }
int main()
{
    for (int turn = 0; turn < 300; ++turn) {
        Str name; FreshHeap(); g_strings = 0; StrMake(&name, 0, g_text[3], 0); Graph old; memset(&old, 0, sizeof old); g_exists = turn % 5 != 0; bool have = turn % 3 == 0; memset(g_world, 0, sizeof g_world); g_inits = 0;
        if (have) { At<void*>(g_world, 0x44) = &old; }
        Function(g_world, 0, &name); CHECK(g_strings == 1 && g_files == 0 && g_inits == (g_exists ? 1 : 0)); CHECK(!g_exists || g_file_name == g_text[3]);
        if (have || !g_exists) { CHECK(At<void*>(g_world, 0x44) == (have ? &old : 0) && g_mallocs == 0); HeapIsEmpty(); continue; }
        Graph* g = At<Graph*>(g_world, 0x44); Info* info = At<Info*>(g_world, 0x48); CHECK(SizeOf(g) == 16 && SizeOf(info) == 12 && info->Count == 1 && info->Object == g); CHECK(!g->First && !g->Last && !g->End && !g->Dirty);
        int n = Random(6), i; Info* kept = 0; Entry* table = n ? (Entry*)malloc(12 * (n + 1)) : 0; g->First = table; g->Last = table + n; g->End = table + n + (n != 0); g_nodes = 0;
        for (i = 0; i < n; ++i) { Info* q = NewNode(&table[i], i); if (i == n / 2) { ++q->Count; kept = q; } } if (n > 2) { free(table[0].Node); --g_nodes; free(table[0].Count); table[0].Node = 0; table[0].Count = 0; }      // one node has a second owner, one entry is empty
        info->Delete(info->Object); CHECK(SizeOf(g) == 0 && (!n || SizeOf(table) == 0) && g_nodes == (kept ? 1 : 0)); if (kept) { CHECK(kept->Count == 1); if (kept->Count == 1) kept->Delete(kept->Object); free(kept); } free(info); HeapIsEmpty();
    }
