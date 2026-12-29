// Behaviour test for 0x006E6E50 std::map<long, CScriptConversation>::erase(iterator), linked with the row's object (the test only declares the function):
// the node goes to _Rb_global<bool>::_Rebalance_for_erase with the header's parent, left and right links, the value of the node that comes BACK is destroyed,
// that node is freed, and the count goes down by one.
#include <stdio.h>
class CScriptConversation;
namespace std {
struct _Rb_tree_node_base { long _M_color; _Rb_tree_node_base* _M_parent; _Rb_tree_node_base* _M_left; _Rb_tree_node_base* _M_right; };
template <class _Dummy> struct _Rb_global {
    static _Rb_tree_node_base* __cdecl _Rebalance_for_erase(_Rb_tree_node_base* z, _Rb_tree_node_base*& root, _Rb_tree_node_base*& leftmost, _Rb_tree_node_base*& rightmost);
};
template <class T> struct less;
template <class T> class allocator;
template <class A, class B> struct pair;
template <class P> struct _Select1st;
template <class T> struct _Nonconst_traits;
template <class V, class Traits> struct _Rb_tree_iterator { _Rb_tree_node_base* _M_node; };
template <class K, class T, class Compare, class Alloc> class map {
public:
    _Rb_tree_node_base* _M_header;                                  // +0x00
    unsigned long       _M_node_count;                              // +0x04
    void erase(_Rb_tree_iterator<pair<const K, T>, _Nonconst_traits<pair<const K, T> > > position);
};
}

static char g_log[32]; static int g_n = 0;                              // the order of the calls: R rebalance, S text of a line, P person, F free
static const void* g_ptr[32];                                           // and their object
static void Log(char what, const void* p) { if (g_n < 31) { g_log[g_n] = what; g_ptr[g_n] = p; ++g_n; g_log[g_n] = 0; } }
static std::_Rb_tree_node_base* g_unlinked = 0;                         // what the rebalance returns
static std::_Rb_tree_node_base** g_root = 0; static std::_Rb_tree_node_base** g_left = 0; static std::_Rb_tree_node_base** g_right = 0;
template <> std::_Rb_tree_node_base* std::_Rb_global<bool>::_Rebalance_for_erase(std::_Rb_tree_node_base* z, std::_Rb_tree_node_base*& root,
                                                                               std::_Rb_tree_node_base*& leftmost, std::_Rb_tree_node_base*& rightmost)
{
    Log('R', z); g_root = &root; g_left = &leftmost; g_right = &rightmost;
    return g_unlinked;
}
static bool g_watch = false;
extern "C" void __cdecl free(void* p) { if (g_watch) Log('F', p); }     // nothing is released, so nothing freed is ever read

typedef std::pair<const long, CScriptConversation> TValue;
typedef std::map<long, CScriptConversation, std::less<long>, std::allocator<TValue> > TTree;
typedef std::_Rb_tree_iterator<TValue, std::_Nonconst_traits<TValue> > TIterator;
class CCharString { public: ~CCharString(); void* Data; };
CCharString::~CCharString() { Log('S', this); }                          // 0x0099EAE0
struct SPerson { void** Vtable; void* Data; };                           // CIntelligentPointer<CThing>, 8 bytes; the vector destroys it through slot 0
static void* __fastcall DestroyPerson(void* self, int, unsigned int flags) { Log(flags == 0 ? 'P' : 'x', self); return self; }
static void* g_personVtable[1] = { (void*)DestroyPerson };
struct SLine { long PersonSpeaking, PersonSpokenTo; CCharString* LineToSay; long ShowSubtitle; };   // CConversationLine, 16 bytes, the text at +0x08
struct SConversation {                                                    // CScriptConversation, 0x2c bytes
    void* Manager; long ConversationIndex;
    SPerson* PeopleFirst; SPerson* PeopleLast; SPerson* PeopleEnd;        // +0x08
    SLine* LinesFirst; SLine* LinesLast; SLine* LinesEnd;                 // +0x14
    long CurrentLine, FramesLeftBeforeNewLine; unsigned char Flags[4];
};
static int strcmp_(const char* a, const char* b) { while (*a && *a == *b) { ++a; ++b; } return *a - *b; }
struct SNode { std::_Rb_tree_node_base Base; unsigned char Value[0x40]; };   // the value starts at +0x10
static int Fail(int line) { printf("FAIL line %d log %s\n", line, g_log); return 1; }
int main()
{
    static SNode header, pos, back;
    static TTree tree;
    header.Base._M_parent = &pos.Base; header.Base._M_left = &pos.Base; header.Base._M_right = &back.Base;
    tree._M_header = &header.Base; tree._M_node_count = 3;
    TIterator it; it._M_node = &pos.Base;
    g_unlinked = &back.Base;
    static SPerson people[3] = { { g_personVtable, 0 }, { g_personVtable, 0 }, { g_personVtable, 0 } };
    static SLine lines[2];
    SConversation* talk = (SConversation*)((unsigned char*)&back + 0x14);  // the value's second member
    talk->PeopleFirst = people; talk->PeopleLast = people + 2; talk->PeopleEnd = people + 3;
    talk->LinesFirst = lines; talk->LinesLast = lines + 2; talk->LinesEnd = lines + 2;
    g_watch = true;
    tree.erase(it);
    g_watch = false;
    if (strcmp_(g_log, "RSSFPPFF") != 0) return Fail(__LINE__);
    if (g_ptr[0] != &pos.Base) return Fail(__LINE__);
    if (g_root != &header.Base._M_parent || g_left != &header.Base._M_left || g_right != &header.Base._M_right) return Fail(__LINE__);
    if (g_ptr[1] != &lines[0].LineToSay || g_ptr[2] != &lines[1].LineToSay || g_ptr[3] != lines) return Fail(__LINE__);
    if (g_ptr[4] != &people[0] || g_ptr[5] != &people[1] || g_ptr[6] != people || g_ptr[7] != &back) return Fail(__LINE__);
    if (tree._M_node_count != 2 || tree._M_header != &header.Base) return Fail(__LINE__);
    if (header.Base._M_parent != &pos.Base || header.Base._M_left != &pos.Base || header.Base._M_right != &back.Base) return Fail(__LINE__);   // the links are the rebalance's work
    g_n = 0; talk->PeopleFirst = talk->PeopleLast = talk->PeopleEnd = 0; talk->LinesFirst = talk->LinesLast = talk->LinesEnd = 0; g_watch = true;   // an empty conversation
    tree.erase(it);
    g_watch = false;
    if (strcmp_(g_log, "RF") != 0 || g_ptr[1] != &back || tree._M_node_count != 1) return Fail(__LINE__);
    puts("006e6e50_TEST PASS");
    return 0;
}
