//T CCreatureAction_InterruptableMidAttackAutoTurn: the constructor hands creature, the thing it attacks to its base and keeps position, target and definition; the deleting destructor lets the target go, runs the destructor of CCombatActionBase once and frees the block once
//P heap pointer
struct Definition { void** Table; int Count; }; static Definition g_old, g_new; static int g_begun, g_ended, g_deleted; static char g_creature[4], g_victim[4], *g_self;
extern "C" void __fastcall DeleteDefinition(Definition* d) { CHECK(d->Count == 0); ++g_deleted; }
extern "C" void* __fastcall BaseBegin(char* self, void*, void* creature, void* thing, int kind, const int* sound) { CHECK(self == g_self && creature == g_creature && thing == g_victim && kind == 0x96 && sound[0] == 0 && sound[1] == 0); ++g_begun; return self; }
extern "C" void __fastcall BaseEnd(char* self) { CHECK(self == g_self && At<Control*>(self, 0x124) == DEAD && SizeOf(self)); ++g_ended; }
//A 00857f30 BaseBegin 24
//A 0062e900 BaseEnd 4
extern "C" char* __fastcall Function(char* self, void*, void* creature, void* thing, void* target, const float* position, Definition** definition); extern "C" void* __fastcall Remove(char* self, void*, int flags);
//OWN 28
//X 0087e5c0 Remove 12
int main()
{
    static void* table[2] = { 0, (void*)DeleteDefinition };
    for (int turn = 0; turn < 600; ++turn) {
        Fresh(); FreshHeap(); g_begun = g_ended = g_deleted = 0; char* self = g_self = (char*)malloc(0x12C); int held = Random(4), other = Random(3), k = Random(9) - 1; g_old.Table = g_new.Table = table; g_old.Count = 1 + Random(2); g_new.Count = 1 + Random(3); int o = g_old.Count, w = g_new.Count;
        At<Definition*>(self, 0xB8) = held == 0 ? 0 : held == 1 ? &g_new : &g_old; if (held == 1) { ++g_new.Count; } float position[3] = { (float)Random(1000), (float)Random(1000), 0.5f }; Definition* d = other ? &g_new : 0;
        CHECK(Function(self, 0, g_creature, g_victim, ItemOf(k), position, &d) == self && g_begun == 1 && !g_ended); CHECK(!memcmp(self + 0x114, position, 12) && At<unsigned char>(self, 0x128) == 0 && Holds(&At<Pointer>(self, 0x120), k) && (k < 0 || g_controls[k].Count == 1));
        CHECK(At<Definition*>(self, 0xB8) == d && g_new.Count == w + (d != 0) && g_old.Count == o - (held > 1) && g_deleted == (held > 1 && o == 1));
        int flags = Random(2), before = g_frees; CHECK(Remove(self, 0, flags) == self && g_ended == 1 && g_frees == before + flags); for (int i = 0; i < 8; ++i) CHECK(g_controls[i].Count == 0); if (!flags) free(self); HeapIsEmpty();
    }
