import glob
def tp(a): g=glob.glob('rebuild/tests/*/*/*_%s_test.cpp'%a); assert len(g)==1,(a,g); return g[0]
def src(a): g=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(g)==1; return g[0][len('rebuild/'):]
C='#define CHECK(x) if (!(x)) { std::printf("%s FAIL: %%s\\n", #x); return 1; }\n'
UNIT='''#include "../%s"      // the row's own code
#include <cstdio>
#include <new>
static void* g_freed; static int g_frees, g_visits;
void __cdecl operator delete(void* p) { ++g_frees; g_freed = p; }
void CValidateKeyedItems::Visit(CListItem*) { ++g_visits; }
void CValidateHashedItems::Visit(CListItem*) { g_visits += 100; }
'''
DISPATCH='''static int g_others, g_calls; static void* g_list[4]; static void* g_visitor[4]; static void* g_table[4]; static int g_seen[4];
struct SList {                                              // a class table of its own: only slot 10 may be called; it visits one item
    virtual void Slot0() { ++g_others; } virtual void Slot1() { ++g_others; } virtual void Slot2() { ++g_others; } virtual void Slot3() { ++g_others; } virtual void Slot4() { ++g_others; }
    virtual void Slot5() { ++g_others; } virtual void Slot6() { ++g_others; } virtual void Slot7() { ++g_others; } virtual void Slot8() { ++g_others; } virtual void Slot9() { ++g_others; }
    virtual void Slot10(CItemVisitor* visitor) { g_list[g_calls] = this; g_visitor[g_calls] = visitor; g_table[g_calls] = *reinterpret_cast<void**>(visitor); visitor->Visit(0); g_seen[g_calls++] = g_visits; }
    virtual void Slot11() { ++g_others; }
    long rest[3];
};
int main()
{
    static SList lists[2]; CHECK(sizeof(SList) == 0x10 && sizeof(CItemDispatcher) == 0x20);
    reinterpret_cast<CItemDispatcher*>(lists)->ValidateAllItems();
    CHECK(g_calls == 2 && g_others == 0);
    CHECK(g_list[0] == &lists[0] && g_list[1] == &lists[1]);              // the dispatcher itself, then the index at +0x10
    CHECK(g_seen[0] == 1 && g_seen[1] == 101 && g_table[0] != g_table[1]); // the visitor of keyed items first, then the one of hashed items
    CHECK(g_visitor[0] != g_visitor[1] && g_frees == 0);
'''
def dispatch(a,what,pat):
    open(tp(a),'w').write('// Behaviour test for %s; runs the row\'s own code: slot 10 of the dispatcher\'s own list gets the\n// one visitor, slot 10 of the index at +0x10 the other, and nothing else is called.\n'%what+UNIT%src(a)+C%a+DISPATCH+'    std::printf("%s\\n");\n    return 0;\n}\n'%pat)
dispatch('00c102b0','CItemDispatcher::ValidateAllItems (0x00C102B0)','00c102b0_TEST PASS')
for a in ('01211343','0121134b'): dispatch(a,'the parent of the unwind funclet 0x%s'%a.upper(),a+'_TEST PASS')
for a,c in (('00c10790','CValidateKeyedItems'),('00c107c0','CValidateHashedItems')):
    open(tp(a),'w').write('''// Behaviour test for %s::Visit (0x%s); runs the row's own code: slot 3 of the item is called once, on the item, and no other slot.
#include "../%s"      // the row's own code
#include <cstdio>
static int g_others, g_validated; static void* g_self;
struct SItem {                                              // a class table of its own
    virtual void Slot0() { ++g_others; } virtual void Slot1() { ++g_others; } virtual void Slot2() { ++g_others; }
    virtual void Slot3() { ++g_validated; g_self = this; }
    virtual void Slot4() { ++g_others; } virtual void Slot5() { ++g_others; } virtual void Slot6() { ++g_others; } virtual void Slot7() { ++g_others; } virtual void Slot8() { ++g_others; }
};
'''%(c,a.upper(),src(a))+C%a+'''int main()
{
    SItem first, second; %s visitor;
    visitor.Visit(reinterpret_cast<CListItem*>(&first)); CHECK(g_validated == 1 && g_self == &first);
    static_cast<CItemVisitor&>(visitor).Visit(reinterpret_cast<CListItem*>(&second)); CHECK(g_validated == 2 && g_self == &second && g_others == 0);
    std::printf("%s_TEST PASS\\n");
    return 0;
}
'''%(c,a))
for a,c in (('00c107a0','CValidateKeyedItems'),('00c107d0','CValidateHashedItems')):
    open(tp(a),'w').write('''// Behaviour test for %s::~%s (0x%s); runs the unit's own code: the object is left with the class table of the base, which it
// shares with the other visitor, and nothing is freed.
'''%(c,c,a.upper())+UNIT%src(a)+C%a+'''int main()
{
    static void* room[2]; static void* other[1]; room[1] = room; new (room) %s; void* own = room[0];
    CHECK(own != 0 && sizeof(%s) == 4);
    reinterpret_cast<%s*>(room)->%s::~%s();
    CHECK(room[0] != own && room[0] != 0 && room[1] == room && g_frees == 0 && g_visits == 0);
    new (other) CCollectAllItemsProbe; reinterpret_cast<CCollectAllItemsProbe*>(other)->~CCollectAllItemsProbe();
    CHECK(other[0] == room[0]);                             // the table of CItemVisitor
    std::printf("PASS_%s\\n");
    return 0;
}
'''.replace('CCollectAllItemsProbe','CValidateHashedItems' if c=='CValidateKeyedItems' else 'CValidateKeyedItems')%(c,c,c,c,c,a))
for a,c in (('00c107e0','CValidateKeyedItems'),('00c10800','CValidateHashedItems')):
    open(tp(a),'w').write('''// Behaviour test for the scalar deleting destructor of %s (0x%s); runs the unit's own code through slot 1 of the class table: the
// destructor runs, the object is freed only when bit 0 of the argument is set, and the object is returned.
'''%(c,a.upper())+UNIT%src(a)+C%a+'''typedef void* (__fastcall *SDeletingDestructor)(void* self, int, unsigned int flags);
int main()
{
    static void* room[1]; new (room) %s; void* own = room[0]; SDeletingDestructor d = static_cast<SDeletingDestructor*>(own)[1];
    CHECK(d(room, 0, 2) == room && room[0] != own && g_frees == 0);
    new (room) %s; CHECK(room[0] == own);
    CHECK(d(room, 0, 3) == room && room[0] != own && g_frees == 1 && g_freed == room && g_visits == 0);
    std::printf("CLandscapeBackgroundPatch_%s_TEST PASS\\n");
    return 0;
}
'''%(c,c,a))
open(tp('00c10770'),'w').write('''// Behaviour test for CCollectAllItems::~CCollectAllItems (0x00C10770); runs the row's own code: the object is left with another class table, its
// list pointer stays and nothing is freed.
#include "../%s"      // the row's own code
#include <cstdio>
#include <new>
static int g_frees;
void __cdecl operator delete(void*) { ++g_frees; }
void CCollectAllItems::Visit(CListItem*) { }
'''%src('00c10770')+C%'00c10770'+'''int main()
{
    static void* room[3]; static char list[4]; room[2] = room; new (room) CCollectAllItems(reinterpret_cast<CItemList*>(list)); void* own = room[0];
    CHECK(own != 0 && room[1] == list);
    reinterpret_cast<CCollectAllItems*>(room)->CCollectAllItems::~CCollectAllItems();
    CHECK(room[0] != own && room[0] != 0 && room[1] == list && room[2] == room && g_frees == 0);
    std::printf("PASS_00c10770\\n");
    return 0;
}
''')
