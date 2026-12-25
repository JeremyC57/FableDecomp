# c4bt.py: behaviour tests of the _Construct rows: link the row object, one element copied, nothing for a null place
import sys,os
sys.path.insert(0,os.environ['L']+'/t')
from lib import *
S='''class CCharString { public: void* P; CCharString() : P(0) { } CCharString(const CCharString& other); ~CCharString() { } };
'''
P='''template <class A, class B> struct pair { A first; B second; };
'''
N='''namespace std {
%stemplate <class T, class U> void __fastcall _Construct(T* p, const U& value);   // defined by the row
}
'''
X={ # declarations before std, element type, fill statement, compare expression
'00511f10':('','std::pair<const CCharString, long>','e->second = 1234;','d->second == 1234'),
'00511f30':('class C2DVector { public: float X, Y; };\n','std::pair<const CCharString, C2DVector>','e->second.X = 1.5f; e->second.Y = -2.0f;','d->second.X == 1.5f && d->second.Y == -2.0f'),
'006fb1a0':('','std::pair<CCharString, float>','e->second = 3.5f;','d->second == 3.5f'),
'00a537d0':('','std::pair<const CCharString, float>','e->second = 3.5f;','d->second == 3.5f'),
'004b82d0':('','std::pair<CCharString, unsigned long>','e->second = 77;','d->second == 77'),
'006f0560':('class CCombatSequenceBase;\nclass CThingCreatureBase;\nstatic CCombatSequenceBase* __fastcall Create(CThingCreatureBase&, CThingCreatureBase&) { return 0; }\n','std::pair<const CCharString, CCombatSequenceBase* (__fastcall*)(CThingCreatureBase&, CThingCreatureBase&)>','e->second = Create;','d->second == Create'),
'00a6ed60':('class C3DDummyObject { public: long Words[13]; };\n','std::pair<CCharString, C3DDummyObject>','for (int i = 0; i < 13; ++i) e->second.Words[i] = i * 7 + 1;','Words(d->second.Words)'),
'00a2a330':('class CMeshDataBank { public: class CLipSyncEntry { public: CCharString first; unsigned long second; }; };\n','CMeshDataBank::CLipSyncEntry','e->second = 77;','d->second == 77'),
'0086aaf0':('class CRandomAppearanceMorph { public: class CMorphSet { public: class CMorphSetSkeletalMorph { public: CCharString first; long second; }; }; };\n','CRandomAppearanceMorph::CMorphSet::CMorphSetSkeletalMorph','e->second = 77;','d->second == 77'),
'005e0f40':('''class CAnimComponentBase;
struct CPointee { void* Table; long IVRefCount; };                      // CIVCountedPointeeBase: the count at +4
template <class T> class CIVCountedPointer { public: CPointee* Object; };
static CPointee g_pointee = { 0, 3 };
''','std::pair<const CCharString, CIVCountedPointer<CAnimComponentBase> >','e->second.Object = &g_pointee;','d->second.Object == &g_pointee && g_pointee.IVRefCount == 4'),
'00518b60':('''class CStaticMapGenerationVisibiilityInfo { public:
    struct CSeaBodyDesc { CCharString first; long* Start; long* Finish; long* End; };   // the identifier, then the CArray<long>
};
''','CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc','static long maps[3] = { 4, 5, 6 }; e->Start = maps; e->Finish = maps + 3; e->End = maps + 3;','d->Finish - d->Start == 3 && d->Start != maps && d->Start[0] == 4 && d->Start[1] == 5 && d->Start[2] == 6'),
}
def test(a):
    pat=cat()[a]['PassPattern']; dec,ty,fill,cmp=X[a]
    t='// Behaviour test for 0x%s std::_Construct of %s: links the row object. One element is copied\n// (the string through its copy constructor, once), and a null place is left alone.\n#include <stdio.h>\n#include <string.h>\n'%(a.upper(),ty)
    t+=S+dec+N%(P if 'pair' in ty else '')
    t+='\nstatic int g_copies = 0;\nstatic const void* g_place = 0;\nCCharString::CCharString(const CCharString& other) : P(other.P) { ++g_copies; g_place = this; }\n'
    if 'Words(' in cmp: t+='static bool Words(const long* w) { for (int i = 0; i < 13; ++i) if (w[i] != i * 7 + 1) return false; return true; }\n'
    t+='''
typedef %s TElement;
static long g_from[32], g_to[32];
int main()
{
    TElement* e = reinterpret_cast<TElement*>(g_from);
    TElement* d = reinterpret_cast<TElement*>(g_to);
    g_from[0] = 0x1234;                                    // the string's one pointer
    %s
    std::_Construct(d, *e);
    bool ok = g_copies == 1 && g_place == d && g_to[0] == 0x1234 && %s;
    std::_Construct((TElement*)0, *e);
    ok = ok && g_copies == 1;
    printf(ok ? "%s\\n" : "FAIL_%s\\n");
    return ok ? 0 : 1;
}
'''%(ty,fill,cmp,pat,a)
    if a=='005e0f40': t=t.replace('g_copies == 1;\n    printf','g_copies == 1 && g_pointee.IVRefCount == 4;\n    printf')
    return t
for a in X: open(W+'/'+tst(a),'w').write(test(a))
