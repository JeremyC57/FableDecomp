//T CTCQuestCompletionUI::Activate looks up every trophy with CDefinitionManager::GetDef<CThingObjectDef>: the definition of the index goes into the pointer, counted; the one before is let go; no definition, no change
struct Definition { void** Table; int Count; int Old; }; static Definition g_def[4]; static int g_deleted, g_asked; static char g_manager[4];
extern "C" void __fastcall Deleted(Definition* d) { CHECK(d->Count == 0); ++g_deleted; }
extern "C" Definition** __fastcall Lookup(void* self, void*, Definition** result, long index) { CHECK(self == g_manager && index > 0); ++g_asked; Definition* d = index < 5 ? &g_def[index - 1] : 0; if (d) ++d->Count; *result = d; return result; }
//A 009ad9e0 Lookup 16
extern "C" int __fastcall GetDef(const void* manager, void*, long index, Definition** out);
//X 0042b040 GetDef 16
int main()
{
    static void* table[2] = { 0, (void*)Deleted }; int i;
    for (int turn = 0; turn < 20000; ++turn) {
        for (i = 0; i < 4; ++i) { g_def[i].Table = table; g_def[i].Count = g_def[i].Old = Random(3); } g_deleted = g_asked = 0; int held = Random(5), index = Random(9) - 2; Definition *out = held ? &g_def[held - 1] : 0, *was = out; if (was) { ++was->Count; ++was->Old; }
        Definition* d = index > 0 && index < 5 ? &g_def[index - 1] : 0; if (d && !d->Count) d->Count = d->Old = 1; int got = GetDef(g_manager, 0, index, &out) & 0xFF;
        CHECK((got != 0) == (d != 0) && g_asked == (index > 0) && out == (d ? d : was)); if (d && was != d) { ++d->Old; if (was) --was->Old; }
        for (i = 0; i < 4; ++i) CHECK(g_def[i].Count == g_def[i].Old); CHECK(g_deleted == (d && was && was != d && was->Count == 0));
    }
