"""polish.py : w/USED3A/rebuild/src from U3/final: the weapon unit with the notes of its nine homes, guarded pragmas"""
import os,glob,shutil,re
S=os.environ['S']; K=S+'/keep/ED6/U3/'; W=S+'/wt_ed2/'; D='w/USED3A/'; shutil.rmtree(D+'rebuild/src',ignore_errors=True); os.makedirs(D+'rebuild',exist_ok=True); shutil.copytree(K+'final/rebuild/src',D+'rebuild/src')
F=lambda a: glob.glob(D+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; U='005c3e91'; T='005c47d5 005c4f42 005c574e 005c5f11 005c66b2 005c8176 005c8459 005c9a95'.split()
def head(a):
    o=[]
    for l in open(W+F(a)[len(D):],encoding='latin1').read().split('\n'):
        if l.startswith('#'): break
        o.append(l)
    while o and not o[-1].strip(): o.pop()
    return '\n'.join(o)+'\n'
def rep(t,o,n): assert t.count(o)==1,(o[:50],t.count(o)); return t.replace(o,n)
inc='#include "../src/compiled/00/5c/%s"\n'%os.path.basename(F(U)); print(inc)
for a in T:
    t=head(a)
    if a=='005c66b2': t=rep(t,'//   Ego_r donor order) gets an MSVC-only noinline stand-in that only reads the items, so VC7.1 keeps the second group\'s end pointer in\n','//   Ego_r donor order) stands above it in the unit, so VC7.1 sees that it only reads the items and keeps the second group\'s end pointer in\n')
    if a=='005c8176': t=rep(t,'an MSVC-only noinline stand-in for the PC builder that only reads the items keeps','the PC builder 0x005C47D5 above it in the unit only reads the items, which keeps')
    assert 'stand-in' not in t,a
    t+='// The function stands in the unit of 0x005C3E91 with the eight others of the weapon menus; this row takes its own one from it.\n'+inc; open(F(a),'w',encoding='latin1',newline='').write(t)
t=open(F(U),encoding='latin1').read(); t=rep(t,'// trial unit\n',head(U)+'''// This file holds the nine functions of CTCInventoryWeapons that build the weapon menus, in the order of Fable.exe: 0x005C3E91, 0x005C47D5, 0x005C4F42,
//   0x005C574E, 0x005C5F11, 0x005C66B2, 0x005C8176, 0x005C8459, 0x005C9A95. Fable.exe has other functions of the class between some of them. Each calls the
//   ones above it, and VC7.1 uses what it has read of them, so they stand together. The other eight rows include this file; their notes stand in those files.
''')
L=t.split('\n'); assert sum(l.startswith('// Leaf:') for l in L)==1
o=[]; prev=''
for i,l in enumerate(L):
    m=re.match(r'#pragma (optimize|auto_inline)',l)
    if m and L[i-1]!='#ifdef _MSC_VER': o+=['#ifdef _MSC_VER',l,'#endif']
    else: o.append(l)
t='\n'.join(o)
N={a:re.search(r'CTCInventoryWeapons::(\w+)',head(a))[1] for a in T}
for a in T:
    n=[i for i,l in enumerate(t.split('\n')) if re.search(r'^\S.*CTCInventoryWeapons::%s\('%N[a],l) and not l.startswith('//')]; assert len(n)==1,(a,N[a],n); q=t.split('\n'); q.insert(n[0],'// 0x%s, notes in %s'%(a.upper(),os.path.basename(F(a)))); t='\n'.join(q)
G=lambda x:'#ifdef _MSC_VER\n%s\n#endif\n'%x     # not needed: every function of the nine rows is the same without them (ablation2.txt)
for x in ('#pragma auto_inline(off)','#pragma auto_inline(on)'): assert t.count(G(x))==2; t=t.replace(G(x),'')
for a,x in (('0091e750','__declspec(noinline)'),('00830260','#pragma intrinsic(fmod)')):
    u=open(F(a),encoding='latin1').read(); open(F(a),'w',encoding='latin1',newline='').write(rep(u,G(x),''))
t=re.sub(r'\n{3,}','\n\n',t).rstrip('\n')+'\n'; open(F(U),'w',encoding='latin1',newline='').write(t); print(len(t))
# copies that nothing refers to and that are not the function of Fable.exe: note of the ruling of 2026-12-18, PK_DEBT.tsv
H='?HasTC@CThing@@QBE_NW4ETCInterfaceType@@@Z'; E='??1?$CCountedPointer@VCEventBase@NEntityEvents@@@@QAE@XZ'; PK=[(a,H,'00577ac0') for a in '005c4f42 005c574e 005c5f11 005c66b2 005c8176'.split()]+[('0091e750',E,'00915760')]
for a,s,e in PK:
    u=open(F(a),encoding='latin1').read(); i=u.index('\n#')+1; n='// Pick-any: %s -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x%s\'s copy (EXTRA_RULES 2026-12-18 pick-any debt).\n'%(s,e.upper())
    open(F(a),'w',encoding='latin1',newline='').write(u[:i]+n+u[i:])
os.makedirs(D+'extra',exist_ok=True); open(D+'extra/PK_DEBT.tsv','w').write('address\tsymbol\temitter\n'+''.join('\t'.join(q)+'\n' for q in PK))
# the five includers, text as at the head (they are regraded with the file they include)
for a in '0087e5c0 01216f40 01216f48 01217080 01217088'.split():
    h=glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]; q=D+h[len(W):]; os.makedirs(os.path.dirname(q),exist_ok=True); shutil.copyfile(h,q)
u=open(F('005f519f'),encoding='latin1').read(); open(F('005f519f'),'w',encoding='latin1',newline='').write(rep(u,'\n// Flags:\n','\n// Flags: /Gr\n'))
# step 6b: the copies of functions whose homes are strong in the link come from the file of the home (Option S) or are only declared; GetOpinions stays strong as at the head
import re
H=lambda a: '#include "../src/compiled/%s"\n'%glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0].split('/compiled/')[1]
def ed(a,f): p=F(a); t=open(p,encoding='latin1').read(); u=f(t); assert u!=t; open(p,'w',encoding='latin1',newline='').write(u)
def cut(t,a,b): i=t.index(a); j=t.index(b,i); return t[:i],t[i:j],t[j:]
def e1(t):
    x,_,y=cut(t,'inline float __fastcall GFFloatRandom','void CThingAICreature::'); x=x.replace('#include <math.h>\n',H('004978a0')); x=re.sub(r'\nfloat __fastcall GFFloatRandom[^\n]*\n|long  __fastcall GFROR13[^\n]*\n','',x); return x.rstrip('\n')+'\n\n'+y
def e2(t):
    i=t.index('#define FABLE_RETAIL_CIENGINE_SCREENPOS'); j=t.index('void NShape::CClosedShapeBase::EditorDraw'); return t[:i]+H('00761280')+'\n'+t[j:]
def e3(t): return t.replace('inline void COpinionReactionManager::GetOpinions','void COpinionReactionManager::GetOpinions')
def e4(t):
    i=t.index('inline void CTCContainerRewardHero::GetRewardItems'); i=t.rindex('\n//',0,i)+1; j=t.index('bool CTCContainerRewardHero::RewardHeroWithItems'); u=t[:i]+H('0074e860')+'\n'+t[j:]
    return u.replace('#include "engine/CObjectFamilyDef.h"\n','')
def e5(t):
    for m in ('GETDEF_CTHINGOBJECTDEF_SIZE_BODY','GETDEF_GLOBAL_BODY'): t=re.sub(r'#define FABLE_RETAIL_CDEFINITIONMANAGER_%s[^\n]*\n'%m,'',t)
    k='#include "engine/CGameDefinitionManager.h"\n'; assert t.count(k)==1
    return t.replace(k,k+"""// GetDef<CThingObjectDef> 0x0042B040: the shared template's text (engine/CDefinitionManager.h) as a strong definition, as this row had one;
// other landed rows still define the symbol strongly. Inline-budget: optimize("s", on) round it, because the home is size code (98 bytes; 108 without).
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template <> __declspec(noinline) bool CDefinitionManager::GetDef<CThingObjectDef>(long index, CDefPointer<const CThingObjectDef>* out) const
{
    if (index > 0) {
        CDefPointer<const CDefClassBase> def = GetPDefFromGlobalIndex(index);
        if (def.Get()) {
            out->SetDynamicCast(def);
            return true;
        }
    }
    return false;
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
""")
for a,f in (('00830260',e1),('00761560',e2),('0074ee90',e4),('005e4430',e5),('00701750',e3)): ed(a,f)
# 0x00ac8540 is not in the kit: with the right PaintSegment its copy of ~_List_base<long> 0x0042AB73 is pick-any and differs from the home, which 6b refuses
os.remove(F('00ac8540'))
R=[a for a in open(D+'rows').read().split() if a not in('00ac8540','00cab370','00cac070','01216f40','01216f48','01217080','01217088')]; open(D+'rows','w').write('\n'.join(R)+'\n')
# 0091e750: CEventBase from the shared header; rows that left the kit: no files in the stage
import glob as _g
p=_g.glob(D+'rebuild/src/compiled/00/91/*0091e750.cpp')[0]; x=open(p,encoding='latin1').read(); i=x.index('class CEventBase { public:'); j=x.index('class CEventChildHurtGoToMother : public'); x=x[:i]+x[j:]
k='#include "engine/NEntityEvents_EEventType.h"\n'; assert x.count(k)==1; x=x.replace(k,k+'#include "engine/NEntityEvents_CEventCreatureCharging.h"   // CEventBase, class table 0x0124F2C4\n'); open(p,'w',encoding='latin1').write(x)
for a in ('00ac8540','00cab370','00cac070','01216f40','01216f48','01217080','01217088'):
    for p in _g.glob(D+'rebuild/*/**/*%s*.cpp'%a,recursive=True): os.remove(p); print('out',p[-40:])
p=_g.glob(D+'rebuild/src/compiled/00/70/*00701750.cpp')[0]; x=open(p,encoding='latin1').read(); k='`inline` (a pick-any copy here). It and'; assert x.count(k)==1
x=x.replace(k,'written out here as a strong definition, as this row had one. It and'); open(p,'w',encoding='latin1').write(x)
