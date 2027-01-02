import os,re
W=os.environ['W']+'/'; P={p[-12:-4]:p for p in open('w/J/cpps.txt').read().split()}
rd=lambda a:open(W+P[a],encoding='latin1').read().replace('\r\n','\n')
def sub(s,x,y):
    assert s.count(x)==1,(s.count(x),x); return s.replace(x,y)
s=rd('007aefd0')
i=s.index('struct CBaseIntelligentPointer {'); j=s.index('class CBossDef;',i)
s=s[:i]+'class CThingAICreature;\n#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#include "engine/CIntelligentPointer.h"\n#include "stlport/fable_containers.h"\n'+s[j:]
i=s.index('template <class T> class CDefPointer {'); j=s.index('class CTCEntityEvents;',i)
s=s[:i]+'#include "engine/CDefPointer.h"\n#include "engine/CDefClassBase.h"\n'+s[j:]
s=sub(s,'CRetailVector<CBaseIntelligentPointer> HelperCreatures;','std::vector<CIntelligentPointer<CThingAICreature> > HelperCreatures;'); s=sub(s,'CRetailVector<CBaseIntelligentPointer> Effects;','std::vector<CIntelligentPointer<CThing> > Effects;')
s=re.sub(r'\n[^\n]*virtual ~CTCBoss\(\);[^\n]*','',s)
i=re.search(r'^(?!//)',s,re.M).start(); s=s[:i]+'#define FABLE_RETAIL_DEF_CLASS_BASE\n#define FABLE_RETAIL_STLP_VECTOR\n'+s[i:]
open('w/T11/b/007aefd0.cpp','w',encoding='latin1').write(s)
# the bank: the row's classes with the tree's constructor of the home
r=rd('009ac7c0'); h=rd('009ac4d0'); k=re.search(r'^(?!//)',h,re.M).start(); b=r[re.search(r'^(?!//)',r,re.M).start():]
b=sub(b,'    ~_Rb_tree_base() { _M_header.deallocate','    _Rb_tree_base() { _M_header._M_data = 0; _M_header._M_data = _M_header.allocate(1); }\n    ~_Rb_tree_base() { _M_header.deallocate')
b=sub(b,'public:\n    ~_Rb_tree() { clear(); }','''    void _M_empty_initialize()
    {
        this->_M_header._M_data->_M_color = false;
        _M_root() = 0;
        _M_leftmost() = this->_M_header._M_data;
        _M_rightmost() = this->_M_header._M_data;
    }
public:
    _Rb_tree() : _M_node_count(0) { _M_empty_initialize(); }
    ~_Rb_tree() { clear(); }''')
b=sub(b,'    void deallocate(_Tp* __p, unsigned int)','    _Tp* allocate(unsigned int __n) { return __n != 0 ? (_Tp*)malloc(__n * sizeof(_Tp)) : 0; }\n    void deallocate(_Tp* __p, unsigned int)')
b=sub(b,'extern "C" void __cdecl free(','extern "C" void* __cdecl malloc(unsigned int __n);\nextern "C" void __cdecl free(')
open('w/T11/b/009ac4d0.cpp','w',encoding='latin1').write(h[:k]+b)
