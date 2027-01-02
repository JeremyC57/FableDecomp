"""src.py : texts of C_NAMES2_3"""
def d(s): return ''.join('#define FABLE_RETAIL_%s\n'%x for x in s.split())
IT='U?$_List_iterator@PAVCThingGameObject@@U?$_Const_traits@PAVCThingGameObject@@@std@@@'; LI='?$list@PAVCThingGameObject@@V?$allocator@PAVCThingGameObject@@@std@@@std@@'
LEAF={'0092b2b0':'?size@'+LI+'QBEIXZ','0092b230':'??0'+IT[1:]+'std@@QAE@PAU?$_List_node@PAVCThingGameObject@@@1@@Z','0092b240':'??E'+IT[1:]+'std@@QAEAAU01@XZ',
'0092b250':'?begin@'+LI+'QBE?A'+IT+'2@XZ','0092b260':'?end@'+LI+'QBE?A'+IT+'2@XZ',
'0092b270':'??$__distance@'+IT+'std@@@std@@YAHAB'+IT+'0@0ABUinput_iterator_tag@0@@Z','0092b290':'??$distance@'+IT+'std@@@std@@YAHAB'+IT+'0@0@Z',
'00ad01f0':'?_S_minimum@?$_Rb_tree@KU?$pair@$$CBKM@std@@U?$_Select1st@U?$pair@$$CBKM@std@@@2@U?$less@K@2@V?$allocator@U?$pair@$$CBKM@std@@@2@@std@@KAPAU?$_Rb_tree_node@U?$pair@$$CBKM@std@@@2@PAU32@@Z',
'0041c7e0':'?_S_minimum@_Rb_tree_node_base@std@@SAPAU12@PAU12@@Z'}
T7=('0092b230','0092b240','0092b250','0092b260','0092b270','0092b290'); PAR={a:'0092b2b0' for a in T7}; FLAGS={}; SAME=[]
C='include/stlport/fable_containers.h'; M='include/stlport/fable_map.h'; V='#ifdef FABLE_RETAIL_STLP_VSYNC_LIST\n'; V2='#if defined(FABLE_RETAIL_STLP_VSYNC_LIST) || defined(FABLE_RETAIL_STLP_LIST_NODE_CTOR)'
def sw(line,note=''): return (C,V+line,V2+note+'\n'+line)
HED=[sw('    _List_iterator(_List_node<_Tp>* x) : _List_iterator_base(x) { }\n','   // NODE_CTOR: opt-in (row 0x0092B2B0, unit of 0x0092B230): the constructor takes _List_node<_Tp>*, the base keeps its bodies'),
sw('    iterator begin() { return iterator((_List_node<_Tp>*)this->_M_node._M_data->_M_next); }\n'),sw('    const_iterator begin() const { return const_iterator((_List_node<_Tp>*)this->_M_node._M_data->_M_next); }\n'),
(M,'''    static _Rb_tree_node_base* _S_minimum(_Rb_tree_node_base* x);       // 0x0041C7E0
''','''#ifndef FABLE_RETAIL_STLP_TREE_SMINIMUM
    static _Rb_tree_node_base* _S_minimum(_Rb_tree_node_base* x);       // 0x0041C7E0
#endif
'''),
(M,'''    static _Rb_tree_node_base* _S_maximum(_Rb_tree_node_base* x);       // 0x0041C800
#endif
''','''    static _Rb_tree_node_base* _S_maximum(_Rb_tree_node_base* x);       // 0x0041C800
#endif
#ifdef FABLE_RETAIL_STLP_TREE_SMINIMUM
    // Opt-in (rows 0x0041C7E0 / 0x00AD01F0): the body in the class, as the landed tree rows have it (0x00835140 and others). Retail keeps it at
    // 0x0041C7E0 and expands it in the _S_minimum of a tree below.
    static _Rb_tree_node_base* _S_minimum(_Rb_tree_node_base* x) { while(x->_M_left!=0) x=x->_M_left; return x; }
#endif
'''),
(M,'''    static _Link_type& __fastcall _S_left(_Link_type x){return (_Link_type&)x->_M_left;}
''','''    static _Link_type& __fastcall _S_left(_Link_type x){return (_Link_type&)x->_M_left;}
#ifdef FABLE_RETAIL_STLP_TREE_SMINIMUM
    static _Link_type _S_minimum(_Link_type x) { return (_Link_type)_Rb_tree_node_base::_S_minimum(x); }   // cdecl, as the same rows have it; map<unsigned long,float>: 0x00AD01F0
#endif
''')]
NC='; no caller and no stored address in Fable.exe'
def head(what,a,rest,conv,more=NC): return '// %s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %s%s.\n%s'%(what,LEAF[a],a.upper(),conv,more,rest)
def texts(src):
    T={}
    T['0092b2b0']=head('std::list<CThingGameObject*>::size() const -- STLport stl/_list.h: the distance from begin() to end(), counted node by node','0092b2b0',
    '''// Name: FableWin.pdb has size() of this list in ai_state_group_apprentice_hero.obj; the function stands behind CAIStateGroup_ApprenticeHero::Update 0x0092B110 of the same object.
// Unit: the inline functions that this one uses, in the order in which VC7.1 writes them, which is the order of their addresses. Thin rows of this file: the constructor of the const_iterator
//   0x0092B230, its ++ 0x0092B240, begin() const 0x0092B250, end() const 0x0092B260, std::__distance 0x0092B270, std::distance 0x0092B290. Here all of them are expanded.
// The element had a made-up type with the address in its name before, another one in each of the seven rows.
''','24 bytes, thiscall')+d('STLP_LIST STLP_LIST_SIZE_DISTANCE STLP_LIST_NODE_CTOR')+'''#include "stlport/fable_containers.h"
class CThingGameObject;

typedef std::list<CThingGameObject*> TGameObjectList;
template size_t TGameObjectList::size() const;
'''
    N='// Name: descriptive (no PDB has STLport); list and place as in the unit.\n'
    for a,what,conv in (('0092b230','std::list<CThingGameObject*>::const_iterator::const_iterator(_List_node<CThingGameObject*>*) -- the iterator at this node','11 bytes, thiscall, returns this, `ret 4`'),
        ('0092b240','std::list<CThingGameObject*>::const_iterator::operator++() -- to the next node','9 bytes, thiscall, returns this'),
        ('0092b250','std::list<CThingGameObject*>::begin() const -- the iterator at the first node, in the place that the caller gives','13 bytes, thiscall, `ret 4`'),
        ('0092b260','std::list<CThingGameObject*>::end() const -- the iterator at the head node, in the place that the caller gives','11 bytes, thiscall, `ret 4`'),
        ('0092b270','std::__distance<std::list<CThingGameObject*>::const_iterator>(first, last, const input_iterator_tag&) -- counts the steps from first to last','26 bytes, cdecl'),
        ('0092b290','std::distance<std::list<CThingGameObject*>::const_iterator>(first, last) -- the call of std::__distance, expanded','26 bytes, cdecl')):
        n=N if a!='0092b290' else N+'//   __distance 0x0092B270 has the same bytes; VC7.1 writes __distance first, then distance.\n'
        T[a]=head(what,a,n,conv)+'// Unit: Option S thin row (owner ruling 2026-11-24) of 0x0092B2B0; it has no code of its own.\n#include "../src/compiled/%s"\n'%src('0092b2b0')
    T['00ad01f0']=head('std::_Rb_tree<unsigned long, pair<const unsigned long, float>, ...>::_S_minimum(_Rb_tree_node*) -- STLport stl/_tree.h: the leftmost node, by the function of the node base, expanded','00ad01f0',
    '''// Name: descriptive (no PDB has STLport). Fable.exe has 26 functions with these bytes, each with the _S_maximum of the same tree behind it; the one of the node base itself is 0x0041C7E0.
//   Three stand in lib_3d_quadric_optimiser_internals.obj: 0x00ACF450, 0x00AD01F0, 0x00AD0250. That object has three copy constructors of trees that use them: set<unsigned long> 0x00AD3A10,
//   map<unsigned long, float> 0x00AD4210 and map<unsigned long, CContractionReference> 0x00AD5920. VC7.1 writes both groups in the same order, so the three are paired by order only.
''','26 bytes, cdecl')+d('STLP_MAP STLP_TREE_SMINIMUM')+'''#include "stlport/fable_map.h"

typedef std::pair<const unsigned long, float> TGroupWeight;   // an element of COptimisedVertex::Groups
typedef std::_Rb_tree<unsigned long, TGroupWeight, std::_Select1st<TGroupWeight>, std::less<unsigned long>, std::allocator<TGroupWeight> > TGroupTree;
template std::_Rb_tree_node<TGroupWeight>* TGroupTree::_S_minimum(std::_Rb_tree_node<TGroupWeight>*);
'''
    T['0041c7e0']=head('std::_Rb_tree_node_base::_S_minimum(_Rb_tree_node_base*) -- STLport stl/_tree.h: the leftmost node of a subtree','0041c7e0',
    '''// Callers: 0x00429366 (by `jmp`), 0x0042A424, 0x0042CEBE, 0x0053CBE9, all in tree functions.
// Name: descriptive (no PDB has STLport); the landed callers bind it. The body is in the class, in stlport/fable_map.h, so the function is pick-any.
''','26 bytes, cdecl',more='')+d('STLP_MAP STLP_TREE_SMINIMUM')+'''#include "stlport/fable_map.h"
namespace {
// Fidelity: scaffolding, not retail. Its use makes the compiler write the function; internal to this unit, never called.
std::_Rb_tree_node_base* FindMinimum(std::_Rb_tree_node_base* node) { return std::_Rb_tree_node_base::_S_minimum(node); }
std::_Rb_tree_node_base* (*const FindMinimumUse)(std::_Rb_tree_node_base*) = &FindMinimum;
}
'''
    return T
