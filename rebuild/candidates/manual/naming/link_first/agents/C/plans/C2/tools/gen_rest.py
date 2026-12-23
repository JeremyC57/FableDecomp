# groups P8 (uses of the standing names in single rows) and P9 (rows outside 00CD0000-00F3FFFF: a claim is needed first)
import json
from kits import *
I=src_index();rel=lambda a:I[a][len(W)+1:];D=inp();o=[];x=[];O=o;dec={int(k):v for k,v in json.load(open(ME+'/tmp/decide.json')).items()};NM=[]
def T(a):return open(I[a],encoding='utf-8',errors='surrogateescape',newline='').read().replace('\r\n','\n')
def E(a,old,new,c=1):O.append(dict(file=rel(a),row=a,old=old,new=new,count=c))
def R(a,pat,new,c=1):O.append({'file':rel(a),'row':a,'re':pat,'new':new,'count':c})
def code(a):
    L=T(a).split('\n');i=next(k for k,l in enumerate(L) if l.strip() and not l.startswith('//'));return '\n'.join(L[i:])
# deleting destructors: the destructor call by its own name
def dtor(a,fn,decl,typ,virt=1):
    R(a,r'^void __fastcall %s\(CLandscapeBackgroundPatch\* self\);'%fn,decl)
    t=typ.split('::')[-1];R(a,r'^    %s\(self\);'%fn,'    ((%s*)self)->%s~%s();'%(typ,typ+'::' if virt else '',t))
dtor('00cdbd00','CLandscapeBackgroundPatch_dtor_00cdbc50','namespace NScript { class CQ_AmbushTradersScript { public: struct TeleportData { ~TeleportData(); }; }; }   // 0x00CDBC50\ntypedef NScript::CQ_AmbushTradersScript::TeleportData TeleportData;','TeleportData',0)
dtor('00e839d0','CLandscapeBackgroundPatch_dtor_00e839f0','namespace NScript { class CV_FisticuffsClubScript { public: class CFisticuffsMember { public: virtual ~CFisticuffsMember(); }; }; }   // 0x00E839F0\ntypedef NScript::CV_FisticuffsClubScript::CFisticuffsMember CFisticuffsMember;','CFisticuffsMember')
dtor('00ea5130','CLandscapeBackgroundPatch_dtor','class CEntityScriptBase { public: virtual ~CEntityScriptBase(); };   // 0x00F35B40','CEntityScriptBase')
E('00ecca10','struct T { void Dtor(); void* VecDel(unsigned flags); };','class CEntityScriptBase { public: virtual ~CEntityScriptBase(); };   // 0x00F35B40\nstruct T { void* VecDel(unsigned flags); };')
E('00ecca10','    this->Dtor();','    ((CEntityScriptBase*)this)->CEntityScriptBase::~CEntityScriptBase();')
# scalar deleting destructors made by the compiler
for a,c in(('00f388d0','CGPUScratchBufferTextureManager'),('00f39d10','CSurfaceCompositor')):
    E(a,code(a),'class %s { public:\n    %s() { }\n    virtual ~%s();\n};\nvoid __cdecl operator delete(void* p);\n\n// Fidelity: scaffolding, not retail: the compiler emits the scalar deleting destructor with the vtable, i.e. where an object is made\n%s* Make_%s() { return new %s; }\n'%(c,c,c,c,a,c))
R('00f25cb0',r'^class CUnprovenMember_00f25cb0 \{[^\n]*\n(?:.*\n)*?\};','class CArenaCreatureDef;\nnamespace std {\ntemplate <class T> class allocator;\ntemplate <class T, class A = allocator<T> > class vector { public:   // STLport vector (12 bytes)\n    vector();\n    ~vector();                                              // 0x00F25CE0\n    unsigned char _body[12];\n};\n}')
R('00f25cb0',r'^class CUnprovenDef_00f25cb0 : public CDefPointeeBase \{[^\n]*','class CArenaWaveDef : public CDefPointeeBase {              // both PDBs; the members before +0x2C are not touched here')
R('00f25cb0',r'^    CUnprovenMember_00f25cb0 Member; ','    std::vector<CArenaCreatureDef> Creatures; ')
R('00f25cb0',r'^CUnprovenDef_00f25cb0\* MakeDef_00f25cb0\(\) \{ return new CUnprovenDef_00f25cb0; \}','CArenaWaveDef* MakeDef_00f25cb0() { return new CArenaWaveDef; }')
VEC='class CArenaCreatureDef;\nnamespace std {\ntemplate <class T> class allocator;\ntemplate <class T, class A = allocator<T> > class vector { public:   // STLport vector (12 bytes)\n    T* _M_start;\n    T* _M_finish;\n    T* _M_end_of_storage;\n    %s\n};\n}'
for a,m in(('00f25f50','vector(const vector& other);                           // 0x00F25D20'),('00f25ca0','vector& operator=(const vector& other);                // 0x00F25F90')):
    R(a,r'^struct CArenaCreatureDefVector \{[^\n]*\n(?:.*\n)*?\};',VEC%m);R(a,r'^    CArenaCreatureDefVector Creatures;','    std::vector<CArenaCreatureDef> Creatures;')
for a in('00f25f90','00f25980','00f26920','00f26c30'):
    E(a,'protected:T* _M_allocate_and_copy(unsigned int,const T*,const T*);','protected:template<class I>T* _M_allocate_and_copy(unsigned int,I,I);')
for a,c,n,e,i in(('00f28100','CArenaWaveDef','0x3c','0x00F28170','0x00F281E0'),('00f34c50','CArenaRoundDef','0x38','0x00F34CC0','0x00F34D70'),('00f35450','CHeroSoulsRoundDef','0x38','0x00F354C0','0x00F35570')):
    ac='protected:' if 'IAE' in dec[{'00f28100':166,'00f34c50':187,'00f35450':193}[a]] else 'public:'
    E(a,code(a),'''class %s { public:                       // only the size matters here
    unsigned char _body[%s];
};

namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector { public:   // STLport vector (12 bytes)
    typedef T* iterator;
    typedef unsigned int size_type;
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    iterator erase(iterator first, iterator last);   // %s
    size_type size() const { return size_type(_M_finish - _M_start); }
    void resize(size_type n, const T& value)
    {
        if (n < size())
            erase(_M_start + n, _M_finish);
        else
            _M_fill_insert(_M_finish, n - size(), value);
    }
%s
    void _M_fill_insert(iterator position, size_type n, const T& value);   // %s
};
}

template void std::vector<%s>::resize(unsigned int, const %s&);
'''%(c,n,e,ac,i,c,c))
    if a!='00f28100':NM.append((a,own(a),'?resize@?$vector@V%s@@V?$allocator@V%s@@@std@@@std@@QAEXIABV%s@@@Z'%(c,c,c)))
# SetPredicate of the entity base; CIsThingAlive derives from CPredicateBase
for a in('00d7dd80','00d83dc0','00d88540'):
    R(a,r'^    void RegisterFilter\(CIsThingAlive& filter\);[^\n]*\n','')
    R(a,r'^class CEntityScriptBase \{ public:[^\n]*\n','\\g<0>    void SetPredicate(const NScript::CPredicateBase& predicate);   // 0x00F35B10\n')
    R(a,r'^namespace NScript \{\nclass CIsThingAlive \{ public:','namespace NScript {\nclass CPredicateBase;\nclass CIsThingAlive { public:')
    R(a,r'^(\s+)RegisterFilter\(filter\);',r'\1((CEntityScriptBase*)this)->SetPredicate((const NScript::CPredicateBase&)filter);')
R('00e02e50',r'^    void SetPredicate\(CIsThingAlive& filter\);[^\n]*\n','')
R('00e02e50',r'^class CEntityScriptBase \{ public:[^\n]*\n','\\g<0>    void SetPredicate(const NScript::CPredicateBase& predicate);   // 0x00F35B10\n')
R('00e02e50',r'^(\s+)SetPredicate\(filter\);',r'\1((CEntityScriptBase*)this)->SetPredicate(filter);')
# single uses
E('00ed41d0','    float GetStatueAngle(); ','    float GetTimeOfDayFraction(); ');E('00ed41d0','ParentClass->GetStatueAngle()','ParentClass->GetTimeOfDayFraction()')
E('00d87cb0','    struct CSummonedCreature { static','    struct CSUMMONED_CREATURE { static');E('00d87cb0','&CSummonedCreature::Alloc','&CSUMMONED_CREATURE::Alloc')
for a in('00d907b0','00d90b30'):R(a,r'^struct CQ_HobbeCaveScript \{\n((?:.*\n)*?)\};',r'namespace NScript {\nstruct CQ_HobbeCaveScript {\n\1};\n}\nusing NScript::CQ_HobbeCaveScript;')
E('00e7f410','    void RespawnFishermen();                           // 0x00E7F7F0\n    void RemoveFishermen();                            // 0x00E7FB80\nprivate:\n','private:\n    void RespawnFishermen();                           // 0x00E7F7F0\n    void RemoveFishermen();                            // 0x00E7FB80\n')
E('00cd2c1e','extern void __fastcall AutoTinyScalarDestructor_00cd27b4(void* self);','class CCharString;\nclass CScriptGameResourceObjectScriptedThingBase;\nnamespace std { template <class T1, class T2> struct pair { ~pair(); }; }\ntypedef std::pair<const CCharString, CScriptGameResourceObjectScriptedThingBase> TCastPair;');E('00cd2c1e','    AutoTinyScalarDestructor_00cd27b4(self);','    ((TCastPair*)self)->~TCastPair();                      // 0x00CD27B4')
for a in('00cdb530','00cdb730'):
    E(a,'namespace std {\n','class CScriptThing;\nnamespace std {\ntemplate <class T> class allocator;\ntemplate <class T, class A> class _List_base { public: void clear(); };   // 0x00CD4DF0\n')
    R(a,r'^    void clear\(\); [^\n]*\n','');R(a,r'^    clear\(\);','    ((_List_base<CScriptThing, allocator<CScriptThing> >*)this)->clear();')
for a,f in(('00cd2eb6','__copy'),('00cd3119','__copy_backward')):
    E(a,code(a),"""#pragma optimize("s",on)
#pragma optimize("y", off)              // frame pointer kept in this TU

class CScriptGameResourceObjectScriptedThingBase;
namespace std {
struct __false_type { };
struct random_access_iterator_tag { random_access_iterator_tag() { } };   // user constructor: no zero-initialisation of the 1-byte temporary

template <class _RandomAccessIter, class _OutputIter, class _Distance>
_OutputIter __fastcall %s(_RandomAccessIter __first, _RandomAccessIter __last, _OutputIter __result, const random_access_iterator_tag&, _Distance*);

template <class _InputIter, class _OutputIter>
_OutputIter __fastcall %s_ptrs(_InputIter __first, _InputIter __last, _OutputIter __result, const __false_type&)
{
    return %s(__first, __last, __result, random_access_iterator_tag(), (int*)0);
}

typedef CScriptGameResourceObjectScriptedThingBase TElement;
template TElement* __fastcall %s_ptrs(TElement*, TElement*, TElement*, const __false_type&);
}
"""%(f,f,f,f))
    NM.append((a,own(a),'??$%s_ptrs@PAVCScriptGameResourceObjectScriptedThingBase@@PAV1@@std@@YIPAVCScriptGameResourceObjectScriptedThingBase@@PAV1@00ABU__false_type@0@@Z'%f))
R('00cdbdc0',r'^__declspec\(noinline\) void _M_insert_overflow\(','protected:__declspec(noinline) void _M_insert_overflow(');R('00cdbdc0',r'^void push_back\(const T& value\)','public:void push_back(const T& value)')
E('00f344c0',code('00f344c0'),code('00f344c0').replace('CVtable_012fb778','CFeatDef').replace('struct CFeatDef','class CFeatDef').replace(' : CPSCBase {\n',' : public CPSCBase { public:\n').replace('    CFeatDef();\n','    CFeatDef();                                 // FableWin ??0CFeatDef@@QAE@XZ\n'))
E('00cd3ef0',code('00cd3ef0'),'class CScriptDefinitionManager { public:\n    static CScriptDefinitionManager& __fastcall Get();      // both PDBs ?Get@CScriptDefinitionManager@@SIAAV1@XZ\n};\nextern CScriptDefinitionManager* g_value_0143e920;\nCScriptDefinitionManager& CScriptDefinitionManager::Get() { return *g_value_0143e920; }')
# 00dfde30: vector<CScriptThing> copy constructor over the landed _Vector_base 0x00DFDE90
E('00dfde30',code('00dfde30'),"""class CCPPointerInfo;
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"

namespace std {
template <class T1, class T2> void __fastcall _Construct(T1* p, const T2& value);   // 0x008AC120 for <CScriptThing, CScriptThing>
template <class T> class allocator { public: allocator() { } };   // empty; the user constructor keeps the temporary store-free

template <class T, class A> class _Vector_base { public:
    T* _M_start;
    T* _M_finish;
    T* _M_end_of_storage;
    _Vector_base(unsigned int n, const A& a);                 // 0x00DFDE90
};

static inline CScriptThing* CopyThings(const CScriptThing* first, const CScriptThing* last, CScriptThing* result)
{
    for (; first != last; ++first, ++result)
        _Construct(result, *first);
    return result;
}

template <class T, class A = allocator<T> > class vector : public _Vector_base<T, A> { public:
    unsigned int size() const { return (unsigned int)(this->_M_finish - this->_M_start); }
    A get_allocator() const { return A(); }
    vector(const vector& other) : _Vector_base<T, A>(other.size(), other.get_allocator())
    {
        this->_M_finish = CopyThings(other._M_start, other._M_finish, this->_M_start);
    }
};
}

template std::vector<CScriptThing>::vector(const std::vector<CScriptThing>&);
""")
SM='class CScriptDefinitionManager { public: static CScriptDefinitionManager& __fastcall Get(); };   // 0x00CD3EF0'
R('00f2a0f0',r'^CDefinitionManager\* GFGetPDefinitionManager\(\);[^\n]*',SM);E('00f2a0f0','CDefinitionManager* manager = GFGetPDefinitionManager();','CDefinitionManager* manager = (CDefinitionManager*)&CScriptDefinitionManager::Get();')
R('00cff9a0',r'^    void clear\(\)\n    \{\n        if \(_M_node_count != 0\) \{\n(?:.*\n)*?        \}\n    \}\n','    void clear();                                       // 0x00CD3699 for the cast map, 0x009AACE0 for the argument map\n')
R('00cff9a0',r'^    void clear\(\);  [^\n]*(0x009AACE0 <[^\n]*)\n\};\n','    FABLE_FORCEINLINE void clear() { _M_t.clear(); }    // \\1\n};\ntemplate <> void map<CCharString, CCharString>::clear();   // 0x009AACE0\n')
E('00f359f0',code('00f359f0'),'#define FABLE_RETAIL_CCHARSTRING\n#include "fable_string.h"\n#include "engine/CCountedPointer.h"\n#define FABLE_RETAIL_SUSPENDABLE_PROCESS\n#include "engine/CSpawnedFuncBase.h"\n\nvoid CSpawnedFuncBase::SetFuncAsPaused(bool paused)\n{\n    FuncPaused = paused;\n}\n')
E('00f35a00',code('00f35a00'),'#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_SUSPENDABLE_PROCESS\n#define FABLE_RETAIL_NSCRIPT\n#include "fable_string.h"\n#include "engine/CCountedPointer.h"\n#include "engine/CPredicateBase.h"\n#include "engine/CSpawnedFuncBase.h"\n\nbool CSpawnedFuncBase::TestPredicate() const\n{\n    const NScript::CPredicateBase* predicate = PPredicate.Data;\n    if (!predicate)\n        return true;\n    return (*predicate)();\n}\n')
O=x
for a in('00cb7b00','00cb7b60'):
    E(a,'#include "engine/CSpawnedFuncBase.h"\n','#include "engine/CCountedPointer.h"\n#define FABLE_RETAIL_SUSPENDABLE_PROCESS\n#include "engine/CSpawnedFuncBase.h"\n')
    R(a,r'^struct CSpawnedFuncBaseRetail \{[^\n]*\n(?:.*\n)*?\};\n(?:FABLE_STATIC_ASSERT\([^\n]*\n)*','');R(a,r'^    CSpawnedFuncBaseRetail\* m_pData;  ','    CSpawnedFuncBase*       m_pData;  ')
    R(a,r'^        CSpawnedFuncBaseRetail\* func','        CSpawnedFuncBase* func');E(a,'func->GetAssociatedRegionName()','func->AssociatedRegionName')
R('00cb5d80',r'^CDefinitionManager\* GFGetPDefinitionManager\(\);[^\n]*\n','')
E('00cb5d80','    static void __fastcall Set(CScriptDefinitionManager* manager);','    static CScriptDefinitionManager& __fastcall Get();               // 0x00CD3EF0\n    static void __fastcall Set(CScriptDefinitionManager* manager);')
R('00cb5d80',r'^    GFGetPDefinitionManager\(\)->','    CScriptDefinitionManager::Get().')
R('00cbf647',r'^CDefinitionManager\* GFGetPDefinitionManager\(\);[^\n]*',SM);R('00cbf647',r'^    GFGetPDefinitionManager\(\)->','    ((CDefinitionManager&)CScriptDefinitionManager::Get()).')
for g,l in(('P8',o),('P9',x)):
    with open(ME+'/edits/%s.jsonl'%g,'w') as f:
        for e in l:f.write(json.dumps(e)+'\n')
json.dump(NM,open(ME+'/tmp/P8.names.json','w'))
