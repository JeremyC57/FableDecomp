"""imp.py : the implicit form: the constructor rows' classes get the members the destructor home has, so that the compiler writes the class's own destructor.
imp(p,t) = new text, or None where the declared form stays"""
import re
IP='#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#include "engine/CIntelligentPointer.h"                  // ~CBaseIntelligentPointer 0x00A01C10\n'
STR='#define FABLE_RETAIL_CCHARSTRING\n#include "fable_string.h"                                // CCharString() 0x0099E4B0, ~CCharString 0x0099EAE0\n'
DP='#define FABLE_RETAIL_DEF_CLASS_BASE\n#include "engine/CDefPointer.h"                          // CDefPointer<T> (forced-inline release)\n'
def cut(t,start,new='',n=1):
    """replace the class/struct/template definition that begins at the regex start (to its closing `};` line) with new"""
    m=re.search('(?m)^'+start,t); assert m,start
    e=re.compile(r'(?m)^\};.*\n').search(t,m.start()); one=t[m.start():t.index('\n',m.start())+1]
    end=m.start()+len(one) if re.search(r'\};\s*(//.*)?$',one.rstrip()) else e.end()
    return t[:m.start()]+new+t[end:]
def rep(t,a,b,n=1):
    assert t.count(a)==n,(a,t.count(a)); return t.replace(a,b)
def nodtor(t): return rep(re.sub(r'(?m)^[ \t]*virtual ~CAIStateGroup_\w+\(\);.*\n','',t),'#define FABLE_RETAIL_CAISTATEGROUPBASE\n','#define FABLE_RETAIL_CAISTATEGROUPBASE\n#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS          // all virtual functions of the base\n')
def imp(p,t):
    if p=='0066ac80':
        t=cut(t,r'class CBaseIntelligentPointer \{',STR+IP+'#define FABLE_RETAIL_CTHING\n#define FABLE_RETAIL_CTHINGPHYSICAL\n#define FABLE_RETAIL_CTHINGGAMEOBJECT\n#include "engine/CThingSoundEmitter.h"\n'); t=cut(t,r'template <class T> class CIntelligentPointer'); t=cut(t,r'class CCharString \{ public:'); return t
    if p=='006c9fe0':
        t=cut(t,r'struct CDefPointer \{',DP+'class CHeroTitleDef;\n'); t=t.replace('class CDefPointeeBase;\n','',1); return re.sub(r'\bCDefPointer PHeroTitleSubDef;','CDefPointer<const CHeroTitleDef> PHeroTitleSubDef;',t)
    if p=='00785110':
        t=cut(t,r'struct CDefPointerTrackerDef \{',DP); return re.sub(r'\bCDefPointerTrackerDef( +)PDef;','CDefPointer<const CTCVolumeContainmentTrackerDef> PDef;',t)
    if p=='007b0800':
        t=cut(t,r'class CCharString \{ public:',STR); t=cut(t,r'template<class T> class CDefPointer',DP+'#include "engine/CDefClassBase.h"                         // GetSubDef<T>\n'); t=cut(t,r'class CDefClassBase \{ public:'); return t
    if p in('0090059c','009018b8'): return nodtor(t)
    if p=='00903177':
        i=t.index('namespace std {'); j=t.index('\n}\n',i)+3
        return nodtor(t[:i]+'#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE\n#include "stlport/fable_containers.h"                    // ~vector<CIntelligentPointer<CThing> > 0x004406D0\n'+t[j:])
    if p=='00457a83':
        t=cut(t,r'template <class T>\nstruct CRetailVector'); t=cut(t,r'class CSpecialAbilitiesTurncoatSpellDef : public')
        inc='#include "engine/CParentDefClassBase.h"'; i=t.index(inc); t=t[:i]+'#define FABLE_RETAIL_CDEFSTRINGTABLE\n#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CSPECIALABILITIESTURNCOATSPELLDEF_TRANSFER\n#define FABLE_RETAIL_CSPECIALABILITIESTURNCOATSPELLDEF_RTTI_DECLS\n#define FABLE_RETAIL_CSPECIALABILITIESTURNCOATSPELLDEF_COPY_DECLS\n#define FABLE_RETAIL_CSPECIALABILITIESTURNCOATSPELLDEF_CTOR_DECL\n'+t[i:]
        i=t.index('\n',t.index(inc))+1; return t[:i]+'#include "engine/CSpecialAbilitiesTurncoatSpellDef.h"\n'+t[i:]
    if p=='00798e70':
        t=cut(t,r'class CBaseIntelligentPointer \{','#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY\n'+IP); t=cut(t,r'template <class T> class CIntelligentPointer')
        return rep(t,'    FABLE_FORCEINLINE explicit CCustomerVector(','    static void Destroy(CIntelligentPointer<CThingCreatureBase>* pointer) { pointer->~CIntelligentPointer<CThingCreatureBase>(); }\n    static void Destroy(CIntelligentPointer<CThingCreatureBase>* first, CIntelligentPointer<CThingCreatureBase>* last) { for (; first != last; ++first) Destroy(&*first); }\n    ~CCustomerVector() { Destroy(_M_start, _M_finish); if (_M_start != 0) free(_M_start); }\n    FABLE_FORCEINLINE explicit CCustomerVector(').replace('extern "C" void* __cdecl malloc(unsigned int size);','extern "C" void __cdecl free(void* block);             // 0x00BFEA14\nextern "C" void* __cdecl malloc(unsigned int size);',1)
    if p=='007ddf90':
        t=cut(t,r'struct CIntelligentPointerThing : '); t=cut(t,r'struct CIntelligentPointerConstCreature : ')
        t=re.sub(r'\bCIntelligentPointerThing( +)PBurn',r'CIntelligentPointer<CThing>\1PBurn',t); t=re.sub(r'\bCIntelligentPointerConstCreature( +)PSwoop',r'CIntelligentPointer<const CThingCreatureBase>\1PSwoop',t)
        t=rep(t,'    CVector3D() :','    ~CVector3D() { if (_M_start) free(_M_start); }\n    CVector3D() :')
        return t.replace('template <class T> struct SRetailAllocProxy','extern "C" void __cdecl free(void* block);      // 0x00BFEA14\ntemplate <class T> struct SRetailAllocProxy',1)
    if p=='00684420':
        t=t.replace('extern "C" void* __cdecl malloc(unsigned int size);','extern "C" void __cdecl free(void* block);             // 0x00BFEA14\nextern "C" void* __cdecl malloc(unsigned int size);',1)
        # KnownDeeds: the list destructor expanded; PendingDeeds and TransientOffsets: STLport's list, whose base destructor stays a call (0x0042AB73, 0x00450DAB)
        t=rep(t,'        head = sentinel;\n    }\n};\n','        head = sentinel;\n    }\n    void clear() { node* cur = head->next; while (cur != head) { node* tmp = cur; cur = cur->next; free(tmp); } head->next = head; head->prev = head; }\n    ~CRetailList() { clear(); if (head) free(head); }\n};\n')
        t=rep(t,'    SAllocProxy<unsigned char> _M_end_of_storage;\n','    SAllocProxy<unsigned char> _M_end_of_storage;\n    ~CRetailMaskVector() { if (_M_start) free(_M_start); }\n')
        t=rep(t,'    SAllocProxy<float> _M_end_of_storage;\n','    SAllocProxy<float> _M_end_of_storage;\n    ~COpinionSet() { if (_M_start) free(_M_start); }\n')
        t=t.replace('#include "engine/CTCBase.h"','#include "fable_compiler.h"\n#define FABLE_RETAIL_STLP_LIST\n#define FABLE_RETAIL_STLP_LIST_BASE_CTOR_FORCEINLINE\n#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_DECL_ONLY     // ~_List_base<long> 0x0042AB73, <COpinionTransientOffset> 0x00450DAB are calls in retail\n#include "stlport/fable_containers.h"\n#include "engine/CTCBase.h"',1); t=cut(t,r'class CBaseIntelligentPointer \{',STR+DP+IP+'#define FABLE_RETAIL_CTHING\n#include "engine/CThing.h"\n#include "engine/CThingBaseDef.h"                         // GetSubDef<T> 0x00685C00\n#include "engine/COpinionOfHeroDef.h"\n#include "engine/COpinionPersonalityDef.h"\n'); t=cut(t,r'template <class T> class CIntelligentPointer')
        t=re.sub(r'CRetailList<long>( +)PendingDeeds;',r'std::list<long>  \1PendingDeeds;',t); t=re.sub(r'CRetailList<COpinionTransientOffset>( +)TransientOffsets;',r'std::list<COpinionTransientOffset>\1TransientOffsets;',t)
        for c in (r'class COpinionOfHeroDef \{ public:',r'template <class T> class CDefPointer \{ public:',r'class CDefClassBase \{ public:',r'struct CThingDefView \{'): t=cut(t,c)
        t=re.sub(r'CDefPointer<COpinion(\w+)>',r'CDefPointer<const COpinion\1>',t); t=rep(t,'((CThingDefView*)ParentThing)->PDef->GetSubDef(reinterpret_cast<CDefPointer<const COpinionOfHeroDef const>*>(&(PDef)));'if 'CDefPointer<const COpinionOfHeroDef const>*>' in t else '((CThingDefView*)ParentThing)->PDef->GetSubDef(reinterpret_cast<CDefPointer<COpinionOfHeroDef const>*>(&(PDef)));','ParentThing->PeekBaseDef().GetSubDef(&PDef);')
        t=t.replace('PDef->PersonalityIndex','PDef->Personality').replace('PDef->ReactionMaskIndex','PDef->ReactionMask').replace('PDef->DeedMaskIndex','PDef->DeedMask')
        return t
    return None
if __name__=='__main__':
    import os
    S=os.environ['S']
    for p in '0066ac80 006c9fe0 00785110 007b0800 0090059c 009018b8 00903177 00457a83 00798e70'.split():
        try: r=imp(p,open(S+'/research/RS2/rows/%s.cpp'%p).read().replace('\r\n','\n')); print(p,'ok',len(r))
        except Exception as e: print(p,repr(e)[:200])
    import subprocess
    f=subprocess.run(['git','ls-files','rebuild/src/compiled/*_007ddf90.cpp'],capture_output=True,text=True).stdout.strip(); print('007ddf90',len(imp('007ddf90',open(f).read().replace('\r\n','\n'))))
