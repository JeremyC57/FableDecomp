from hx import *
# cures of the first valid 6b run (30 Dec): five strong homes that landed objects define too; all stand in .cpp files in FableWin.pdb, so they stay strong and share one unit with the other definition
def head(a): return text(W+src(a)).replace('\r\n','\n')
C1='// Unit: the function stands in the text of 0x%s, which %s; one compiland, as in retail (%s, FableWin.pdb).\n'
def thin(a,b,why,cpp,keep):
    t=text(ST+src(a)).replace('\r\n','\n').split('\n'); L=[]
    for l in t:
        if not l.startswith('//'): break
        if any(k in l for k in keep): L.append(l)
    put(a,'\n'.join(L)+'\n'+C1%(b.upper(),why,cpp)+'#include "../%s"\n'%src(b).replace('rebuild/',''))
thin('006bfb10','006c1250','calls it','tc_buyable_house.cpp',('Leaf:','-- ','Retail:'))
thin('006c6010','006c6e80','calls it','tc_hero_opinion_deed_log.cpp',('Leaf:','-- ','Retail:'))
def thin2(a,b,name,what):   # rows that had a text of their own beside the unit that defines them too
    put(a,'// %s -- %s\n// Leaf: %s\n// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s.\n'%(name,what,P[a+'#self'],a.upper())+C1%(b.upper(),'calls it','tc_hero_opinion_deed_log.cpp')+'#include "../%s"\n'%src(b).replace('rebuild/',''))
thin2('006c5630','006c6e80','CTCHeroOpinionDeedLog::PeekPDeedEffectsDef(EOpinionDeedType) const','the effects definition of a deed type')
thin2('006c58f0','006c6e80','CTCHeroOpinionDeedLog::GetDeedFromHandle(long) const','the deed of a handle, or 0')
o='#include "engine/CTCEntityEvents.h"\n'; t=head('006c6e80'); assert t.count(o)==1
put('006c6e80',t.replace(o,o+'''#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
// ~CCountedPointer<CEventBase> in size mode: Fable.exe has its own copy so (0x004D78ED); the functions of this file expand it.
template <> inline CCountedPointer<NEntityEvents::CEventBase>::~CCountedPointer()
{
    if (Info) {
        --Info->RefCount;
        if (Info->RefCount == 0) {
            Info->DeleteFunc(Info->Data);
            delete Info;
        }
    }
    Data = 0;
    Info = 0;
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
'''))
T('006753f0',d('STLP_VECTOR_C STLP_COPY_NOINLINE STLP_DESTROY_RANGE_NOINLINE STLP_VECTOR_CLEAR_DECL STLP_UNINIT_FALSE_FASTCALL_DECL CCHARSTRING CDEFSTRINGTABLE')+i('stlport/fable_map.h CRandomAppearanceMorph')+'''typedef std::pair<unsigned long, CRandomAppearanceMorph::CTextureMorph> CTextureMorphPair;
typedef CVectorMap<unsigned long, CRandomAppearanceMorph::CTextureMorph, CKeyPairCompareLess<unsigned long, CRandomAppearanceMorph::CTextureMorph> > CTextureMorphMap;
namespace std { template <> vector<CTextureMorphPair>& vector<CTextureMorphPair>::operator=(const vector<CTextureMorphPair>&); }   // out of line in retail, 0x006741E0
template std::vector<CTextureMorphMap>& std::vector<CTextureMorphMap>::operator=(const std::vector<CTextureMorphMap>&);
''')
t=text(ST+src('006753f0')); a=t.index('// Shape: STLport 4.6 operator= verbatim'); put('006753f0',t[:a]+'// Shape: STLport 4.6 operator= as the shared headers have it; __copy, _Destroy and _M_clear stay calls.\n'+t[t.index('#define',a):])
# 0x00698B20 keeps its landed own name: 0x00698B50 (same .cpp) needs __forceinline to expand it, so the two cannot share a unit yet
t=text(ST+src('00698b20')).replace('\r\n','\n')
for o,n in ((r'void PlayCameraSoundThroughObservedThing\(const CCharString& sound\) const;','void PlayCameraSound(const CCharString& sound);'),(r'void CGameCameraManager::PlayCameraSoundThroughObservedThing\(const CCharString& sound\) const','void CGameCameraManager::PlayCameraSound(const CCharString& sound)')):
    t,k=re.subn(o,n,t); assert k==1,o
t=re.sub(r'(?m)^// Name:.*\n','',t); t='// CGameCameraManager::PlayCameraSoundThroughObservedThing(const CCharString&) const in both PDBs; this row still has its landed name PlayCameraSound\n'+t.split('\n',1)[1]
t=re.sub(r'(?m)^// Leaf:.*$','// Leaf: '+P['00698b20#self'],t); put('00698b20',t)
