FREED='Blocks of 8 MB: the memory of the process ends if one of them is not given back.'
T['0047d6f2']=(('CTCInGameMenu::IsSaveMenuReceivingInput() const -- whether a child "COMPONENT_SAVE" of a component goes to state 3','Up to three components with up to three children, null ones among them; every list that was filled is emptied again.'),4,'''
extern "C" bool __fastcall Function(const void* self);
struct Node { Node *next, *prev; void* component; }; struct Child { void** table; long state; };
static void *g_table[0x60], *g_childTable[0x60]; static struct Component { void** table; int index; } g_component[3]; static Child g_child[3][3]; static void* g_list[3]; static unsigned char g_menu[0x100]; static int g_fill, g_lists, g_cleared, g_open; static char g_shape[3][4];
static void __stdcall Wrong() { CHECK(!"wrong slot"); }
static long __fastcall State(Child* self) { CHECK(self->table == g_childTable); return self->state; }
static void __fastcall Find(Component* self, void*, long name, Node** list) { CHECK(name == 0x1234 && self->table == g_table && (*list)->next == *list && (*list)->prev == *list); ++g_lists; ++g_open; Node* head = *list;
    for (const char* s = g_shape[self->index]; *s; ++s) { Node* node = new Node; int k = s - g_shape[self->index]; node->component = *s == '0' ? 0 : &g_child[self->index][k]; g_child[self->index][k].table = g_childTable; g_child[self->index][k].state = *s - '0'; node->next = head; node->prev = head->prev; head->prev->next = node; head->prev = node; } }
extern "C" void* __fastcall Name(long* self, void*, const char* text, long length) { CHECK(!strcmp(text, "COMPONENT_SAVE") && length == -1); *self = 0x1234; return self; }
extern "C" void __fastcall Clear(Node** list) { ++g_cleared; --g_open; Node *head = *list, *node = head->next; while (node != head) { Node* next = node->next; delete node; node = next; } head->next = head->prev = head; }
ALT ??0CCharString@@QAE@PBDJ@Z = Name/16
ALT ?clear@?$_List_base@PAVCComponent@NUISystem@@ = Clear/4
int main()
{
    static const char* shapes[] = { "", "1", "3", "0", "03", "13", "20", "123", "000", "214", "030" }; int i, a, b, c; for (i = 0; i < 0x60; ++i) g_table[i] = g_childTable[i] = (void*)Wrong; g_table[5] = (void*)Find; g_childTable[0x57] = (void*)State;
    for (i = 0; i < 3; ++i) { g_component[i].table = g_table; g_component[i].index = i; g_list[i] = &g_component[i]; } At<void**>(g_menu, 0x58) = g_list;
    for (int count = 0; count <= 3; ++count) for (a = 0; a < 11; ++a) for (b = 0; b < 11; ++b) for (c = 0; c < 11; ++c) {
        strcpy(g_shape[0], shapes[a]); strcpy(g_shape[1], shapes[b]); strcpy(g_shape[2], shapes[c]); At<void**>(g_menu, 0x5C) = g_list + count; g_lists = g_cleared = 0; int want = -1; for (i = 0; i < count && want < 0; ++i) if (strchr(g_shape[i], '3')) want = i;
        Dirty(); CHECK(Function(g_menu) == (want >= 0)); CHECK(g_lists == (want >= 0 ? want + 1 : count) && g_cleared == g_lists && !g_open);
    }
}
''')
def REMOVE(r,title,first,sig,n,call,want_ret,offs,key):
    T[r]=((title,'Four entries; dead, empty and foreign ones are passed over, the later entries move up and the last one is destroyed.'),n,'''
extern "C" %s;
struct Pointer { void** table; void* item; }; static unsigned char g_object[0x400], g_thing[5][0xA0]; static long g_room[11]; static int g_shift; static void* g_table[2];
#define g_entry ((Pointer*)(g_room + g_shift))                         // two addresses, with and without the bit 4
 static Pointer* g_destroyed; static int g_deleted;
static void* __fastcall Delete(Pointer* self, void*, unsigned int flags) { CHECK(flags == 0); g_destroyed = self; ++g_deleted; return self; }
static void __stdcall Wrong() { CHECK(!"wrong slot"); }
extern "C" void* __fastcall GetItem(const Pointer* self) { return self->item; }
extern "C" void __fastcall SetItem(Pointer* self, void*, void* item) { self->item = item; }
ALT ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ = GetItem/4
ALT ?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z = SetItem/12
int main()
{
    g_table[0] = (void*)Delete; g_table[1] = (void*)Wrong;
    for (int count = 0; count <= 4; ++count) for (int empty = 0; empty < 16; ++empty) for (int dead = 0; dead < 16; ++dead) for (int looked = 0; looked < 5; ++looked) {
        int i, found = -1; g_shift = (empty + dead + looked) & 1; memset(g_object, 0x5A, sizeof g_object); g_deleted = 0; g_destroyed = 0; At<Pointer*>(g_object, %s) = g_entry; At<Pointer*>(g_object, %s + 4) = g_entry + count;
        for (i = 0; i < 5; ++i) { memset(g_thing[i], 0xFE, 0xA0); At<unsigned short>(g_thing[i], 0x8C) = (unsigned short)(40000 + i); g_thing[i][0x91] = (unsigned char)(0xFE | (dead >> i & 1)); g_entry[i].table = g_table; g_entry[i].item = empty >> i & 1 ? 0 : g_thing[i]; }
        if (looked < count && !(empty >> looked & 1) && !(dead >> looked & 1)) found = looked;
        %s
        CHECK(At<Pointer*>(g_object, %s) == g_entry && At<Pointer*>(g_object, %s + 4) == g_entry + count - (found >= 0) && g_deleted == (found >= 0)); if (found >= 0) CHECK(g_destroyed == g_entry + count - 1);
        for (i = 0; i < count - (found >= 0); ++i) { int from = found >= 0 && i >= found ? i + 1 : i; CHECK(g_entry[i].item == (empty >> from & 1 ? 0 : g_thing[from])); }
    }
}
'''%(sig,offs,offs,call,offs,offs))
REMOVE('0061a2c0','CTCInventoryQuests::GetQuestPositionAndRemoveIt(long) -- the place of the quest with this definition (+0x8C), which leaves the list; -1 without one',0,'long __fastcall Function(void* self, void*, long definition)',12,'CHECK(Function(g_object, 0, 40000 + looked) == found);',0,'0x178',0)
REMOVE('0077d400','CTCHeroCentre::RemoveQuestCard(CThing*) -- the card leaves the list, if it is alive and stands there',0,'void __fastcall Function(void* self, void*, void* card)',12,'Function(g_object, 0, g_thing[looked]);',0,'0x18',0)
def OVERFLOW(r,ty):
    T[r]=(('std::vector<%s>::_M_insert_overflow(position, value, __false_type, n, at the end) -- a new block with n values at the position'%ty,'Vectors of 0 to 4 elements of 8 bytes, 0 to 6 new ones, every place. '+FREED),28,'''
#include <malloc.h>
extern "C" void __fastcall Function(void* self, void*, long* position, const long* value, const void* tag, unsigned int n, bool at_end);
int main()
{
    long* vector[4]; const long value[2] = { 77, 88 }; int size, n, at, i;
    for (size = 0; size <= 4; ++size) for (n = 0; n <= 6; ++n) for (at = 0; at <= size; ++at) for (int end = 0; end < 2; ++end) {
        if (end && at != size) continue;
        long* old = size ? (long*)malloc(size * 8) : 0; for (i = 0; i < size * 2; ++i) old[i] = i + 1; vector[0] = old; vector[1] = vector[2] = old + size * 2; vector[3] = (long*)0x5A5A5A5A;
        Dirty(); Function(vector, 0, old + at * 2, value, 0, n, end != 0); const int capacity = size + (size > n ? size : n);
        CHECK(!vector[0] == !capacity && vector[1] == vector[0] + (size + n) * 2 && vector[2] == vector[0] + capacity * 2 && vector[3] == (long*)0x5A5A5A5A && (!capacity || _msize(vector[0]) == (unsigned int)capacity * 8));
        for (i = 0; i < size + n; ++i) { const int from = i < at ? i : i - n; const long a = i >= at && i < at + n ? 77 : from * 2 + 1, b = i >= at && i < at + n ? 88 : from * 2 + 2; CHECK(vector[0][i * 2] == a && vector[0][i * 2 + 1] == b); }
        free(vector[0]);
    }
    for (i = 0; i < 600 && !g_fails; ++i) { vector[0] = (long*)malloc(0x800000); if (!vector[0]) { CHECK(!"no memory"); break; } vector[1] = vector[2] = vector[0] + 2; Function(vector, 0, vector[1], value, 0, 1, true); free(vector[0]); }
}
''')
OVERFLOW('0046b30c','CAtmosBankEntry'); OVERFLOW('0046c5f8','CObjectFamilyEntry')
def FILLN(r,ty,words):
    T[r]=(('std::uninitialized_fill_n(%s*, unsigned int, const %s&) -- n copies of the value, the end is returned'%(ty,ty),'0 to 5 copies of %d bytes; a null start writes nothing.'%(words*4)),12,'''
extern "C" long* __fastcall Function(long* first, unsigned int n, const long* value);
int main()
{
    long block[%d], value[%d]; int i; for (i = 0; i < %d; ++i) value[i] = 100 + i;
    for (int n = 0; n < 6; ++n) { memset(block, 0x5A, sizeof block); CHECK(Function(block, n, value) == block + n * %d); for (i = 0; i < 6 * %d; ++i) CHECK(block[i] == (i < n * %d ? 100 + i %% %d : 0x5A5A5A5A)); }
    CHECK(Function(0, 0, value) == 0);%s
}
'''%(words*6,words,words,words,words,words,words,' CHECK(Function(0, 1, value) == (long*)%d);'%(words*4)))
FILLN('0046bd11','CMusicSetEntry',3); FILLN('004e8bff','CDefIndex',1)
T['00479c94']=(('std::uninitialized_fill_n(CEngineLocalDetailLayerDef*, unsigned int, const CEngineLocalDetailLayerDef&) -- n copies made by the copy constructor, the end is returned','0 to 5 elements of 0x54 bytes; at address 0 none is made.'),12,'''
extern "C" unsigned char* __fastcall Function(unsigned char* first, unsigned int n, const void* value);
static unsigned char g_block[6 * 0x54]; static long g_value; static int g_next;
extern "C" void* __fastcall Copy(void* self, void*, const void* other) { CHECK(self == g_block + g_next * 0x54 && other == &g_value); ++g_next; return self; }
ALT ??0CEngineLocalDetailLayerDef@@QAE@ABV0@@Z = Copy/12
int main()
{
    for (int n = 0; n < 6; ++n) { g_next = 0; CHECK(Function(g_block, n, &g_value) == g_block + n * 0x54 && g_next == n); }
    g_next = 0; CHECK(Function(0, 0, &g_value) == 0 && Function(0, 1, &g_value) == (unsigned char*)0x54 && g_next == 0);
}
''')
def ALLOCATE(r,ty,size):
    T[r]=(('std::allocator<%s>::allocate(unsigned int n, const void*) -- memory for n elements of %d bytes'%(ty,size),'The size of the block; none for 0 elements.'),16,'''
#include <malloc.h>
extern "C" void* __fastcall Function(void* self, void*, unsigned int n, const void* hint);
int main()
{
    long allocator = 0; CHECK(!Function(&allocator, 0, 0, 0)); for (unsigned int n = 1; n < 40; ++n) { void* block = Function(&allocator, 0, n, 0); CHECK(block && _msize(block) == n * %d); free(block); } CHECK(!allocator);
}
'''%size)
ALLOCATE('00493503','CSubtitleRenderer::CEmbeddedHighlight',20); ALLOCATE('0057eff0','CHeroMarriageInfo',24)
T['0047616e']=(('std::vector<CQuickAccessItemButtonGuiDef>::erase(first, last) -- the tail moves down, what is behind it is destroyed','Six elements of 0x50 bytes, every range; the place of the first one is returned.'),16,'''
extern "C" void* __fastcall Function(void* self, void*, void* first, void* last);
struct Element { void** table; long value; char rest[0x48]; }; static Element g_element[7]; static Element* g_vector[3]; static void* g_table[1]; static int g_destroyed, g_at;
static void* __fastcall Delete(Element* self, void*, unsigned int flags) { CHECK(flags == 0 && self == g_element + g_at + g_destroyed); ++g_destroyed; return self; }
class CQuickAccessItemButtonGuiDef; typedef CQuickAccessItemButtonGuiDef* Def;
namespace std {
struct __false_type;
template<class In, class Out> Out __fastcall __copy_ptrs(In first, In last, Out result, const __false_type& tag);
template<> Def __fastcall __copy_ptrs(Def from, Def end, Def to, const __false_type& tag) { Element *first = (Element*)from, *last = (Element*)end, *result = (Element*)to; CHECK(&tag && last == g_element + 6 && g_vector[1] == last); while (first != last) *result++ = *first++; Log("copy"); return (Def)result; }
}
int main()
{
    g_table[0] = (void*)Delete; for (int from = 0; from <= 6; ++from) for (int to = from; to <= 6; ++to) {
        int i; for (i = 0; i < 7; ++i) { memset(&g_element[i], 0, sizeof(Element)); g_element[i].table = g_table; g_element[i].value = i; } g_vector[0] = g_element; g_vector[1] = g_element + 6; g_vector[2] = g_element + 7; g_destroyed = 0; g_at = 6 - (to - from);
        CHECK(Function(g_vector, 0, g_element + from, g_element + to) == g_element + from); EXPECT("copy "); CHECK(g_vector[0] == g_element && g_vector[1] == g_element + g_at && g_vector[2] == g_element + 7 && g_destroyed == to - from);
        for (i = 0; i < g_at; ++i) CHECK(g_element[i].value == (i < from ? i : i + to - from));
    }
}
''')
