"""mk1.py : first batch of row texts for C_USED_3 (into w/U3n)"""
import os,glob,re,sys
S=os.environ['S']; X=S+'/lanes/ED2/snap/'; out=os.environ.get('OUT','w/U3n')
def head(a): return open(glob.glob(X+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0],encoding='latin1').read().replace('\r','')
def put(a,t):
    f=glob.glob(X+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; p=out+'/'+f[len(X):]; os.makedirs(os.path.dirname(p),exist_ok=True); open(p,'w',encoding='latin1',newline='').write(t)
def inc(a): return '#include "../src/compiled/%s"\n'%glob.glob(X+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0].split('/compiled/')[1]
def draft(a,c='c1'): return open(glob.glob('w/U3%s/rebuild/src/compiled/*/*/*_%s.cpp'%(c,a))[0],encoding='latin1').read().replace('\r','')
def comments(t): return ''.join(l+'\n' for l in t.split('\n')[:next(i for i,l in enumerate(t.split('\n')) if not l.startswith('//'))])
R={}
def row(f): R[f.__name__[1:]]=f; return f
@row
def r0048e072():
    t=head('0048e072'); own=t[t.index('bool CSubtitleRenderer::IsTextReadyForClickPast() const\n'):]
    return comments(t)+inc('0048de44')+'\n'+own
@row
def r00841fc0():
    t=head('00841fc0')
    return comments(t)+'#define FABLE_RETAIL_STLP_VECTOR_ERASE_CONST_SOURCE\n'+inc('00841de0')+'typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > TString;\ntemplate TString* std::vector<TString>::erase(TString*, TString*);\n'
@row
def r00ac8540():
    t=draft('00ac8540'); a=t.index('namespace std { template<>'); b=t.index('}\n',t.index('\n',a))+2
    return t[:a]+'''// ~_List_base<long> 0x0042AB73 is the size copy of another unit: the destructor stands in size mode here, its clear() is called
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
template <> inline _List_base<long, allocator<long> >::~_List_base()
{
    clear();
    _M_node.deallocate(_M_node._M_data, 1);
}
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
'''+t[b:]

CAM=('extern CEngineCamera* g_pEngineCamera;                             // 0x01436EA0','namespace NEngineInternal { extern CEngineCamera* GPCamera; }      // 0x01436EA0')
def cam(a):
    t=head(a); assert t.count(CAM[0])==1; t=t.replace(*CAM); assert t.count('g_pEngineCamera')==1,t.count('g_pEngineCamera')
    return t.replace('g_pEngineCamera','NEngineInternal::GPCamera')
for _a in ('00b812f0','00b814b0','00b81640'): R[_a]=(lambda a=_a: cam(a))
@row
def r00bd3070():
    t=head('00bd3070'); o='extern CEnginePrimitiveRenderer* g_pEnginePrimitiveRenderer;   // 0x01436E80 (landed spelling, rows 0x00BA9360 / 0x00BA95D0 / 0x00BA9A70)'; assert t.count(o)==1
    return t.replace(o,'namespace NEngineInternal { extern CEnginePrimitiveRenderer* GPPrimitiveRenderer; }   // 0x01436E80').replace('g_pEnginePrimitiveRenderer','NEngineInternal::GPPrimitiveRenderer')
def base(a):
    t=head(a); import re
    i=t.index('\nclass CBaseObject {'); h,b=t[:i],t[i:]
    return h.replace('// Genuine SDK CBaseObject is distinct from Fable engine CBaseObject.','// The SDK class CBaseObject has the name CMyBaseObject in Fable.exe (type descriptor behind the vtable 0x0129D08C): ~CMyBaseObject 0x00CACAF0.')+re.sub(r'\bCBaseObject\b','CMyBaseObject',b)
for _a in ('00cab370','00cac070'): R[_a]=(lambda a=_a: base(a))

@row
def r00b94540():
    t=head('00b94540'); k='#define FABLE_RETAIL_CENGINESCENEMAP_RESIZELEVELS\n'; assert t.count(k)==1
    return t.replace(k,k+'#define FABLE_RETAIL_CENGINESCENEGRID_DTOR_DECL   // ~CEngineSceneGrid 0x00B93E40 deletes the cells: declared, not implicit\n')
@row
def r0091e750():
    t=head('0091e750')
    def cut(a,b,x):
        i=t.index(a); j=t.index(b,i); return t[:i]+x+t[j:]
    t=cut('// out of the loop; GetInterface','// out of the loop; GetInterface','')
    for o,n in (("GetEvent is a same-TU\n// auto_inline(off) stand-in (the template sits next to this function in retail's TU) so the predicate's re-store is hoisted\n","GetEvent is the\n// template of 0x00915760 with its body visible and out of line (it sits next to this function in retail's TU), so the predicate's re-store is hoisted\n"),
                ('#define FABLE_RETAIL_CINTELLIGENTPOINTER\n','#define FABLE_RETAIL_CINTELLIGENTPOINTER\n#define FABLE_RETAIL_STLP_LIST\n#define FABLE_RETAIL_STLP_LIST_REVERSE\n')):
        assert t.count(o)==1,o; t=t.replace(o,n)
    i=t.index('// NF72 (round 7, q10865): the GetEvent stand-in'); j=t.index('// Naming (NF568'); t=t[:i]+t[j:]
    i=t.index('namespace NEntityEvents {'); j=t.index('class CCharString { public:')
    t=t[:i]+'''#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/NEntityEvents_EEventType.h"
namespace NEntityEvents {
class CEventBase { public:                     // the first slots
    virtual ~CEventBase();
    virtual EEventType GetType() const;
    long WorldFrame;                         // +0x04
};
class CEventChildHurtGoToMother : public CEventBase { public:
    static EEventType __fastcall StatGetType() { return EVENT_CHILD_HURT_GO_TO_MOTHER; }
    CBaseIntelligentPointer PChild;             // +0x08
};
class CIsEventOfType { public:
    EEventType Type;
    CIsEventOfType(EEventType type) : Type(type) { }
    bool operator()(const CEventBase* event) const { return event->GetType() == Type; }
};
}
class CTCEntityEvents { public:                        // interface 0x42
    unsigned char _base[0x0c];                         // CTCBase
    std::list<CCountedPointer<NEntityEvents::CEventBase> > Events;              // +0x0C
    template<class E, class F> bool GetEvent(E** out, const F& filter) const;   // <CEventChildHurtGoToMother, CIsEventOfType>: 0x00915760
};
// The body of engine/CTCEntityEvents.h (FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY), out of line as in retail's TU
template<class E, class F>
#ifdef _MSC_VER
__declspec(noinline)
#endif
bool CTCEntityEvents::GetEvent(E** out, const F& filter) const
{
    for (std::list<CCountedPointer<NEntityEvents::CEventBase> >::const_reverse_iterator it = Events.rbegin(); it != Events.rend(); ++it) {
        CCountedPointer<NEntityEvents::CEventBase> event = *it;
        if (event->GetType() == E::StatGetType() && filter(event.Get())) {
            *out = static_cast<E*>(event.Get());
            return true;
        }
    }
    return false;
}

'''+t[j:]
    return t.replace('NEntityEvents::CIsEventOfType(0x18)','NEntityEvents::CIsEventOfType(NEntityEvents::EVENT_CHILD_HURT_GO_TO_MOTHER)')

def focal(a,extra):
    t=head(a); i=t.index('namespace NGraphicAppearance {'); ext='extern const CCharString MAIN_FOCAL_POSITION_NAME;\n'+('extern const CCharString TARGETING_CURSOR_POSITION_NAME;\n' if 'TARGETING_CURSOR_POSITION_NAME' in t else '')
    return comments(t)+'// GetHelperPoint 0x004C0560 stands in this unit with the body of its own row (Fable.exe: the same file).\n'+''.join('#define FABLE_RETAIL_%s\n'%d for d in extra)+inc('004c0560')+ext+t[i:]
R['004c1060']=lambda: focal('004c1060',[])
R['004c10e0']=lambda: focal('004c10e0',['CTCGRAPHICAPPEARANCE_STATIC_FOCAL','PCMOUSELOOK_PASS24'])
@row
def r00a3d3e0():
    t=head('00a3d3e0'); i=t.index('#include <stddef.h>'); b=t[i:]
    x=b.index('class C3DAnimationStateAlpha {'); y=b.index('namespace std {'); b=b[:x]+inc('00a3cf20')+b[y:]
    b=b.replace('struct random_access_iterator_tag { random_access_iterator_tag() { } };\n','')
    x=b.index('template <class _RandomAccessIter, class _OutputIter, class _Distance>'); y=b.index('template <class _Tp>\ninline _Tp* __copy_ptrs'); b=b[:x]+b[y:]
    return t[:i]+'// __copy 0x00A3CF20 and the element class stand in this unit with the text of its own row: the implicit assignment copies the four data fields.\n'+b

@row
def r00701750():      # needs /Gr in the catalog
    return draft('00701750','c2')
@row
def r0050a650():      # needs /Gr in the catalog
    return draft('0050a650')
def defs(*rows):
    L=[]
    for a in rows:
        for l in head(a).split('\n'):
            if l.startswith('#define FABLE'):
                l=l.split('//')[0].rstrip()
                if l not in L: L.append(l)
    return L
@row
def r005f519f():
    t=head('005f519f'); i=t.index('NUISystem::CComponent* CTCInventoryAbilities::ConstructScreen('); j=t.index('NUISystem::CComponent* CTCInventoryAbilities::GetExpressionsListUIComponent(long& count')
    no=os.environ.get('NODEF','').split(); first=os.environ.get('ORD','005f4c8f 005eeff2').split()
    D=[d for d in defs(*os.environ.get('DEF','005f519f 005eeff2 005f4c8f').split()) if d.split()[1] not in no]
    pre=os.environ.get('PRE','#include "engine/ETCInterfaceType.h"|#include "engine/CThing.h"|#include "engine/CThingBaseDef.h"|#include "engine/CGameDefinitionManager.h"').replace('|','\n')+'\n'
    return comments(t)+'\n'.join(D)+'\n'+pre+inc(first[0])+inc(first[1])+t[i:j].rstrip('\n')+'\n'
@row
def r005e4430():
    t=head('005e4430'); i=t.index("// As at HEAD: a visible body that stands in for GetDef<CThingObjectDef>"); j=t.index('#endif\n',t.index('#pragma auto_inline(on)',i))+7; t=t[:i]+t[j:]
    k='#include "engine/CQuestManager.h"\n'; x=t.index('#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD') if '#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD' in t else None
    n='#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY\n#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_CTHINGOBJECTDEF_SIZE_BODY   // the copy of GetDef<CThingObjectDef> is its home 0x0042B040\n'
    if x is None: n+='#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD\n'
    x=t.index('#define FABLE'); return t[:x]+n+t[x:]
if __name__=='__main__':
    L=sys.argv[1:] or sorted(R)
    for a in L: put(a,R[a]())
    open(out+'/rows','w').write('\n'.join(L)+'\n')
