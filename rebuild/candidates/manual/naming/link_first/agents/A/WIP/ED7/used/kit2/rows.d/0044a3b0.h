//T CPlayerManager::CPlayerManager: the four script names go into a list that grows from nothing, every name counted once
//P heap string grow_text
static int g_bases; extern "C" void* __fastcall BaseNew(void* p) { ++g_bases; return p; }
//A 0099a2f0 BaseNew 4
extern "C" void* __fastcall Function(void* self, void*, void* component, const void* definitions);
//OWN 16
//X 00433530 Grow 28
int main()
{
    for (int turn = 0; turn < 20; ++turn) {
        char self[0x30]; int a, b; memset(self, 0x5B, sizeof self); FreshHeap(); g_strings = g_bases = 0; CHECK(Function(self, 0, &a, &b) == self && g_bases == 1); CHECK(At<void*>(self, 4) == &a && At<void*>(self, 8) == &b && !At<int>(self, 0xC) && !At<int>(self, 0x10) && !At<int>(self, 0x14));
        Vec* v = &At<Vec>(self, 0x20); CHECK(Length(v) == 4 && v->End == v->Last && SizeOf(v->First) == 16 && g_strings == 4 && g_mallocs == 3 && g_frees == 2);        // room for 1, 2, 4
        for (int i = 0; i < 4; ++i) { char want[32]; sprintf(want, "hero_swap_%d.tng", i + 1); CHECK(!strcmp(At<Str>(v->First, 4 * i).Text, want)); } Drop(v); CHECK(g_strings == 0); HeapIsEmpty();
    }
    GrowthTest();
