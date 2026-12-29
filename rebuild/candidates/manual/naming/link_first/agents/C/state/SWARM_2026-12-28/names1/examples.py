"""examples.py STAGE : texts written by hand that came out right; read them as patterns (the rows belong to several kits).
0066e941 local vector of the row -> std::vector      00550c60 tree base with the real node type      0082b750 list with a member template      00828160 heap helper, own name      007923c0 member template, own name
00abcf10 call through a cast to a vector without layout      00b2efb0 function -> template and its instantiation      0043024e constructor called by name on `this`      0046457d TransferMap / TransferVector
00850240 destructor called with its full name (else a ??_G copy comes in)      006b94e0 iterator with its traits      00540d70 list::insert      00568d40 vector::operator= over a pair, const in the template argument
Stopped by the class rule (a NEW local class with a shared header), shown as what NOT to do: 00a6b000 0045228f 004dbe1d 0045cc79"""
import sys
from ed import ed
def h(a,*s): ed(sys.argv[1],a,*s)
h('0066e941',('CVector<const CBase*>','std::vector<const CBase*>'),('CVector<long>','std::vector<long>'),
 ('''namespace NHeroInformationScreens {
class CBase;
template <class T> class CVector {
''','''namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector {
'''),('''    const T& operator[](unsigned int n) const { return _M_start[n]; }
};
''','''    const T& operator[](unsigned int n) const { return _M_start[n]; }
};
}
namespace NHeroInformationScreens {
class CBase;
'''))
h('00550c60',('''template <class K, class V> class map {
public:
''','''template <class T> struct _Rb_tree_node;
template <class T> class allocator;
template <class T> struct less;
template <class T> struct _Select1st;
template <class T1, class T2> struct pair;
template <class K, class V, class S, class C, class A> struct _Rb_tree {
public:
'''),('    void _M_erase(_Rb_tree_node_base* x);  ','private:\n    void _M_erase(_Rb_tree_node<V>* x);  '),('    void clear()\n','public:\n    void clear()\n'),('_M_erase(_M_header->_M_parent)','_M_erase((_Rb_tree_node<V>*)_M_header->_M_parent)'),
('template <class T> class vector {','''template <class K, class V> class map : public _Rb_tree<K, pair<const K, V>, _Select1st<pair<const K, V> >, less<K>, allocator<pair<const K, V> > > {
};
template <class T> class vector {'''))

h('0082b750',('''struct CIsMarkerBoundToThing {
    CIsMarkerBoundToThing() {}                     // user constructor: no value-initialising byte store
};

struct CMarkerList_0082c6e0 {
    void*         m_pHead;
    void remove_if(CIsMarkerBoundToThing pred);    // 0x0082C6E0
};
''','''namespace std {
template <class T> class allocator;
template <class T, class A> class list { public:
    void*         m_pHead;
    template <class P> void remove_if(P pred);     // 0x0082C6E0
};
}
'''),('class CMiniMapDisplay { public:\n','''class CMiniMapDisplay { public:
    class CMarkerInfo;
    class CIsMarkerAutoMarker { public:
        CIsMarkerAutoMarker() {}                   // user constructor: no value-initialising byte store
    };
'''),('    CMarkerList_0082c6e0 Markers;  ','    std::list<CMarkerInfo, std::allocator<CMarkerInfo> > Markers;  '),('remove_if(CIsMarkerBoundToThing())','remove_if(CIsMarkerAutoMarker())'))
h('00828160',('struct CFaction;\ntemplate<class K,class V> struct pair {','class CRegionConnectionNode;\nnamespace std {\ntemplate<class K,class V> struct pair {'),
 ('typedef pair<int,CCountedPointer<CFaction> > CKeyedCountedPointer;\nstruct CKeyPairCompareLess {int state;','}\ntypedef std::pair<long,CCountedPointer<CRegionConnectionNode> > CKeyedCountedPointer;\ntemplate<class K,class V> class CKeyPairCompareLess { public: int state;'),
 ('namespace FableHeap_00828160 {\n',''),('template<class T,class C> void _Push_heap(T* first,int hole,int top,T value,C comp) {','namespace std {\ntemplate<class It,class D,class T,class C> void __fastcall __push_heap(It first,D hole,D top,T value,C comp) {'),
 (' _Push_heap(first,hole,top,value,comp);',' __push_heap(first,hole,top,value,comp);'),
 ('template void _Push_heap<CKeyedCountedPointer,CKeyPairCompareLess>(CKeyedCountedPointer*,int,int,CKeyedCountedPointer,CKeyPairCompareLess);','template void __fastcall __push_heap(CKeyedCountedPointer*,int,int,CKeyedCountedPointer,CKeyPairCompareLess<long,CCountedPointer<CRegionConnectionNode> >);'))
h('007923c0',('    bool GetDef_007923c0(const CCharString& name, CDefPointer<const CDefClassBase>& out);','    template <class T> bool GetDef(const CCharString& name, CDefPointer<const T>* out) const;'),
 ('bool CDefinitionManager::GetDef_007923c0(const CCharString& name, CDefPointer<const CDefClassBase>& out)\n','class CMessageEventDef;\ntemplate <> bool CDefinitionManager::GetDef<CMessageEventDef>(const CCharString& name, CDefPointer<const CMessageEventDef>* out) const\n'),
 ('        out = def;','        *(CDefPointer<const CDefClassBase>*)out = def;'))
h('00a6b000',('CLocalDetailPlacementGrid','CManagedTextureData'))
h('00abcf10',('template<class T> class CArray','namespace std { template <class T> class allocator; template <class T, class A> class vector { public: void resize(unsigned int, const T&); }; }   // 0x004428F0\ntemplate<class T> class CArray'),('    void Resize(unsigned long, const T&);     // material-index specialization 0x004428F0\n',''),('MaterialIndices.Resize(1, 0)','((std::vector<long, std::allocator<long> >&)MaterialIndices).resize(1, 0)'))
h('0045228f',('class CDefString;\n','class CDataInputStream;\nclass CDefString { public: void TransferBinaryIn(CDataInputStream&); };\n'),('    template <class T> void Transfer(T& value);\n','    template <class T> void Transfer(T& value);\nprotected:\n    void CheckCRC(const char*);\n'),
 ('struct CShadowSceneB { void Put(int v); };\n\nextern void __stdcall PrepShadow(int tag);\n',''),('PrepShadow((int)"")','CheckCRC("")'),('((CShadowSceneB*)p)->Put(self->field24)','((CDefString*)p)->TransferBinaryIn(*(CDataInputStream*)self->field24)'))
h('00b2efb0',('void __fastcall __destroy_aux(CGraphicFrame* first, CGraphicFrame* last,','template <class It> void __fastcall __destroy_aux(It first, It last,'),('        _Destroy(&*first);\n}\n','        _Destroy(&*first);\n}\ntemplate void __fastcall __destroy_aux(CGraphicFrame*, CGraphicFrame*, const __false_type&);\n'))

STD='namespace std {\ntemplate <class T> class allocator;\ntemplate <class T> struct less;\ntemplate <class T> struct _Select1st;\ntemplate <class A, class B> struct pair;\n'
h('0043024e',('namespace std {\nstruct map_T_0043024e {\n    void _Rb_tree_004301c9(char* a, char* b);\n',STD+'''template <class K, class V, class S, class C, class A> class _Rb_tree { public:
    _Rb_tree(const C& compare, const A& a);              // 0x004301C9
};
typedef pair<const unsigned long, unsigned long> CEntry_;
struct map_T_0043024e {
'''),('    _Rb_tree_004301c9(p, q);','    ((_Rb_tree<unsigned long, CEntry_, _Select1st<CEntry_>, less<unsigned long>, allocator<CEntry_> >*)this)->_Rb_tree<unsigned long, CEntry_, _Select1st<CEntry_>, less<unsigned long>, allocator<CEntry_> >::_Rb_tree(*(less<unsigned long>*)p, *(allocator<CEntry_>*)q);'))
h('0045cc79',('struct Record24_0045cc79 {\n unsigned first; unsigned rest[5];\n Record24_0045cc79() {}\n};\ntemplate<class T> class Vector {\npublic:','''namespace std {
template <class T> class allocator;
template<class T, class A> class vector {
protected:
 template <class It> T* _M_allocate_and_copy(unsigned n,It first,It last);
 void _M_clear();
public:'''),(' T* AllocateCopy(unsigned n,const T* first,const T* last);\n void Dispose();\n',''),(' Vector& Assign(const Vector& other) {',' FABLE_FORCEINLINE void Assign(const vector& other) {'),('AllocateCopy(n,other.begin_,other.end_)','_M_allocate_and_copy(n,(const T*)other.begin_,(const T*)other.end_)'),('Dispose()','_M_clear()'),('  return *this;\n }\n};\ntemplate Vector<Record24_0045cc79>& Vector<Record24_0045cc79>::Assign(const Vector<Record24_0045cc79>&);',''' }
};
}
class CAppearanceModifierGraphics { public:
 struct CEntry { unsigned first; unsigned rest[5]; CEntry() {} };
 std::vector<CEntry, std::allocator<CEntry> > Entries;
 CAppearanceModifierGraphics& operator=(const CAppearanceModifierGraphics& other);
};
CAppearanceModifierGraphics& CAppearanceModifierGraphics::operator=(const CAppearanceModifierGraphics& other)
{
 Entries.Assign(other.Entries);
 return *this;
}'''))
h('0046457d',('    void Transfer(std::map<EWorldMapNameGraphic, unsigned long >& value);','    template <class V, class K> void TransferMap(std::map<K, V>& value);'),('    void Transfer(std::vector<unsigned long >& value);','    template <class T> void TransferVector(std::vector<T>& value);'),('context.Transfer(WorldMapRegionName)','context.TransferMap<unsigned long, EWorldMapNameGraphic>(WorldMapRegionName)'),('context.Transfer(HelpScreenGraphics)','context.TransferVector<unsigned long>(HelpScreenGraphics)'))
h('00850240',('extern "C" void __fastcall InnerDtor_0048ca60(void* subAtPlus4);','class C3DVector;\nnamespace std { template <class T> class allocator; template <class T, class A> class _List_base { public: ~_List_base(); }; }   // 0x0048CA60'),('InnerDtor_0048ca60((char*)self + 4);','((std::_List_base<C3DVector, std::allocator<C3DVector> >*)((char*)self + 4))->std::_List_base<C3DVector, std::allocator<C3DVector> >::~_List_base();'))
h('006b94e0',('template <class V> struct _Rb_tree_iterator {','template <class T> struct _Nonconst_traits;\ntemplate <class V, class Tr = _Nonconst_traits<V> > struct _Rb_tree_iterator {'))
h('004dbe1d',('extern void __fastcall AutoTinyScalarDestructor_004d78ed(void* self);','namespace NEntityEvents { class CEventBase; }\ntemplate <class T> class CCountedPointer { public: ~CCountedPointer(); };'),('AutoTinyScalarDestructor_004d78ed(self);','((CCountedPointer<NEntityEvents::CEventBase>*)self)->~CCountedPointer();'))
h('00540d70',('struct CActionListIterator {\n','namespace std {\ntemplate <class T> class allocator;\ntemplate <class T> struct _Nonconst_traits;\ntemplate <class T, class Tr> struct _List_iterator {\n'),
 ('    CActionListIterator(SActionNode* node) : _M_node(node) { }\n    CActionListIterator(const CActionListIterator& other)','    _List_iterator(SActionNode* node) : _M_node(node) { }\n    _List_iterator(const _List_iterator& other)'),
 ('struct CActionList {\n','template <class T, class A> class list { public:\n    typedef _List_iterator<T, _Nonconst_traits<T> > iterator;\n'),
 ('    CActionListIterator end() { return CActionListIterator(_M_node); }\n    CActionListIterator insert(CActionListIterator position, const CCountedPointer<NUISystem::CAction>& value);','    iterator end() { return iterator(_M_node); }\n    iterator insert(iterator position, const T& value);'),
 ('{ insert(end(), value); }\n};\n','{ insert(end(), value); }\n};\n}\ntypedef std::list<CCountedPointer<NUISystem::CAction>, std::allocator<CCountedPointer<NUISystem::CAction> > > CActionList;\n'))
V='std::vector<CElement8, std::allocator<CElement8> >'
h('00568d40',('#include <stddef.h>\n','#include <stddef.h>\nclass CWideString;\nnamespace std {\n'),('struct CElement8 {\n    long m_word0;\n    long m_word4;\n    CElement8& operator=(const CElement8& other);','template <class A, class B> struct pair;\ntemplate <> struct pair<float, CWideString> {\n    long m_word0;\n    long m_word4;'),
 ('extern "C" void* malloc','}\ntypedef std::pair<float, CWideString> CElement8;\nextern "C" void* malloc'),
 ('CElement8* __fastcall UninitializedCopy(const CElement8* first, const CElement8* last,\n                                                  CElement8* result,','namespace std {\ntemplate <class T> class allocator;\ntemplate <class I, class O> O __fastcall __uninitialized_copy(I first, I last, O result,'),
 ('CElement8* __fastcall CopyRange(const CElement8* first, const CElement8* last,\n                                          CElement8* result,','template <class I, class O, class D> O __fastcall __copy(I first, I last, O result,'),('const random_access_iterator_tag&, int*);','const random_access_iterator_tag&, D*);'),
 ('void __fastcall DestroyRange(CElement8* first, CElement8* last);','template <class I> void __fastcall _Destroy(I first, I last);'),
 ('struct CElement8Vector {\n','template <class T, class A> class vector { public:\n'),('    void _M_clear();\n    CElement8Vector& operator=(const CElement8Vector& x);\n};\n','protected:\n    void _M_clear();\npublic:\n    vector& operator=(const vector& x);\n};\n}\n'),
 ('CElement8Vector& CElement8Vector::operator=(const CElement8Vector& x)','template <> %s& %s::operator=(const %s& x)'%(V,V,V)),('UninitializedCopy(x._M_start + size(), x._M_finish,','std::__uninitialized_copy((const CElement8*)(x._M_start + size()), (const CElement8*)x._M_finish,'),('UninitializedCopy(','std::__uninitialized_copy('),('CopyRange(','std::__copy('),('DestroyRange(','std::_Destroy('),(', random_access_iterator_tag()',', std::random_access_iterator_tag()'),(', __false_type()',', std::__false_type()'))
