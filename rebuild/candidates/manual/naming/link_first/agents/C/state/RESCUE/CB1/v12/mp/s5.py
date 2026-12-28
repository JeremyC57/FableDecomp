import re,sys
from sw import *
e=open('e.i',encoding='latin-1').read()
def body(sig):
    i=e.index(sig); j=e.index('\n}\n',i)+3; k=e.index('{',i); return e[k:j]
TT='CUITT'; V='CUIPR'
TD='''namespace std { typedef pair<const unsigned long,NUISystem::CUIState> CUIPR; typedef _Rb_tree<unsigned long,CUIPR,_Select1st<CUIPR>,less<unsigned long>,allocator<CUIPR> > CUITT; typedef map<unsigned long,NUISystem::CUIState> CUIMM;
typedef pair<const CCharString,long> CLPR; typedef _Rb_tree<CCharString,CLPR,_Select1st<CLPR>,less<CCharString>,allocator<CLPR> > CLTT; typedef map<CCharString,long> CLMM; typedef vector<CTCInventoryMap::CUIMiniMapMarker> MMV;
'''
sb=lambda s:s.replace('KeyOfValue()','_Select1st<CUIPR>()').replace('pair<iterator,bool>','pair<CUITT::iterator,bool>')
F={ # name: (mode, text with @ for inline/noinline)
'incr':('s','template<> @ _Rb_tree_node_base* __cdecl _Rb_global<bool>::_M_increment(_Rb_tree_node_base* _M_node)'+(body('_Rb_global<_Dummy>::_M_increment(_Rb_tree_node_base* _M_node)') if '_Rb_global<_Dummy>::_M_increment(_Rb_tree_node_base* _M_node)' in e else '')),
'less':('s','template<> @ bool less<CCharString>::operator()(const CCharString& x,const CCharString& y)const{return x<y;}'),
'prkv':('s','template<> @ CUIPR::pair(const unsigned long& a,const NUISystem::CUIState& b):first(a),second(b){}'),
'itinc':('s','template<> @ _Rb_tree_iterator<CUIPR,_Nonconst_traits<CUIPR> >& _Rb_tree_iterator<CUIPR,_Nonconst_traits<CUIPR> >::operator++(){this->_M_node=_Rb_global_inst::_M_increment(this->_M_node);return *this;}'),
'mfind':('ys','template<> template<> @ _Rb_tree_node<CLPR>* CLTT::_M_find<CCharString>(const CCharString& key)const'+body('    _Rb_tree_node<V>* _M_find(const Key& key)const {').split('\n    }\n')[0]+'\n    }'),
'constr':('s','template<> @ void _Construct(CUIPR* p,const CUIPR& x){new(p)CUIPR(x);}'),
'itdec':('s','template<> @ _Rb_tree_iterator<CUIPR,_Nonconst_traits<CUIPR> >& _Rb_tree_iterator<CUIPR,_Nonconst_traits<CUIPR> >::operator--(){this->_M_node=_Rb_global_inst::_M_decrement(this->_M_node);return *this;}'),
'tlb':('s','template<> @ CUITT::iterator CUITT::lower_bound(const unsigned long& key)'+sb(body('    iterator lower_bound(const K& key) {').split('\n    }\n')[0]+'\n    }')),
'mlb':('s','template<> @ CUIMM::iterator CUIMM::lower_bound(const unsigned long& key){return _M_t.lower_bound(key);}'),
'crnode':('s','template<> @ CUITT::_Link_type CUITT::_M_create_node(const CUIPR& x){_Link_type p=this->_M_header.allocate(1);std::_Construct(&p->_M_value_field,x);return p;}'),
'insert':('ys','template<> @ CUITT::iterator CUITT::_M_insert(_Rb_tree_node_base* raw_x,_Rb_tree_node_base* raw_y,const CUIPR& value,_Rb_tree_node_base* raw_w)'+sb(body('::_M_insert(_Rb_tree_node_base* raw_x'))),
'iu1':('ys','template<> @ pair<CUITT::iterator,bool> CUITT::insert_unique(const CUIPR& v)'+sb(body('::insert_unique(const V& v)'))),
'iu2':('ys','template<> @ CUITT::iterator CUITT::insert_unique(iterator position,const CUIPR& v)'+sb(body('::insert_unique(iterator position,const V& v)'))),
'mfind1':('s','template<> @ CLMM::const_iterator CLMM::find(const CCharString& key)const{return _M_t.find(key);}'),
'mins':('s','template<> @ CUIMM::iterator CUIMM::insert(iterator position,const CUIPR& value){return _M_t.insert_unique(position,value);}'),
'index':('ys','template<> @ NUISystem::CUIState& CUIMM::operator[](const unsigned long& k){iterator i=lower_bound(k);if(i==end()||key_comp()(k,(*i).first))i=insert(i,value_type(k,NUISystem::CUIState()));return (*i).second;}'),
'ovf':('','template<> @ void MMV::_M_insert_overflow(iterator position,const CTCInventoryMap::CUIMiniMapMarker& x,const __false_type&,size_type fillLength,bool atEnd)'+body('::_M_insert_overflow(iterator position,const _Tp& x,const __false_type&').replace('_Tp','CTCInventoryMap::CUIMiniMapMarker')),
}
PR={'':'','s':'#pragma optimize("s", on)\n','ys':'#pragma optimize("y", off)\n#pragma optimize("s", on)\n'}
def block(ks):
    o=TD
    for k,h in ks:
        m,x=F[k]; o+=PR[m]+x.replace('@','inline' if h=='i' else '__declspec(noinline) inline',1)+'\n'+('#pragma optimize("", on)\n' if m else '')
    return o+'}\n'
def put(ks,s=src): i=s.index('using namespace NUISystem;'); return s[:i]+block(ks)+s[i:]
import io,contextlib
def q(ks):
    b=io.StringIO()
    with contextlib.redirect_stdout(b): t('u_'+'_'.join(k+h for k,h in ks),put(ks))
    l=b.getvalue().split('\n'); D=[x for x in l if 'DIFFERS' in x or x.startswith('   ?')]
    print(l[0][:300],'|',len(D),flush=True); 
    if 'NOOBJ' in l[0]: print('\n'.join(x[:230] for x in l[1:6]))
    return D
if __name__=='__main__':
    q([])
    for k in F:
        for h in 'in': q([(k,h)])
