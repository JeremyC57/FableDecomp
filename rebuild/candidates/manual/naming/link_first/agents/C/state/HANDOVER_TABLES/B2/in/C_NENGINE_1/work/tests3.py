WORN='''struct Text { const char* Chars; };
struct Thing_ { void** Table; long Refs; char Rest[0x14]; void* Manager; int Index; }; struct Def { void** Table; long Refs; char A[0x38]; long Covers; char B[0xC]; long Type; int Index; };
struct Entry { long DefIndex; bool Flag; }; static char g_self[0x50]; static Entry g_entries[3][8]; static Vec g_lists[3]; static int g_manager[2], g_world[0x40], g_strings;
static Thing_ g_things[6]; static Def g_defs[6]; static void* g_thingTable[32]; static void* g_defTable[8]; static long g_info[6][2]; static bool g_plain[6];
extern "C" void* __fastcall Manager(void* self) { CHECK(self == g_self); return g_manager; }
extern "C" void* __fastcall World(void* self) { CHECK(self == g_self); return g_world; }
extern "C" long __cdecl Frame() { return 0x123456; }
extern "C" Thing_** __fastcall GetThingDef(void* manager, void*, Thing_** result, long index) { CHECK(manager == g_manager && index > 0); int k = index - 100; if (k < 0 || k > 5) *result = 0; else { *result = &g_things[k]; ++g_things[k].Refs; } return result; }
extern "C" Def** __fastcall GetDefinition(void* manager, void*, Def** result, long index) { CHECK(manager == g_manager + 1 && index >= 200 && index < 206); *result = &g_defs[index - 200]; ++(*result)->Refs; return result; }
extern "C" Text* __fastcall MakeString(Text* self, void*, const char* text, long length) { CHECK(length == -1); self->Chars = text; ++g_strings; return self; }
extern "C" void __fastcall FreeString(Text* self) { CHECK(self->Chars != 0); self->Chars = 0; --g_strings; }
static long* __fastcall GetInfo(Thing_* t, void*, const Text* name) { CHECK(!strcmp(name->Chars, "CAppearanceModifierDef")); return g_plain[t->Index] ? 0 : g_info[t->Index]; }
static void __fastcall GoneThing(Thing_* t) { char b[20]; sprintf(b, "thing%d-gone", t->Index); Log(b); }
static void __fastcall GoneDef(Def* d) { char b[20]; sprintf(b, "def%d-gone", d->Index); Log(b); }
static void Wrong() { ++g_fails; printf("wrong slot\\n"); exit(1); }
ALT ?GetDefinitionManager@CTCBase@@ = Manager/0
ALT ?GetPDefFromGlobalIndex@CDefinitionManager@@QBE = GetThingDef/0
ALT ?GetPDefFromGlobalIndex@CDefinitionManager@@IAE = GetDefinition/0
ALT ??0CCharString@@QAE@PBDJ@Z = MakeString/0
ALT ??1CCharString@@QAE@XZ = FreeString/0
'''
FRAME='''ALT ?PeekWorld@CTCBase@@ = World/0
ALTD ?GetFrame@CWorld@@ = Frame
'''
SETUP='''static void Setup(long refs)                                     // refs: what others hold of every definition; 0 = the row's handles are the last
{
    int i; for (i = 0; i < 32; ++i) g_thingTable[i] = (void*)Wrong; for (i = 0; i < 8; ++i) g_defTable[i] = (void*)Wrong; g_thingTable[1] = (void*)GoneThing; g_thingTable[14] = (void*)GetInfo; g_defTable[1] = (void*)GoneDef;
    for (i = 0; i < 6; ++i) { g_things[i].Table = g_thingTable; g_things[i].Refs = refs; g_things[i].Manager = g_manager + 1; g_things[i].Index = i; g_defs[i].Table = g_defTable; g_defs[i].Refs = refs; g_defs[i].Index = i; g_defs[i].Type = 1; g_defs[i].Covers = 0; g_info[i][0] = 200 + i; g_info[i][1] = -1; g_plain[i] = false; }
    memset(g_self, 0x40, sizeof g_self); At<long>(g_self, 0x10) = 7; g_self[0x14] = 0x40; memset(g_entries, 0, sizeof g_entries); for (i = 0; i < 3; ++i) { g_lists[i].First = g_lists[i].Last = (char*)g_entries[i]; g_lists[i].End = (char*)(g_entries[i] + 8); } At<Vec>(g_self, 0x30).First = (char*)g_lists; At<Vec>(g_self, 0x30).Last = (char*)(g_lists + 3); Fresh();
}
static void Held(long refs) { for (int i = 0; i < 6; ++i) CHECK(g_things[i].Refs == refs && g_defs[i].Refs == refs); CHECK(g_strings == 0); }
static void Put(int list, const char* defs) { Entry* e = (Entry*)g_lists[list].First; for (; *defs; ++defs, ++e) { e->DefIndex = 100 + *defs - '0'; e->Flag = true; } g_lists[list].Last = (char*)e; }
static bool Is(int list, const char* defs) { Entry* e = (Entry*)g_lists[list].First; int n = (Entry*)g_lists[list].Last - e; if (n != (int)strlen(defs)) return false; for (int i = 0; i < n; ++i) if (e[i].DefIndex != 100 + defs[i] - '0' || *(unsigned char*)&e[i].Flag != 1) return false; return true; }
'''
T['00706370']=(('CTCHeroAttachableAppearanceModifiers::RemoveAppearanceModifier','Every entry of the definition leaves the list of its type, neighbours too; an index that is no thing or has no appearance definition only stamps the frame. With and without other holders of the definitions.'),0,MEM+WORN+FRAME+SETUP+'''
extern "C" void __fastcall Function(void* self, void*, long defIndex);
extern "C" char* __fastcall Erase(Vec* self, void*, char* position) { CHECK(position >= self->First && position < self->Last); memmove(position, position + 8, self->Last - position - 8); self->Last -= 8; Log("erase"); return position; }
ALT ?erase@ = Erase/0
int main()
{
    static const char* const before[] = { "", "3", "33", "1323", "3113", "124" }; static const char* const after[] = { "", "", "", "12", "11", "124" }; static const char* const erased[] = { "", "erase ", "erase erase ", "erase erase ", "erase erase ", "" };
    for (int type = 0; type < 3; ++type) for (int k = 0; k < 6; ++k) for (long refs = 0; refs < 3; refs += 2) for (int kind = 0; kind < 4; ++kind) {
        Setup(refs); for (int i = 0; i < 3; ++i) Put(i, before[k]); g_defs[3].Type = type; g_plain[3] = kind == 1; char want[80] = ""; if (!kind) strcat(want, erased[k]); if (!refs && !kind) strcat(want, "def3-gone "); if (!refs && kind < 2) strcat(want, "thing3-gone ");
        Poison(); Function(g_self, 0, kind == 2 ? 0 : kind == 3 ? 150 : 103); EXPECT(want); Held(refs); for (int j = 0; j < 3; ++j) CHECK(Is(j, j == type && !kind ? after[k] : before[k])); CHECK(At<long>(g_self, 0x10) == 0x123456 && g_self[0x14] == (kind ? 0x40 : 0x41));
    }
}
''')
T['007066a0']=(('CTCHeroAttachableAppearanceModifiers::RemoveAppearanceModifiersCoveringBodyArea','Six definitions with other areas, every type and many masks; what covers an area goes, for clothing not on the moustache bit alone; entries without a definition stay.'),0,MEM+WORN+FRAME+SETUP+'''
extern "C" void __fastcall Function(void* self, void*, long areas, int type);
extern "C" void __fastcall Remove(void* self, void*, long defIndex) { CHECK(self == g_self); char b[20]; sprintf(b, "remove%ld", defIndex - 100); Log(b); }
ALT ?RemoveAppearanceModifier@ = Remove/0
int main()
{
    static const long covers[] = { 0x100, 0x101, 0x10, 0, 0x180, 0x3 }; static const long areas[] = { 0, 1, 2, 0x10, 0x80, 0x100, 0x101, 0x180, 0x110, 0x1FF, 0x200 };
    for (int type = 0; type < 3; ++type) for (int a = 0; a < 11; ++a) for (int plain = -1; plain < 6; ++plain) for (long refs = 0; refs < 3; refs += 2) {
        Setup(refs); char want[300] = "", remove[200] = ""; const char* worn = "0123945"; Put(type, worn); if (plain >= 0) g_plain[plain] = true; for (int i = 0; i < 6; ++i) g_defs[i].Covers = covers[i];
        for (const char* p = worn; *p; ++p) { int d = *p - '0'; if (d > 5) continue; long c = covers[d] & areas[a]; if (d != plain && c && !(type == 2 && c == 0x100)) sprintf(remove + strlen(remove), "remove%d ", d); if (!refs) { if (d != plain) sprintf(want + strlen(want), "def%d-gone ", d); sprintf(want + strlen(want), "thing%d-gone ", d); } }
        strcat(want, remove); Poison(); Function(g_self, 0, areas[a], type); EXPECT(want); Held(refs); CHECK(Is(type, worn) && g_mallocs == g_frees); CHECK(At<long>(g_self, 0x10) == 0x123456 && g_self[0x14] == 0x40);
    }
}
''')
T['00706880']=(('CTCHeroAttachableAppearanceModifiers::AddAppearanceModifier','The entry goes to the end of the list of its type, in a full list through a new block; an index that is no thing or has no appearance definition only stamps the frame.'),0,MEM+WORN+FRAME+SETUP+'''
extern "C" void __fastcall Function(void* self, void*, long defIndex);
int main()
{
    static const char* const before[] = { "", "1", "12", "12451245" }; static const char* const after[] = { "3", "13", "123", "124512453" };
    for (int type = 0; type < 3; ++type) for (int k = 0; k < 4; ++k) for (int full = 0; full < 2; ++full) for (long refs = 0; refs < 3; refs += 2) for (int kind = 0; kind < 4; ++kind) {
        Setup(refs); for (int i = 0; i < 3; ++i) Put(i, before[k]); if (full || k == 3) for (int f = 0; f < 3; ++f) g_lists[f].End = g_lists[f].Last; g_defs[3].Type = type; g_plain[3] = kind == 1; char want[80] = ""; if (!refs && !kind) strcat(want, "def3-gone "); if (!refs && kind < 2) strcat(want, "thing3-gone ");
        Poison(); Function(g_self, 0, kind == 2 ? 0 : kind == 3 ? 150 : 103); EXPECT(want); Held(refs); for (int j = 0; j < 3; ++j) { CHECK(Is(j, j == type && !kind ? after[k] : before[k])); CHECK(g_lists[j].Last <= g_lists[j].End); } CHECK(At<long>(g_self, 0x10) == 0x123456 && g_self[0x14] == (kind ? 0x40 : 0x41)); CHECK(g_mallocs == (!kind && (full || k == 3)));
    }
}
''')
T['00706950']=(('CTCHeroAttachableAppearanceModifiers::AddAppearanceModifierWithReplace','First what covers the same areas is removed, then the entry goes to the end of its list; hair tells the message manager of the hair, the beard and the moustache it covers, the other types tell nothing.'),0,MEM+WORN+FRAME+SETUP+'''
extern "C" void __fastcall Function(void* self, void*, long defIndex);
extern "C" { long g_fps = 25; } static int g_messages;
extern "C" void __fastcall Covering(void* self, void*, long areas, int type) { CHECK(self == g_self); CHECK(g_self[0x14] == 0x40); char b[30]; sprintf(b, "clear%lx/%d", areas, type); Log(b); }
extern "C" void* __fastcall Message(void* manager, void*, int type, unsigned long life, const float* position, void* from, void* to, float a, float b, long extra) { CHECK(manager == &g_messages && life == 25 && position[0] == 0 && position[1] == 0 && position[2] == 0 && from == 0 && to == 0 && a == 0 && b == 0 && extra == 103); char t[30]; sprintf(t, "message%d", type); Log(t); return 0; }
ALT ?RemoveAppearanceModifiersCoveringBodyArea@ = Covering/0
ALT ?AddMessage@ = Message/0
ALT ?GetWorld@CTCBase@@ = World/0
ALTD ?ConstantFPS@ = g_fps
int main()
{
    static const long covers[] = { 0, 0x10, 0x80, 0x100, 0x190, 0x26F }; g_world[0x60 / 4] = (int)&g_messages;
    for (int type = 0; type < 3; ++type) for (int full = 0; full < 2; ++full) for (int c = 0; c < 6; ++c) for (long refs = 0; refs < 3; refs += 2) for (int kind = 0; kind < 4; ++kind) {
        Setup(refs); for (int i = 0; i < 3; ++i) { Put(i, "12"); if (full) g_lists[i].End = g_lists[i].Last; } g_defs[3].Type = type; g_defs[3].Covers = covers[c]; g_plain[3] = kind == 1; char want[160] = "";
        if (!kind) { sprintf(want, "clear%lx/%d ", covers[c], type); if (!type) { if (covers[c] & 0x10) strcat(want, "message57 "); if (covers[c] & 0x80) strcat(want, "message58 "); if (covers[c] & 0x100) strcat(want, "message59 "); } } if (!refs && !kind) strcat(want, "def3-gone "); if (!refs && kind < 2) strcat(want, "thing3-gone ");
        Poison(); Function(g_self, 0, kind == 2 ? 0 : kind == 3 ? 150 : 103); EXPECT(want); Held(refs); for (int j = 0; j < 3; ++j) { CHECK(Is(j, j == type && !kind ? "123" : "12")); CHECK(g_lists[j].Last <= g_lists[j].End); } CHECK(g_mallocs == (!kind && full)); CHECK(At<long>(g_self, 0x10) == 0x123456 && g_self[0x14] == (kind ? 0x40 : 0x41));
    }
}
''')
T['00706b50']=(('CTCHeroAttachableAppearanceModifiers::GetAppearanceModifierListWithCoversBodyAreaFlags','The returned list holds the indices of the worn modifiers of the type that cover one of the areas, in their order; the list inside is released.'),0,MEM+WORN+SETUP+'''
namespace std { struct __false_type { }; template<class T> class allocator; template<class T> struct _Const_traits; template<class T> struct _Nonconst_traits; template<class T, class R> struct _List_iterator { struct Node { Node* Next; Node* Prev; long Value; }* At; };
template<class T, class A> class list { public: template<class I> void _M_insert_dispatch(_List_iterator<T, _Nonconst_traits<T> > position, I first, I last, const __false_type&); }; }
typedef std::_List_iterator<long, std::_Const_traits<long> > ConstIt; typedef std::_List_iterator<long, std::_Nonconst_traits<long> > It; static It::Node g_nodes[16]; static int g_nodesUsed, g_insertions;
template<> template<> void std::list<long, std::allocator<long> >::_M_insert_dispatch<ConstIt>(It position, ConstIt first, ConstIt last, const std::__false_type& tag) { ++g_insertions; CHECK(&tag != 0 && position.At == position.At->Next); for (ConstIt::Node* c = first.At; c != last.At; c = c->Next) CHECK(c->Next->Prev == c && c->Prev->Next == c); for (ConstIt::Node* n = first.At; n != last.At; n = n->Next) { It::Node* m = &g_nodes[g_nodesUsed++]; m->Value = n->Value; m->Next = position.At; m->Prev = position.At->Prev; m->Prev->Next = m; m->Next->Prev = m; } }
extern "C" It::Node** __fastcall Function(void* self, void*, It::Node** result, long areas, int type);
DEF ??$_M_insert_dispatch@
int main()
{
    static const long covers[] = { 0x100, 0x101, 0x10, 0, 0x180, 0x3 }; static const long areas[] = { 0, 1, 2, 0x10, 0x80, 0x100, 0x1FF, 0x200 };
    for (int type = 0; type < 3; ++type) for (int a = 0; a < 8; ++a) for (int plain = -1; plain < 6; ++plain) for (long refs = 0; refs < 3; refs += 2) {
        Setup(refs); char want[300] = ""; const char* worn = "0123945"; Put(type, worn); if (plain >= 0) g_plain[plain] = true; long found[8]; int count = 0; for (int i = 0; i < 6; ++i) g_defs[i].Covers = covers[i];
        for (const char* p = worn; *p; ++p) { int d = *p - '0'; if (d > 5) continue; if (d != plain && (covers[d] & areas[a])) found[count++] = 100 + d; if (!refs) { if (d != plain) sprintf(want + strlen(want), "def%d-gone ", d); sprintf(want + strlen(want), "thing%d-gone ", d); } }
        It::Node* list = 0; g_nodesUsed = g_insertions = 0; Poison(); CHECK(Function(g_self, 0, &list, areas[a], type) == &list); EXPECT(want); Held(refs); CHECK(g_insertions == 1 && g_mallocs == count + 2 && g_frees == count + 1); for (int f = 0; f < g_frees; ++f) CHECK(g_freed[f] != list);
        It::Node* n = list->Next; for (int k = 0; k < count; ++k, n = n->Next) CHECK(n != list && n->Value == found[k]); CHECK(n == list && Is(type, worn));
    }
}
''')
TABLES='''extern "C" { extern void* g_table0[]; extern void* g_table12[]; extern void* g_component[]; }
#pragma comment(linker, "/alternatename:_g_table0=??_7CTCHeroAttachableAppearanceModifiers@@6BCTCBase@@@")
#pragma comment(linker, "/alternatename:_g_table12=??_7CTCHeroAttachableAppearanceModifiers@@6BCAGraphicAppearanceComponent@NGraphicAppearance@@@")
#pragma comment(linker, "/alternatename:_g_component=??_7CAGraphicAppearanceComponent@NGraphicAppearance@@6B@")
'''
T['00706d10']=(('CTCHeroAttachableAppearanceModifiers\' constructor','Base, both class tables, the numbers and lists cleared, the set with its own header node, three empty lists in one block; last the component is registered with the graphic appearance of the owner.'),0,MEM+'''static char g_thing[0x70], g_self[0x4C]; static int g_graphic;
extern "C" void* __fastcall Function(void* self, void*, void* owner);
'''+TABLES+'''extern "C" void* __fastcall Base(char* self, void*, void* owner) { CHECK(self == g_self && owner == g_thing); At<void*>(self, 4) = owner; Log("base"); return self; }
extern "C" void __fastcall Register(void* graphic, void*, char* component) { CHECK(graphic == &g_graphic && component == g_self + 0xC && At<void*>(component, 0) == g_table12); Log("register"); }
ALT ??0CTCBase@@ = Base/0
ALT ?RegisterComponent@ = Register/0
int main()
{
    memset(g_self, 0x5B, sizeof g_self); At<void*>(g_thing, 0x64) = &g_graphic; Fresh(); Poison(); CHECK(Function(g_self, 0, g_thing) == g_self); EXPECT("base register "); CHECK(g_mallocs == 2 && g_frees == 0);
    CHECK(At<void*>(g_self, 0) == g_table0 && At<long>(g_self, 0x10) == 0 && g_self[0x14] == 0x58); int i; for (i = 0x18; i < 0x24; i += 4) CHECK(At<long>(g_self, i) == 0); for (i = 0x3C; i < 0x48; i += 4) CHECK(At<long>(g_self, i) == 0); CHECK(At<long>(g_self, 0x48) == 0x5B5B5B5B);
    char* head = At<char*>(g_self, 0x24); CHECK(head[0] == 0 && At<void*>(head, 4) == 0 && At<void*>(head, 8) == head && At<void*>(head, 0xC) == head && At<long>(g_self, 0x28) == 0);
    Vec v = At<Vec>(g_self, 0x30); CHECK(v.Last == v.First + 36 && v.End == v.Last && v.First != head); for (i = 0; i < 9; ++i) CHECK(((long*)v.First)[i] == 0);
}
''')
GONE='''static char g_thing[0xA0], g_self[0x4C], g_head[0x14], g_node[0x14]; static int g_graphic, g_sets; static char g_blocks[5][16];
'''+TABLES+'''class CTCHeroAttachableAppearanceModifiers { public: class CModifierGraphic; }; typedef CTCHeroAttachableAppearanceModifiers::CModifierGraphic Graphic;
namespace std { struct __false_type { }; template<class I> void __fastcall __destroy_aux(I, I, const __false_type&); }
template<> void __fastcall std::__destroy_aux(Graphic* first, Graphic* last, const std::__false_type& tag) { CHECK(first == (Graphic*)g_blocks[0] && last == (Graphic*)(g_blocks[0] + 9) && &tag != 0); Log("graphics"); }
DEF ??$__destroy_aux@
extern "C" void __fastcall Unregister(void* graphic, void*, char* component) { CHECK(graphic == &g_graphic && component == g_self + 0xC && At<void*>(g_self, 0) == g_table0 && At<void*>(component, 0) == g_table12); Log("unregister"); }
extern "C" void __fastcall Lists(char* lists) { CHECK(lists == g_self + 0x30); Log("lists"); }
extern "C" void __fastcall Base(char* self) { CHECK(self == g_self && At<void*>(self, 0xC) == g_component); Log("base"); }
extern "C" void __fastcall FreeString(void*) { ++g_sets; }
ALT ?UnregisterComponent@ = Unregister/0
ALT ??1?$vector@V?$vector@ = Lists/0
ALT ??1CTCBase@@ = Base/0
ALT ??1CCharString@@QAE@XZ = FreeString/0
static void SetUp(bool dead, bool blocks) { memset(g_self, 0, sizeof g_self); At<void*>(g_self, 4) = g_thing; At<void*>(g_thing, 0x64) = &g_graphic; g_thing[0x91] = dead ? 0x5B : 0x5A; At<char*>(g_self, 0x3C) = g_blocks[0]; At<char*>(g_self, 0x40) = g_blocks[0] + 9; if (blocks) At<char*>(g_self, 0x18) = g_blocks[1];
    At<char*>(g_self, 0x24) = g_head; At<char*>(g_head, 8) = At<char*>(g_head, 0xC) = g_head; Fresh(); g_sets = 0; if (blocks) { char* n = g_node; memset(n, 0, 0x14); At<char*>(g_head, 4) = At<char*>(g_head, 8) = At<char*>(g_head, 0xC) = n; At<char*>(n, 4) = g_head; At<long>(g_self, 0x28) = 1; } }
static void Released(bool blocks) { CHECK(g_frees == (blocks ? 4 : 2) && g_sets == (blocks ? 1 : 0)); if (blocks) CHECK(g_freed[0] == g_blocks[0] && g_freed[1] == g_node && g_freed[2] == g_head && g_freed[3] == g_blocks[1]); else CHECK(g_freed[0] == g_blocks[0] && g_freed[1] == g_head); CHECK(At<char*>(g_head, 8) == g_head && At<char*>(g_head, 0xC) == g_head && At<char*>(g_head, 4) == 0 && At<long>(g_self, 0x28) == 0); }
'''
T['00706e00']=(('CTCHeroAttachableAppearanceModifiers\' destructor','A living owner\'s graphic appearance loses the component; then the members go last to first, each block freed once, and the base.'),0,MEM+GONE+'''
extern "C" void __fastcall Function(void* self);
int main()
{
    for (int dead = 0; dead < 2; ++dead) for (int blocks = 0; blocks < 2; ++blocks) { SetUp(dead != 0, blocks != 0); Poison(); Function(g_self); EXPECT(dead ? "graphics lists base " : "unregister graphics lists base "); Released(blocks != 0); }
    SetUp(false, false); At<char*>(g_self, 0x24) = 0; At<char*>(g_self, 0x3C) = g_blocks[0]; Poison(); Function(g_self); EXPECT("unregister graphics lists base "); CHECK(g_frees == 1);
}
''')
T['00709970']=(('CTCHeroAttachableAppearanceModifiers\' scalar deleting destructor','The destructor runs in full; the object goes to operator delete only with bit 0 of the flags; the object is the answer.'),0,MEM+GONE+'''
extern "C" void* __fastcall Function(void* self, void*, unsigned int flags);
void __cdecl operator delete(void* p) { CHECK(p == g_self); Log("delete"); }
int main()
{
    for (unsigned int flags = 0; flags < 5; ++flags) { SetUp(false, true); Poison(); CHECK(Function(g_self, 0, flags) == g_self); EXPECT(flags & 1 ? "unregister graphics lists base delete " : "unregister graphics lists base "); Released(true); }
}
''')
T['00706ec0']=(('CTCHeroAttachableAppearanceModifiers::Copy','The lists of the other component are assigned, the change is flagged, the frame stamped.'),0,POISON+'''static char g_self[0x50], g_other[0x50]; static int g_world, g_copies;
extern "C" void __fastcall Function(void* self, void*, void* other);
extern "C" void* __fastcall Assign(void* self, void*, void* x) { ++g_copies; CHECK(self == g_self + 0x30 && x == g_other + 0x30); return self; }
extern "C" void* __fastcall World(void* self) { CHECK(self == g_self); return &g_world; }
extern "C" long __cdecl Frame() { return 0x123456; }
ALT ??4?$vector@ = Assign/0
ALT ?PeekWorld@CTCBase@@ = World/0
ALTD ?GetFrame@CWorld@@ = Frame
int main()
{
    g_self[0x14] = 0x40; Poison(); Function(g_self, 0, g_other); CHECK(g_copies == 1 && g_self[0x14] == 0x41 && At<long>(g_self, 0x10) == 0x123456); CHECK(g_other[0x14] == 0 && At<long>(g_other, 0x10) == 0);
}
''')
T['00708600']=(('std::vector<CModifierEntry>::erase(iterator)','Every place in lists of one to five entries: the entries behind move down, the end goes back by one, the place is the answer.'),0,POISON+'''struct Entry { long DefIndex; long Flag; }; struct Vec { Entry* First; Entry* Last; Entry* End; };
extern "C" Entry* __fastcall Function(Vec* self, void*, Entry* position);
int main()
{
    for (int n = 1; n < 6; ++n) for (int at = 0; at < n; ++at) {
        Entry e[6]; int i; for (i = 0; i < 6; ++i) { e[i].DefIndex = i; e[i].Flag = 50 + i; } Vec v = { e, e + n, e + 6 }; Poison(); CHECK(Function(&v, 0, e + at) == e + at); CHECK(v.First == e && v.Last == e + n - 1 && v.End == e + 6);
        for (i = 0; i < 6; ++i) if (i != n - 1) { int w = i >= at && i < n - 1 ? i + 1 : i; CHECK(e[i].DefIndex == w && e[i].Flag == 50 + w); }
    }
}
''')
MODV='''class CTCHeroAttachableAppearanceModifiers { public: class CModifierEntry; }; namespace std { struct __false_type { }; struct random_access_iterator_tag { }; template<class T> class allocator; template<class T, class A> class vector { public: void* First; void* Last; void* End; protected: template<class I> T* _M_allocate_and_copy(unsigned int n, I first, I last); }; }
typedef std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry, std::allocator<CTCHeroAttachableAppearanceModifiers::CModifierEntry> > Inner;
'''
CTORV='''static int g_copies; extern "C" Vec* __fastcall CopyList(Vec* self, void*, const Vec* x) { ++g_copies; self->First = x->First + 1; self->Last = x->Last; self->End = x->Last; return self; }
ALT ??0?$vector@VCModifierEntry@ = CopyList/0
'''
T['00709030']=(('std::__uninitialized_copy over vector<CModifierEntry>','Every list is copy-constructed in its place, in order; the end is the answer.'),0,POISON+'''struct Vec { char* First; char* Last; char* End; };
extern "C" Vec* __fastcall Function(const Vec* first, const Vec* last, Vec* result, const void* tag);
'''+CTORV+'''int main()
{
    for (int n = 0; n < 5; ++n) { Vec a[5], b[5]; int i; for (i = 0; i < 5; ++i) { a[i].First = (char*)(100 * i); a[i].Last = (char*)(100 * i + 9); b[i].First = (char*)7; } g_copies = 0; Poison(); CHECK(Function(a, a + n, b, 0) == b + n); CHECK(g_copies == n); for (i = 0; i < 5; ++i) CHECK(b[i].First == (i < n ? a[i].First + 1 : (char*)7)); }
}
''')
T['00709090']=(('std::__copy over vector<CModifierEntry>','Every list is assigned in its place, first to last; the end is the answer.'),0,POISON+'''struct Vec { char* First; char* Last; char* End; };
extern "C" Vec* __fastcall Function(const Vec* first, const Vec* last, Vec* result, const void* tag, int* distance);
static int g_copies; extern "C" Vec* __fastcall Assign(Vec* self, void*, const Vec* x) { ++g_copies; self->First = x->First + 1; return self; }
ALT ??4?$vector@VCModifierEntry@ = Assign/0
int main()
{
    for (int n = -1; n < 5; ++n) { Vec a[5], b[5]; int i; for (i = 0; i < 5; ++i) { a[i].First = (char*)(100 * i); b[i].First = (char*)7; } g_copies = 0; Poison(); CHECK(Function(a, a + n, b, 0, 0) == b + (n > 0 ? n : 0)); CHECK(g_copies == (n > 0 ? n : 0)); for (i = 0; i < 5; ++i) CHECK(b[i].First == (i < n ? a[i].First + 1 : (char*)7)); }
}
''')
T['007092b0']=(('std::vector<vector<CModifierEntry> >::_M_allocate_and_copy','A block for n lists of 12 bytes and a copy of each list; without elements nothing is allocated.'),0,MEM+'''
extern "C" Vec* __fastcall Function(void* self, void*, unsigned int n, const Vec* first, const Vec* last);
'''+CTORV+'''int main()
{
    for (int n = 0; n < 5; ++n) for (int more = 0; more < 2; ++more) { Vec a[5]; int i; for (i = 0; i < 5; ++i) { a[i].First = (char*)(100 * i); a[i].Last = (char*)(100 * i + 9); } int room = n + more; g_copies = 0; Fresh(); Poison(); Vec* p = Function(0, 0, room, a, a + n); CHECK(g_mallocs == (room != 0) && g_size == 12u * room && g_copies == n); CHECK(room ? (char*)p == g_heap + 0x4000 : p == 0); for (i = 0; i < n; ++i) CHECK(p[i].First == a[i].First + 1); }
}
''')
T['007093c0']=(('std::vector<vector<CModifierEntry> >::vector(size_type)','n empty lists in one block; none for zero.'),0,MEM+'''
extern "C" Vec* __fastcall Function(Vec* self, void*, unsigned int n);
int main()
{
    for (unsigned int n = 0; n < 6; ++n) { Vec v = { (char*)1, (char*)2, (char*)3 }; Fresh(); Poison(); CHECK(Function(&v, 0, n) == &v); CHECK(g_mallocs == (n != 0) && g_size == 12 * n && g_frees == 0); CHECK(v.First == (n ? g_heap + 0x4000 : 0) && v.Last == v.First + 12 * n && v.End == v.Last); for (unsigned int i = 0; i < 3 * n; ++i) CHECK(((long*)v.First)[i] == 0); }
}
''')
def destroy(first,call,own): return MEM+'''
extern "C" void __fastcall Function(%s);
int main()
{
    static char blocks[5][8];
    for (int n = 0; n < 5; ++n) for (int mask = 0; mask < 32; ++mask) { Vec a[5]; int i, count = 0; char* want[8]; for (i = 0; i < 5; ++i) { a[i].First = mask >> i & 1 ? blocks[i] : 0; a[i].Last = a[i].End = (char*)3; if (i < n && a[i].First) want[count++] = a[i].First; } %sFresh(); Poison(); %s CHECK(g_frees == count); for (i = 0; i < count; ++i) CHECK(g_freed[i] == want[i]); }%s
}
'''%(first,'want[count++] = (char*)a; Vec v = { (char*)a, (char*)(a + n), (char*)(a + 5) }; ' if own else '',call,'\n    Vec e = { 0, 0, 0 }; Fresh(); Poison(); Function(&e); CHECK(g_frees == 0);' if own else '')
T['007094d0']=(('std::_Destroy over vector<CModifierEntry>','Up to four lists with and without a block: every block is freed once, in order.'),0,destroy('Vec* first, Vec* last','Function(a, a + n);',False))
T['00709510']=(('std::vector<vector<CModifierEntry> >::_M_clear()','Up to four lists with and without a block: every block is freed once, in order, the own block last; an empty vector frees nothing.'),0,destroy('Vec* self','Function(&v);',True))
T['00709580']=(('std::vector<vector<CModifierEntry> >::~vector()','Up to four lists with and without a block: every block is freed once, in order, the own block last; an empty vector frees nothing.'),0,destroy('Vec* self','Function(&v);',True))
T['00709660']=(('std::vector<vector<CModifierEntry> >::operator=','Growing takes a new block, then clears the old one; else live lists are assigned and the rest is freed or constructed. All sizes from 0 to 4 on both sides, and x = x.'),0,MEM+MODV+'''
extern "C" Vec* __fastcall Function(Vec* self, void*, const Vec* x);
static Vec g_new[5];
template<> template<> Inner* std::vector<Inner, std::allocator<Inner> >::_M_allocate_and_copy<const Inner*>(unsigned int n, const Inner* first, const Inner* last) { int count = last - first; CHECK(n == (unsigned int)count); Log("allocate"); for (int i = 0; i < count; ++i) { g_new[i].First = (char*)first[i].First; } return (Inner*)g_new; }
extern "C" void __fastcall Clear(Vec* self) { Log("clear"); }
static int g_assigned, g_constructed;
extern "C" Vec* __fastcall Assign(Vec* self, void*, const Vec* x) { ++g_assigned; self->First = x->First; return self; }
extern "C" Vec* __fastcall Construct(Vec* self, void*, const Vec* x) { ++g_constructed; self->First = x->First; return self; }
DEF ??$_M_allocate_and_copy@
ALT ?_M_clear@ = Clear/0
ALT ??4?$vector@VCModifierEntry@ = Assign/0
ALT ??0?$vector@VCModifierEntry@ = Construct/0
int main()
{
    for (int have = 0; have <= 4; ++have) for (int room = have; room <= 4; ++room) for (int n = 0; n <= 4; ++n) {
        Vec a[5], b[5]; int i; for (i = 0; i < 5; ++i) { a[i].First = (char*)(10 + i); b[i].First = (char*)(20 + i); } Vec v = { (char*)a, (char*)(a + have), (char*)(a + room) }, x = { (char*)b, (char*)(b + n), (char*)(b + 5) }; Fresh(); g_assigned = g_constructed = 0;
        Poison(); CHECK(Function(&v, 0, &x) == &v); EXPECT(n > room ? "allocate clear " : ""); CHECK(v.First == (n > room ? (char*)g_new : (char*)a) && v.Last == v.First + 12 * n && v.End == (n > room ? v.First + 12 * n : (char*)(a + room))); for (i = 0; i < n; ++i) CHECK(((Vec*)v.First)[i].First == (char*)(20 + i));
        int over = n > room ? 0 : have < n ? have : n; CHECK(g_assigned == over && g_constructed == (n > room ? 0 : n - over)); int gone = n <= room && have > n ? have - n : 0; CHECK(g_frees == gone); for (i = 0; i < gone; ++i) CHECK(g_freed[i] == (char*)(10 + n + i));
    }
    Vec v = { (char*)0x10, (char*)0x28, (char*)0x28 }; g_assigned = g_frees = 0; CHECK(Function(&v, 0, &v) == &v); EXPECT(""); CHECK(v.First == (char*)0x10 && v.Last == (char*)0x28 && g_assigned + g_frees == 0);
}
''')
