import sys; sys.path.insert(0,'.')
from hd import new,hd; from ed import ed
S='w/06'
def TH(cls,members,friend=''):   # the two protected members of STLport's vector that a row calls
    return 'template <class T> class allocator;\ntemplate <class T, class A> class vector {                  // STLport\n%sprotected:\n%s};\n'%('    friend %s;\n'%friend if friend else '',members)
ed(S,'00472eda',('class CEnvironmentThemeDef {  ','struct CEnvironmentThemeDefVector;\nclass CEnvironmentThemeDef {  '),('struct CEnvironmentThemeDefVector {\n','namespace std {\n'+TH('','''    template <class ForwardIter> T* _M_allocate_and_copy(unsigned int n, ForwardIter first, ForwardIter last);   // 0x004734B7
    void _M_clear();                                                                                             // 0x00473023
''','struct CEnvironmentThemeDefVector')+'}\ntypedef std::vector<CEnvironmentThemeDef, std::allocator<CEnvironmentThemeDef> > CThemeVector;\nstruct CEnvironmentThemeDefVector {\n'),
('    pointer _M_allocate_and_copy(unsigned int __n, const_pointer __first, const_pointer __last);   // 0x004734B7\n',''),('    void _M_clear();                                                                              // 0x00473023\n    CEnv','    CEnv'),
('= _M_allocate_and_copy(','= ((CThemeVector*)this)->_M_allocate_and_copy('),('            _M_clear();','            ((CThemeVector*)this)->_M_clear();'))
ed(S,'00477169',('?_M_insert_overflow@?$vector@VCEnvironmentThemeDef@@\n','?_M_insert_overflow@?$vector@VCEnvironmentThemeDef@@V?$allocator@VCEnvironmentThemeDef@@@std@@@std@@IAEXPAVCEnvironmentThemeDef@@ABV3@ABU__false_type@2@I_N@Z\n'),
('template <class T> class vector {\n','template <class T> class allocator { };\ntemplate <class T, class A = allocator<T> > class vector {\n'),('    void _M_clear(); ','protected:\n    void _M_clear(); '),('template <class T>\nvoid vector<T>::_M','template <class T, class A>\nvoid vector<T, A>::_M'))
ed(S,'0047a8e0',('struct Objective {unsigned long ID;CCharString Description;bool Completed;};\nstruct Allocator {};\n','''struct Quest;
struct QuestVector {Quest*First,*Last,*End;};
class CHeroLogBook { public:
class CQuestObjectiveDesc { public:unsigned long ID;CCharString Description;bool Completed;};
CHeroLogBook();QuestVector GivenQuests;bool AddObjectiveToQuest(unsigned long,unsigned long,const CCharString&);}; //actual default PDB01ACA8D0; only accessed prefix represented
typedef CHeroLogBook::CQuestObjectiveDesc Objective;
struct ObjectiveVector;
namespace std {
struct __false_type {};
template <class T> class allocator;
template <class T, class A> class vector { friend struct ObjectiveVector;protected:void _M_insert_overflow(T*,const T&,const __false_type&,unsigned int,bool);}; //0047C030 native five-stack-argument vector growth helper
}
typedef std::vector<Objective,std::allocator<Objective> > CObjectiveVector;
'''),('void InsertOverflow(Objective*,const Objective&,const Allocator&,unsigned long,bool); //0047C030 native five-stack-argument vector growth helper\n','\n'),
('{Allocator a;InsertOverflow(Last,o,a,1,true);}','{std::__false_type a;((CObjectiveVector*)this)->_M_insert_overflow(Last,o,a,1,true);}'),
('struct QuestVector {Quest*First,*Last,*End;};\nclass CHeroLogBook { public:CHeroLogBook();QuestVector GivenQuests;bool AddObjectiveToQuest(unsigned long,unsigned long,const CCharString&);}; //actual default PDB01ACA8D0; only accessed prefix represented\n',''))
ed(S,'0047c420',('template <class _Tp> class vector {\n','template <class _Tp> class allocator { };\ntemplate <class _Tp, class _Alloc = allocator<_Tp> > class vector {\n'),('    void _M_insert_overflow(','protected:\n    void _M_insert_overflow('),('    void push_back(const _Tp& __x);','public:\n    void push_back(const _Tp& __x);'),('template <class _Tp> void vector<_Tp>::push','template <class _Tp, class _Alloc> void vector<_Tp, _Alloc>::push'))
ed(S,'0047b5c0',('namespace N0047b5c0 {\nstruct CWideString {\n    void* m_pData;                               // ref-counted wide string body\n    CWideString(const CWideString& other);       // 0x0099B720\n};\n','class CWideString { public:\n    void* m_pData;                               // ref-counted wide string body\n    CWideString(const CWideString& other);       // 0x0099B720\n};\nnamespace N0047b5c0 {\n'))
ed(S,'0047d78b',('#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE\n','#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE\n#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE\n'),('struct CComponentVector {                            // retail','struct CComponentVector;\nstruct CComponentVector {                            // retail'),('    NUISystem::CComponent** erase(NUISystem::CComponent** first, NUISystem::CComponent** last);   // 0x00485AA7\n',''),
('void clear() { erase(begin(), end()); }','void clear() { ((std::vector<NUISystem::CComponent*>*)this)->erase(begin(), end()); }   // 0x00485AA7'))
hd(S,'engine/CTCInGameMenu.h',('''#pragma pack(push, 1)
class CTCInGameMenu {
public:
''','''#pragma pack(push, 1)
class CTCInGameMenu {
public:
#ifdef FABLE_RETAIL_CTCINGAMEMENU_GETFILENAMELIST_ONE
    // Opt-in (row 0x0047E186 and its caller 0x0062CE60): ?GetFileNameList@CTCInGameMenu@@QAEXAAV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@@Z
    // (all three PDBs; public). The includer has std::vector and CWideString. Declaration only: no layout change.
    void GetFileNameList(std::vector<CWideString>& names);   // 0x0047E186
#endif
'''),base='head')
new(S,'0047e186','''// CTCInGameMenu::GetFileNameList(std::vector<CWideString>& names) -- copy the list of save file names
// Leaf: ?GetFileNameList@CTCInGameMenu@@QAEXAAV?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047E186, thiscall, `ret 4`.
// Name: all three PDB name sets. It assigns the vector at +0x28 (FileNames) through vector<CWideString>::operator= 0x00433DF0; its caller 0x0062CE60 takes the
//   object by the interface 198 (TCI_IN_GAME_MENU).
#pragma optimize("s", on)
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN   // vector<CWideString>::operator= is called out of line
#define FABLE_RETAIL_CTCINGAMEMENU_GETFILENAMELIST_ONE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CTCInGameMenu.h"
void CTCInGameMenu::GetFileNameList(std::vector<CWideString>& names)
{
    names = *(const std::vector<CWideString>*)FileNames;   // +0x28, opaque bytes in this mode of the header
}
''')
ed(S,'0062ce60',('''class CTCHeroSaveGames {                               // interface 0xC6 (descriptive name)
public:
    void GetSaveGameNames(std::vector<CWideString>* names);   // 0x0047E186
};
''','''#define FABLE_RETAIL_CTCINGAMEMENU_GETFILENAMELIST_ONE
#include "engine/CTCInGameMenu.h"                      // interface 0xC6, TCI_IN_GAME_MENU
'''),('CTCHeroSaveGames','CTCInGameMenu'),('saveGames->GetSaveGameNames(&names)','saveGames->GetFileNameList(names)'))
# the signature cache: map<CWideString, bool>
for r in('0047ed0a','005957d9'):
    ed(S,r,('template <class V> struct _Rb_tree_iterator : _Rb_tree_base_iterator {','template <class V> struct _Nonconst_traits { };\ntemplate <class V, class Traits> struct _Rb_tree_iterator : _Rb_tree_base_iterator {'),
    ('typedef _Rb_tree_iterator<V> iterator;','typedef _Rb_tree_iterator<V, _Nonconst_traits<V> > iterator;'),
    ('    template <class _KT> iterator find(','    pair<iterator, bool> insert_unique(const V& v);   // 0x00485E5C\n    template <class _KT> iterator find('),
    ('    pair<iterator, bool> insert_unique(const value_type& v);   // 0x00485E5C\n',''),('{ return insert_unique(v); }','{ return _M_t.insert_unique(v); }'))
A5='template <class _Key, class _Value, class _KeyOfValue, class _Compare, class _Alloc>'
for r in('00485bf0','00485e5c'):
    ed(S,r,('template <class _Value> struct _Rb_tree_iterator {','template <class _Tp> struct _Nonconst_traits { };\ntemplate <class _Pair> struct _Select1st { };\ntemplate <class _Tp> class allocator { };\ntemplate <class _Value, class _Traits> struct _Rb_tree_iterator {'),
    ('typedef _Rb_tree_iterator<_Value> iterator;','typedef _Rb_tree_iterator<_Value, _Nonconst_traits<_Value> > iterator;'),
    ('template <class _Key, class _Value, class _Compare>',A5),('_Rb_tree<_Key, _Value, _Compare>','_Rb_tree<_Key, _Value, _KeyOfValue, _Compare, _Alloc>'),
    ('_Rb_tree<CWideString, _SignatureValue, less<CWideString> >','_Rb_tree<CWideString, _SignatureValue, _Select1st<_SignatureValue>, less<CWideString>, allocator<_SignatureValue> >'))
new(S,'00485a46','''// std::_Rb_tree<CWideString, pair<const CWideString, bool>, ...>::_M_create_node(const value_type& x) -- a new tree node with a copy of the value
// Leaf: ?_M_create_node@?$_Rb_tree@VCWideString@@U?$pair@$$CBVCWideString@@_N@std@@U?$_Select1st@U?$pair@$$CBVCWideString@@_N@std@@@3@U?$less@VCWideString@@@3@V?$allocator@U?$pair@$$CBVCWideString@@_N@std@@@3@@std@@IAEPAU?$_Rb_tree_node@U?$pair@$$CBVCWideString@@_N@std@@@2@ABU?$pair@$$CBVCWideString@@_N@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00485A46, 33 bytes, `ret 4`. Its caller is _M_insert 0x00485BF0 of the same tree (CTCInGameMenu::Signatures).
// Callees: malloc 0x00BFEA0E, the pair's copy constructor 0x004853BD.
// Name: the STLport 4.6 form (_tree.h: protected, _Construct inlined); no PDB name set lists the instance.
#pragma optimize("s", on)
#include <new>
extern "C" void* __cdecl malloc(unsigned int size);
class CWideString;

namespace std {
template <class T1, class T2> struct pair;
template <> struct pair<const CWideString, bool> {
    void* first;                                 // CWideString, one pointer
    bool  second;
    pair(const pair& other);                     // 0x004853BD
};
template <class T> struct less;
template <class P> struct _Select1st;
template <class T> class allocator;
struct _Rb_tree_node_base {
    bool                _M_color;                // +0x00
    _Rb_tree_node_base* _M_parent;               // +0x04
    _Rb_tree_node_base* _M_left;                 // +0x08
    _Rb_tree_node_base* _M_right;                // +0x0c
};
template <class V> struct _Rb_tree_node : public _Rb_tree_node_base {
    V _M_value_field;                            // +0x10
};
template <class K, class V, class S, class C, class A> class _Rb_tree {
protected:
    _Rb_tree_node<V>* _M_create_node(const V& x)
    {
        _Rb_tree_node<V>* node = (_Rb_tree_node<V>*)malloc(sizeof(_Rb_tree_node<V>));
        new (&node->_M_value_field) V(x);
        return node;
    }
};
typedef pair<const CWideString, bool> _SignatureValue;
template _Rb_tree_node<_SignatureValue>* _Rb_tree<CWideString, _SignatureValue, _Select1st<_SignatureValue>, less<CWideString>, allocator<_SignatureValue> >::_M_create_node(const _SignatureValue&);
}
''')
