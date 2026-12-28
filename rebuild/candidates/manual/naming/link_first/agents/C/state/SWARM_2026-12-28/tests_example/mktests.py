# writes et/ROW.cpp for the five single-node erase rows: one frame, per row the key, the value and the destructor that is watched
import sys
R=sys.argv[1]
STD='''namespace std {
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
%s}
'''
TREE='''template <class K, class V, class KeyOfValue, class Compare, class Alloc> class _Rb_tree {
public:
    _Rb_tree_node_base* _M_header;                                  // +0x00
    unsigned long       _M_node_count;                              // +0x04
    void erase(_Rb_tree_iterator<V, _Nonconst_traits<V> > position);
};
'''
MAP='''template <class K, class T, class Compare, class Alloc> class map {
public:
    _Rb_tree_node_base* _M_header;                                  // +0x00
    unsigned long       _M_node_count;                              // +0x04
    void erase(_Rb_tree_iterator<pair<const K, T>, _Nonconst_traits<pair<const K, T> > > position);
};
'''
COMMON='''
static char g_log[32]; static int g_n = 0;                              // the order of the calls: R rebalance, D destructor, F free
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
'''
PTR='''class __declspec(novtable) CBaseIntelligentPointer { public: virtual ~CBaseIntelligentPointer(); };
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Log('D', this); }  // 0x00A01C10; no vtable store, the test looks at the address only
'''
MAIN='''
struct SNode { std::_Rb_tree_node_base Base; unsigned char Value[0x40]; };
static int Fail(int line) { printf("FAIL line %%d log %%s\\n", line, g_log); return 1; }
int main()
{
    static SNode header, pos, other;
    TTree tree;
    TTree::* const unused = 0; (void)unused;
'''
def erase(a,head,decl,types,first,cls,log,ptrs,null):
    return '''// Behaviour test for 0x%s %s, linked with the row's object (the test only declares the function):
// the node goes to _Rb_global<bool>::_Rebalance_for_erase with the header's parent, left and right links, the value of the node that comes BACK is destroyed,
// that node is freed, and the count goes down by one.
#include <stdio.h>
%s%s%s%s
%s
struct SNode { std::_Rb_tree_node_base Base; unsigned char Value[0x40]; };   // the value starts at +0x10
static int Fail(int line) { printf("FAIL line %%d log %%s\\n", line, g_log); return 1; }
int main()
{
    static SNode header, pos, back;
    static TTree tree;
    header.Base._M_parent = &pos.Base; header.Base._M_left = &pos.Base; header.Base._M_right = &back.Base;
    tree._M_header = &header.Base; tree._M_node_count = 3;
    TIterator it; it._M_node = &pos.Base;
    g_unlinked = &back.Base;
%s    g_watch = true;
    tree.erase(it);
    g_watch = false;
    if (strcmp_(g_log, "%s") != 0) return Fail(__LINE__);
    if (g_ptr[0] != &pos.Base) return Fail(__LINE__);
    if (g_root != &header.Base._M_parent || g_left != &header.Base._M_left || g_right != &header.Base._M_right) return Fail(__LINE__);
%s    if (tree._M_node_count != 2 || tree._M_header != &header.Base) return Fail(__LINE__);
    if (header.Base._M_parent != &pos.Base || header.Base._M_left != &pos.Base || header.Base._M_right != &back.Base) return Fail(__LINE__);   // the links are the rebalance's work
%s    puts("%s");
    return 0;
}
'''%(a.upper(),head,decl,STD%cls,COMMON,PTR if 'D' in log and a!='006e6e50' else '',types+'\nstatic int strcmp_(const char* a, const char* b) { while (*a && *a == *b) { ++a; ++b; } return *a - *b; }',first,log,ptrs,null,PASS.get(a,a+'_TEST PASS'))
PASS={'0042adb6':'MAP_ERASE_FAMILY_PASS'}
def null(log,dtor):
    return '''    g_n = 0; g_unlinked = 0; g_watch = true;                               // no node back: nothing is freed, the count still goes down
    tree.erase(it);
    g_watch = false;
    if (strcmp_(g_log, "%s") != 0%s) return Fail(__LINE__);
    if (tree._M_node_count != 1) return Fail(__LINE__);
'''%(log,dtor)
def tree(k,v): return 'typedef std::pair<%s, %s> TValue;\ntypedef std::_Rb_tree<%s, TValue, std::_Select1st<TValue>, std::less<%s>, std::allocator<TValue> > TTree;\ntypedef std::_Rb_tree_iterator<TValue, std::_Nonconst_traits<TValue> > TIterator;'%(k+' const',v,k,k)
def mp(k,v): return 'typedef std::pair<const %s, %s> TValue;\ntypedef std::map<%s, %s, std::less<%s>, std::allocator<TValue> > TTree;\ntypedef std::_Rb_tree_iterator<TValue, std::_Nonconst_traits<TValue> > TIterator;'%(k,v,k,v,k)
one=lambda off:'    if (g_ptr[1] != (unsigned char*)&back + 0x%x || g_ptr[2] != &back) return Fail(__LINE__);\n'%off
nul=lambda off:null('RD',' || g_ptr[1] != (void*)0x%x'%off)
T={}
T['0042adb6']=erase('0042adb6','std::_Rb_tree<NUISystem::CComponent*, pair<NUISystem::CComponent* const, NUISystem::CComponent*>, ..>::erase(iterator)','namespace NUISystem { class CComponent; }\n',tree('NUISystem::CComponent*','NUISystem::CComponent*'),'',TREE,'RF','    if (g_ptr[1] != &back) return Fail(__LINE__);\n',null('R',''))
T['00782f60']=erase('00782f60','std::map<unsigned __int64, CIntelligentPointer<CThing> >::erase(iterator)','class CThing;\ntemplate <class T> class CIntelligentPointer;\n',mp('unsigned __int64','CIntelligentPointer<CThing> '),'',MAP,'RDF',one(0x18),nul(0x18))
T['008131b0']=erase('008131b0','std::_Rb_tree<unsigned __int64, pair<const unsigned __int64, CGroupMemberData>, ..>::erase(iterator)','class CGroupMemberData;\n',tree('unsigned __int64','CGroupMemberData'),'',TREE,'RDF',one(0x18),nul(0x18))
T['00883230']=erase('00883230','std::_Rb_tree<CThing*, pair<CThing* const, CThingGraphicByPassFlagState>, ..>::erase(iterator)','class CThing;\nnamespace NScreenEffect { class CScreenEffectPriorityStack { public: class CScreenFilterEntry { public: class CThingGraphicByPassFlagState; }; }; }\ntypedef NScreenEffect::CScreenEffectPriorityStack::CScreenFilterEntry::CThingGraphicByPassFlagState CByPassState;\n',tree('CThing*','CByPassState'),'',TREE,'RDF',one(0x14),nul(0x14))
conv='''class CScriptConversation;
'''
ctypes=mp('long','CScriptConversation')+'''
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
};'''
cset='''    static SPerson people[3] = { { g_personVtable, 0 }, { g_personVtable, 0 }, { g_personVtable, 0 } };
    static SLine lines[2];
    SConversation* talk = (SConversation*)((unsigned char*)&back + 0x14);  // the value's second member
    talk->PeopleFirst = people; talk->PeopleLast = people + 2; talk->PeopleEnd = people + 3;
    talk->LinesFirst = lines; talk->LinesLast = lines + 2; talk->LinesEnd = lines + 2;
'''
cptr='''    if (g_ptr[1] != &lines[0].LineToSay || g_ptr[2] != &lines[1].LineToSay || g_ptr[3] != lines) return Fail(__LINE__);
    if (g_ptr[4] != &people[0] || g_ptr[5] != &people[1] || g_ptr[6] != people || g_ptr[7] != &back) return Fail(__LINE__);
'''
cempty='''    g_n = 0; talk->PeopleFirst = talk->PeopleLast = talk->PeopleEnd = 0; talk->LinesFirst = talk->LinesLast = talk->LinesEnd = 0; g_watch = true;   // an empty conversation
    tree.erase(it);
    g_watch = false;
    if (strcmp_(g_log, "RF") != 0 || g_ptr[1] != &back || tree._M_node_count != 1) return Fail(__LINE__);
'''
T['006e6e50']=erase('006e6e50','std::map<long, CScriptConversation>::erase(iterator)',conv,ctypes,cset,MAP,'RSSFPPFF',cptr,cempty).replace("R rebalance, D destructor, F free","R rebalance, S text of a line, P person, F free")
for a,t in T.items(): open(R+'/et/%s.cpp'%a,'w').write(t)
print(sorted(T))
