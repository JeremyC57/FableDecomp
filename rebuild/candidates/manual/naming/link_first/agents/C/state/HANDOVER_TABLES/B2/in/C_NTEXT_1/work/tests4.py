def BOUND(r,ty,cmp_,signed,upper=0,key='long'):
    T[r]=(('std::_Rb_tree<%s>::_M_%s_bound(key) const -- the first node whose key is %s'%(ty,'upper' if upper else 'lower','greater' if upper else 'not less'),'Every shape of a tree of seven places, every key round it, against a walk from left to right; the head when there is none.'),12,'''
extern "C" void* __fastcall Function(const void* self, void*, const %s* key);
struct Node { long color; Node *parent, *left, *right; %s key; };
int main()
{
    for (int shape = 0; shape < 128; ++shape) {
        if ((shape & 14) && !(shape & 1)) continue; Node head, node[7]; struct { Node* head; long count; } tree = { &head, 0 }; static const int order[] = { 3, 1, 5, 0, 2, 4, 6 }; int i; bool there[7];
        for (i = 0; i < 7; ++i) there[i] = (shape >> i & 1) && (!i || there[(i - 1) / 2]); if (!there[0] && shape) continue;
        for (i = 0; i < 7; ++i) { node[i].key = (%s)(order[i] * 2 - 5 + %s); node[i].left = i < 3 && there[2 * i + 1] ? &node[2 * i + 1] : 0; node[i].right = i < 3 && there[2 * i + 2] ? &node[2 * i + 2] : 0; }
        head.parent = there[0] ? &node[0] : 0; head.left = head.right = 0; head.key = 0;
        for (int step = -7; step <= 9; ++step) { const %s key = (%s)(step + %s); void* want = &head; for (int place = 6; place >= 0; --place) for (i = 0; i < 7; ++i) if (order[i] == place && there[i] && node[i].key %s key) want = &node[i]; CHECK(Function(&tree, 0, &key) == want); }
    }
}
'''%(key,key,key,signed,key,key,signed,'>' if upper else '>='))

BOUND('0057feb1','void*, pair<void* const, float>',0,'0x7FFFFFFF',0,'unsigned long'); BOUND('005bac98','long, pair<const long, CEnginePrimitiveHandle>',0,'0'); BOUND('005bad11','EClothingSuitPart, EClothingSuitPart',0,'0'); BOUND('005bad36','EClothingSuitPart, EClothingSuitPart',0,'0',1)
def ERASE(r,ty,own=''):
    T[r]=(('std::_Rb_tree<%s>::_M_erase(node) -- frees the node and everything below it'%ty,'Trees of up to fifteen nodes. '+FREED+' Nothing is asked of the head.'),12,'''
extern "C" void __fastcall Function(void* self, void*, void* node);
struct Node { long color; Node *parent, *left, *right; long key; };
static int g_made; static Node* Make(int depth, unsigned int shape) { if (!depth) return 0; Node* node = (Node*)malloc(0x800000); if (!node) { CHECK(!"no memory"); return 0; } ++g_made; node->left = shape & 1 ? Make(depth - 1, shape >> 1) : 0; node->right = shape & 2 ? Make(depth - 1, shape >> 2) : 0; return node; }
int main()
{
    long tree[3] = { 1, 2, 3 }; Function(tree, 0, 0);
    for (unsigned int round = 0; round < 200 && !g_fails; ++round) Function(tree, 0, Make(4, round * 7 + 3)); CHECK(g_made > 600); for (int i = 0; i < 40 && !g_fails; ++i) Function(tree, 0, Make(4, 0xFFFFFFFF)); CHECK(tree[0] == 1 && tree[1] == 2 && tree[2] == 3);
}
''')
ERASE('00450774','ECombatCreatureType, pair<const ECombatCreatureType, long>'); ERASE('0045087c','EOpinionAttitudeType, pair<const EOpinionAttitudeType, bool>'); ERASE('00450930','EWeaponClass, EWeaponClass')
def PTRS(r,ty,decl,real=0):
    T[r]=(('std::__copy_ptrs(%s* first, last, result, __false_type) -- std::__copy with the same range'%ty,'The third number is 0 and the tag is there.'),16,"""
extern "C" void* __fastcall Function(void* first, void* last, void* result, const void* tag);
static long g_block[3], g_answer;
%s
namespace std {
struct random_access_iterator_tag;
template<class In, class Out, class Distance> Out __fastcall __copy(In first, In last, Out result, const random_access_iterator_tag& tag, Distance* distance);
template<> %s* __fastcall __copy(%s* first, %s* last, %s* result, const random_access_iterator_tag& tag, int* distance) { CHECK((long*)first == &g_block[0] && (long*)last == &g_block[1] && (long*)result == &g_block[2] && &tag && !distance); Log("copy"); return (%s*)&g_answer; }
}
int main()
{
    Dirty(); CHECK(Function(&g_block[0], &g_block[1], &g_block[2], 0) == &g_answer); EXPECT("copy ");
}
"""%((decl,)+(ty,)*5))
PTRS('0057f929','CHeroMarriageInfo','class CHeroMarriageInfo;'); PTRS('00592d68','CFadeInFadeOutBase','class CFadeInFadeOutBase;')
PTRS('005ba81b','std::pair<EClothingSuitPart, NUISystem::CComponent*>','enum EClothingSuitPart { NO_PART }; namespace NUISystem { class CComponent; } namespace std { template<class A, class B> struct pair; }')
for r,nm,n,extra in (('0059266b','__copy(CTCInventory::CContextSensitiveItem* first, last, result, random access)',20,', int* distance'),('00592d0a','__copy_ptrs(CTCInventory::CContextSensitiveItem* first, last, result, __false_type)',16,'')):
    T[r]=(('std::%s -- moves the items of 12 bytes one by one, the end of the result is returned'%nm,'0 to 5 items, apart and overlapping towards the front; a range that ends before it starts moves nothing.'),n,'''
extern "C" long* __fastcall Function(long* first, long* last, long* result, const void* tag%s);
int main()
{
    long block[60], model[60]; int i; for (int count = -2; count <= 5; ++count) for (int to = 0; to <= 40; to += 3) { if (to > 6 && to < 21 + 3) continue; for (i = 0; i < 60; ++i) block[i] = model[i] = i; int n = count < 0 ? 0 : count * 3;
        for (i = 0; i < n; ++i) model[to + i] = model[6 + i]; CHECK(Function(block + 6, block + 6 + count * 3, block + to, 0%s) == block + to + n); CHECK(!memcmp(block, model, sizeof block)); }
}
'''%(extra,', 0' if extra else ''))
T['004aa610']=(('std::__copy(CIntelligentPointer<CThing>* first, last, result, random access) -- each result takes the item of its source, the end of the result is returned','0 to 5 pointers of 8 bytes; the class tables stay; a range that ends before it starts moves nothing.'),20,'''
extern "C" void* __fastcall Function(void* first, void* last, void* result, const void* tag, int* distance);
struct Pointer { long table; long item; }; static Pointer g_from[7], g_to[7]; static int g_next;
extern "C" long __fastcall GetItem(const Pointer* self) { CHECK(self == g_from + g_next); return self->item; }
extern "C" void __fastcall SetItem(Pointer* self, void*, long item) { CHECK(self == g_to + g_next); self->item = item; ++g_next; }
ALT ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ = GetItem/4
ALT ?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z = SetItem/12
int main()
{
    for (int count = -1; count <= 5; ++count) { int i, n = count < 0 ? 0 : count; for (i = 0; i < 7; ++i) { g_from[i].table = 1; g_from[i].item = 100 + i; g_to[i].table = 2; g_to[i].item = i; } g_next = 0;
        CHECK(Function(g_from, g_from + count, g_to, 0, 0) == g_to + n && g_next == n); for (i = 0; i < 7; ++i) CHECK(g_from[i].item == 100 + i && g_to[i].table == 2 && g_to[i].item == (i < n ? 100 + i : i)); }
}
''')
T['0056dab0']=(('std::pair<const long, vector<NUISystem::CMenuEntry*> >::pair(const pair<long, vector<NUISystem::CMenuEntry*> >&) -- the number and a copy of the vector','Vectors of 0 to 5 pointers; the new block is its own.'),12,'''
extern "C" long* __fastcall Function(long* self, void*, const long* other);
int main()
{
    long values[5] = { 11, 12, 13, 14, 15 }; for (int n = 0; n < 6; ++n) { long other[4] = { -7, (long)values, (long)(values + n), (long)(values + 5) }, self[5]; memset(self, 0x5A, sizeof self); Dirty();
        CHECK(Function(self, 0, other) == self && self[0] == -7 && self[4] == 0x5A5A5A5A && self[2] - self[1] == n * 4 && self[3] == self[2] && self[1] != (long)values); for (int i = 0; i < n; ++i) CHECK(((long*)self[1])[i] == values[i]); CHECK(other[0] == -7 && other[1] == (long)values); }
}
''')
def INSERT(r,ty,copy,size):
    T[r]=(('std::_Rb_tree<%s>::_M_insert(x, y, value, w) -- a new node below y, left or right of it; the head keeps the root and both ends'%ty,'Below the head, left and right of a node by key, by x and by w, at the ends and inside; the iterator is returned through the first address.'),28,'''
#include <malloc.h>
extern "C" void* __fastcall Function(void* self, void*, void** result, void* x, void* y, const long* value, void* w);
struct Node { long color; Node *parent, *left, *right; unsigned long key; long value; }; static Node g_head, g_root, g_low, g_high; static struct { Node* head; long count; } g_tree; static Node* g_new;
extern "C" void __cdecl Rebalance(Node* node, Node** root) { CHECK(root == &g_head.parent && !node->left && !node->right); g_new = node; Log("balance"); }
ALTD ?_Rebalance@?$_Rb_global@_N@std@@ = Rebalance
%s
int main()
{
    long value[2]; Node* result; int k, kx, kw;
    for (k = 0; k < 2; ++k) { g_head.parent = 0; g_head.left = g_head.right = &g_head; g_tree.head = &g_head; g_tree.count = 0; value[0] = 5; value[1] = 77; Litter(%s); CHECK(Function(&g_tree, 0, (void**)&result, 0, &g_head, value, k ? &g_root : 0) == &result); EXPECT("%sbalance ");
        CHECK(result == g_new && g_head.parent == result && g_head.left == result && g_head.right == result && result->parent == &g_head && g_tree.count == 1 && result->key == 5 && result->value == 77 && _msize(result) == %s); free(result); }
    static const unsigned long keys[] = { 1, 10, 11, 0x80000000, 0xFFFFFFFF }; Node* below[] = { &g_low, &g_root, &g_high };
    for (int at = 0; at < 3; ++at) for (k = 0; k < 5; ++k) for (kx = 0; kx < 2; ++kx) for (kw = 0; kw < 2; ++kw) {
        g_head.parent = &g_root; g_head.left = &g_low; g_head.right = &g_high; memset(&g_root, 0, sizeof g_root); g_low = g_high = g_root; g_root.key = 100; g_low.key = 10; g_high.key = 0x90000000; g_tree.count = 3; Node* y = below[at]; value[0] = keys[k]; value[1] = 1000 + k; Litter(%s);
        CHECK(Function(&g_tree, 0, (void**)&result, kx ? &g_root : 0, y, value, kw ? &g_root : 0) == &result); EXPECT("%sbalance "); const bool left = !kw && (kx || keys[k] < y->key);
        CHECK(result == g_new && g_tree.count == 4 && result->parent == y && result->key == keys[k] && result->value == 1000 + k && _msize(result) == %s && y->left == (left ? result : 0) && y->right == (left ? 0 : result));
        CHECK(g_head.parent == &g_root && g_head.left == (left && y == &g_low ? result : &g_low) && g_head.right == (!left && y == &g_high ? result : &g_high)); free(result);
    }
}
'''%(copy,size,'copy ' if copy else '',size,size,'copy ' if copy else '',size))
INSERT('0056d5c0','NUISystem::CMenuEntry*, pair<NUISystem::CMenuEntry* const, NUISystem::CComponent*>','','0x18')
INSERT('0056d4f0','NUISystem::CMenuEntry*, pair<NUISystem::CMenuEntry* const, CQuestManager::CBoast>','extern "C" void* __fastcall Boast(long* self, void*, const long* other) { *self = *other; Log("copy"); return self; }\nALT ??0CBoast@CQuestManager@@QAE@ABV01@@Z = Boast/12','0x34')
MAR='''struct Marriage { long value; long rest[5]; };
'''
AL='''extern "C" void* __fastcall Allocate(void* self, void*, unsigned int n, const void* hint) { CHECK(self == (char*)g_vector + 8 && n == g_n && !hint); Log("allocate"); return g_new = n ? (Marriage*)malloc(n * 24) : 0; }
ALT ?allocate@?$allocator@VCHeroMarriageInfo@@@std@@ = Allocate/16
'''
T['0057f8a7']=(('std::vector<CHeroMarriageInfo>::_M_allocate_and_copy(n, first, last) -- a block for n marriages with a copy of the range','The allocator stands at +8.'),20,MAR+'''
extern "C" void* __fastcall Function(void* self, void*, unsigned int n, void* first, void* last);
static Marriage* g_vector[4]; static Marriage* g_new; static unsigned int g_n; static Marriage g_from[3];
'''+AL+'''class CHeroMarriageInfo; typedef CHeroMarriageInfo* Info;
namespace std {
struct __false_type;
template<class In, class Out> Out __fastcall __uninitialized_copy(In first, In last, Out result, const __false_type& tag);
template<> Info __fastcall __uninitialized_copy(Info first, Info last, Info result, const __false_type& tag) { CHECK((Marriage*)first == g_from && (Marriage*)last == g_from + 3 && (Marriage*)result == g_new && &tag); Log("copy"); return (Info)((Marriage*)result + 3); }
}
int main()
{
    for (g_n = 3; g_n < 6; ++g_n) { CHECK(Function(g_vector, 0, g_n, g_from, g_from + 3) == g_new); EXPECT("allocate copy "); free(g_new); }
}
''')
T['005806df']=(('std::vector<CHeroMarriageInfo>::reserve(n) -- room for n marriages; the old block is copied and freed','Smaller and equal numbers change nothing; an empty vector only gets a block. '+FREED),12,MAR+'''
extern "C" void __fastcall Function(void* self, void*, unsigned int n);
static Marriage* g_vector[4]; static Marriage* g_new; static unsigned int g_n;
'''+AL+'''static void* AllocateAndCopy(void* self, void*, unsigned int n, void* first, void* last) { CHECK(self == g_vector && n == g_n && first == g_vector[0] && last == g_vector[1]); Log("copy"); return g_new = (Marriage*)malloc(n * 24); }
class CHeroMarriageInfo; typedef CHeroMarriageInfo* Info;
namespace std {
template<class T> class allocator;
template<class T, class A> class vector { protected: template<class In> T* _M_allocate_and_copy(unsigned int n, In first, In last); };
template<> template<> Info vector<CHeroMarriageInfo, allocator<CHeroMarriageInfo> >::_M_allocate_and_copy<Info>(unsigned int n, Info first, Info last) { return (Info)AllocateAndCopy(this, 0, n, first, last); }
}
int main()
{
    int size, room; for (room = 0; room < 5; ++room) for (size = 0; size <= room; ++size) for (g_n = 0; g_n < 9; ++g_n) {
        Marriage* old = room ? (Marriage*)malloc(room * 24) : 0; g_vector[0] = old; g_vector[1] = old + size; g_vector[2] = old + room; g_vector[3] = (Marriage*)0x5A5A5A5A; const bool more = g_n > (unsigned int)room; Function(g_vector, 0, g_n);
        EXPECT(!more ? "" : old ? "copy " : "allocate "); Marriage* now = more ? g_new : old; CHECK(g_vector[0] == now && g_vector[1] == now + size && g_vector[2] == now + (more ? (int)g_n : room) && g_vector[3] == (Marriage*)0x5A5A5A5A); free(now); }
    for (int i = 0; i < 600 && !g_fails; ++i) { g_n = 2; g_vector[0] = (Marriage*)malloc(0x800000); if (!g_vector[0]) { CHECK(!"no memory"); break; } g_vector[1] = g_vector[2] = g_vector[0] + 1; Function(g_vector, 0, 2); g_log[0] = 0; free(g_vector[0]); }
}
''')
T['0058044a']=(('std::vector<CHeroMarriageInfo>::_M_insert_overflow(position, value, __false_type, n, at the end) -- a new block with n copies of the value at the position','Vectors of 0 to 4 marriages of 24 bytes, 0 to 6 new ones, every place; "at the end" leaves out what stands behind the position. '+FREED),28,MAR+'''
extern "C" void __fastcall Function(void* self, void*, Marriage* position, const Marriage* value, const void* tag, unsigned int n, bool at_end);
static Marriage* g_vector[4]; static Marriage* g_new; static unsigned int g_n; static int g_copies;
extern "C" void* __fastcall Allocate(void* self, void*, unsigned int n, const void* hint) { CHECK(self == g_vector + 2 && n == g_n && !hint); return g_new = (Marriage*)malloc(n * 24); }
ALT ?allocate@?$allocator@VCHeroMarriageInfo@@@std@@ = Allocate/16
extern "C" void* __fastcall Copy(Marriage* self, void*, const Marriage* other) { self->value = other->value; ++g_copies; return self; }
ALT ??0CHeroMarriageInfo@@QAE@ABV0@@Z = Copy/12
int main()
{
    Marriage value; value.value = 77; int size, n, at, i;
    for (size = 0; size <= 4; ++size) for (n = 0; n <= 6; ++n) for (at = 0; at <= size; ++at) for (int end = 0; end < 2; ++end) {
        if (!size && !n) continue; const int tail = end ? 0 : size - at;
        Marriage* old = size ? (Marriage*)malloc(size * 24) : 0; for (i = 0; i < size; ++i) old[i].value = i + 1; g_vector[0] = old; g_vector[1] = g_vector[2] = old + size; g_vector[3] = (Marriage*)0x5A5A5A5A; g_n = size + (size > n ? size : n); g_copies = 0; g_new = 0;
        Dirty(); Function(g_vector, 0, old + at, &value, 0, n, end != 0);
        CHECK(g_vector[0] == g_new && g_new && g_vector[1] == g_new + at + n + tail && g_vector[2] == g_new + g_n && g_vector[3] == (Marriage*)0x5A5A5A5A && g_copies == at + n + tail);
        for (i = 0; i < at + n + tail; ++i) CHECK(g_new[i].value == (i < at ? i + 1 : i < at + n ? 77 : i - n + 1)); free(g_new);
    }
    for (i = 0; i < 600 && !g_fails; ++i) { g_vector[0] = (Marriage*)malloc(0x800000); if (!g_vector[0]) { CHECK(!"no memory"); break; } g_vector[1] = g_vector[2] = g_vector[0] + 1; g_n = 2; Function(g_vector, 0, g_vector[1], &value, 0, 1, true); free(g_vector[0]); }
}
''')
T['0062ed40']=(('std::vector<CIntelligentPointer<CThing> >::vector(const vector&) -- room for as many pointers, each made from its original','0 to 5 pointers of 8 bytes.'),12,'''
extern "C" void* __fastcall Function(void* self, void*, void* const* other);
static long g_block[12]; static long* g_self[4]; static long g_from[12]; static int g_next; static unsigned int g_n;
extern "C" void* __fastcall Base(long** self, void*, unsigned int n, const void* allocator) { CHECK(self == g_self && n == g_n && allocator); self[0] = self[1] = g_block; self[2] = g_block + n * 2; Log("base"); return self; }
class CThing; template<class T> class CIntelligentPointer;
namespace std {
template<class T, class V> void __fastcall _Construct(T* at, const V& from);
template<> void __fastcall _Construct(CIntelligentPointer<CThing>* at, const CIntelligentPointer<CThing>& from) { CHECK((long*)at == g_block + g_next * 2 && (const long*)&from == g_from + g_next * 2); ++g_next; }
}
ALT ??0?$_Vector_base@V?$CIntelligentPointer@VCThing@@@@ = Base/16
int main()
{
    for (g_n = 0; g_n < 6; ++g_n) { void* other[3] = { g_from, g_from + g_n * 2, g_from + 12 }; g_next = 0; g_self[1] = 0; g_self[3] = (long*)0x5A5A5A5A; CHECK(Function(g_self, 0, other) == g_self); EXPECT("base "); CHECK(g_next == (int)g_n && g_self[0] == g_block && g_self[1] == g_block + g_n * 2 && g_self[2] == g_self[1] && g_self[3] == (long*)0x5A5A5A5A); }
}
''')
T['0082c920']=(('std::list<CMiniMapDisplay::CMarkerInfo>::insert(position, value) -- a new node before the position with a copy of the marker','The pointer, the word at +8 and the byte at +0x0C are copied; the iterator is returned through the first address.'),20,'''
#include <malloc.h>
extern "C" void* __fastcall Function(void* self, void*, void** result, void* position, const void* value);
struct Marker { long table; long item; long word; unsigned char flag; unsigned char rest[3]; }; struct Node { Node *next, *prev; Marker marker; }; static Marker* g_made;
extern "C" void* __fastcall Base(Marker* self) { g_made = self; self->table = 1; self->item = 0; Log("base"); return self; }
extern "C" long __fastcall GetItem(const Marker* self) { return self->item; }
extern "C" void __fastcall SetItem(Marker* self, void*, long item) { CHECK(self == g_made && self->table != 1); self->item = item; Log("set"); }
ALT ??0CBaseIntelligentPointer@@QAE@XZ = Base/4
ALT ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ = GetItem/4
ALT ?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z = SetItem/12
int main()
{
    Node head, other, third; Node* list = &head; Node* result; for (int k = 0; k < 3; ++k) { head.next = third.prev = &other; other.next = head.prev = &third; third.next = other.prev = &head; Marker value; memset(&value, 0x33, sizeof value); value.item = 500 + k; value.word = 600 + k; value.flag = (unsigned char)(k + 1); Node* at = k ? &other : &head; Node* before = at->prev;
        CHECK(Function(&list, 0, (void**)&result, at, &value) == &result); EXPECT("base set "); CHECK(result->next == at && result->prev == before && at->prev == result && before->next == result && &result->marker == g_made && _msize(result) == 0x18);
        CHECK(result->marker.item == 500 + k && result->marker.word == 600 + k && result->marker.flag == k + 1 && result->marker.table != value.table && value.item == 500 + k); free(result); }
}
''')
T['00637980']=(('NThingMap::CThingMapManager::RemoveMapwhoNodeFromCell(CThingMapCell&, CMapwhoNode&) -- takes the node out of the chain of the cell and clears its three pointers','Chains of 1 to 4 nodes, every node; a node that the cell does not start with; the first word of the node stays.'),16,'''
extern "C" void __fastcall Function(void* self, void*, void* cell, void* node);
struct Node { long word; Node *next, *previous; void* cell; };
int main()
{
    long manager = 0; for (int count = 1; count <= 4; ++count) for (int at = 0; at < count; ++at) for (int foreign = 0; foreign < 2; ++foreign) { Node node[4]; Node* cell[2]; int i; Node strange; cell[0] = foreign ? &strange : &node[0]; cell[1] = &strange;
        for (i = 0; i < count; ++i) { node[i].word = i + 1; node[i].next = i + 1 < count ? &node[i + 1] : 0; node[i].previous = i ? &node[i - 1] : 0; node[i].cell = cell; }
        Function(&manager, 0, cell, &node[at]); Node* first = at ? &node[0] : count > 1 ? &node[1] : 0; CHECK(cell[0] == (foreign ? &strange : first) && cell[1] == &strange && node[at].word == at + 1 && !node[at].next && !node[at].previous && !node[at].cell);
        for (i = 0; i < count; ++i) if (i != at) { int n = i + 1 == at ? i + 2 : i + 1, p = i - 1 == at ? i - 2 : i - 1; CHECK(node[i].next == (n < count ? &node[n] : 0) && node[i].previous == (p >= 0 ? &node[p] : 0) && node[i].cell == cell && node[i].word == i + 1); }
    }
}
''')
T['00637a10']=(('NThingMap::CThingMapManager::RemoveThing(CTCMapwho&) -- the four nodes of the thing leave their cells, the flag goes and the number of things falls by one','Nodes without a cell are left alone; a thing that is local stays as it is.'),12,'''
extern "C" void __fastcall Function(void* self, void*, void* mapwho);
static unsigned char g_manager[0x40], g_mapwho[0x60]; static long g_thing, g_cells[4]; static bool g_local;
extern "C" bool __fastcall IsLocal(const void* self) { CHECK(self == &g_thing); Log("local"); return g_local; }
extern "C" void __fastcall Remove(void* self, void*, void* cell, void* node) { char text[24]; CHECK(self == g_manager); int at = (unsigned char*)node - g_mapwho; sprintf(text, "%x", at); Log(text); CHECK(at >= 0x0C && at < 0x4C && cell == At<void*>(g_mapwho, at + 12)); }
ALT ?IsLocal@CThing@@QBE_NXZ = IsLocal/4
ALT ?RemoveMapwhoNodeFromCell@CThingMapManager@NThingMap@@ = Remove/16
int main()
{
    static const int order[] = { 0x0C, 0x1C, 0x3C, 0x2C }; for (int local = 0; local < 2; ++local) for (int cells = 0; cells < 16; ++cells) for (int flag = 0; flag < 2; ++flag) { int i; char want[64]; memset(g_manager, 0x5A, sizeof g_manager); memset(g_mapwho, 0x5A, sizeof g_mapwho); At<void*>(g_mapwho, 4) = &g_thing; At<long>(g_manager, 0x2C) = 7; g_mapwho[0x50] = (unsigned char)(0xFE | flag); g_local = local != 0;
        strcpy(want, "local "); for (i = 0; i < 4; ++i) { At<void*>(g_mapwho, order[i] + 12) = cells >> i & 1 ? &g_cells[i] : 0; if (!local && cells >> i & 1) sprintf(want + strlen(want), "%x ", order[i]); }
        Function(g_manager, 0, g_mapwho); EXPECT(want); CHECK(At<long>(g_manager, 0x2C) == 7 - !local && g_mapwho[0x50] == (0xFE | (local ? flag : 0)));
    }
}
''')
T['00b288c0']=(('CEngineComponentParams::CEngineComponentParams() -- the interpolation information at +4 is made, the rest stays','The object is returned.'),4,'''
extern "C" void* __fastcall Function(void* self);
static long g_params[0x22];
extern "C" void* __fastcall Construct(void* self) { CHECK(self == g_params + 1); Log("info"); return self; }
ALT ??0CEngineInterpolationInfo@@QAE@XZ = Construct/4
int main()
{
    memset(g_params, 0x5A, sizeof g_params); CHECK(Function(g_params) == g_params); EXPECT("info "); for (int i = 0; i < 0x22; ++i) CHECK(g_params[i] == 0x5A5A5A5A);
}
''')
