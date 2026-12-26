import glob,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=S+'lanes/CB2/r/C_PERSTAB_1/'; W=S+'wt_cb2_g/rebuild/src/compiled/'
def src(a): return open(glob.glob(W+'*/*/*_%s.cpp'%a)[0]).read()
def one(t,a,b,n=1):
    assert t.count(a)==n,(a,t.count(a)); return t.replace(a,b)
def w(a,t): open(R+'e/%s.cpp'%a,'w').write(t)
NOTE='// Class (account C, 2026-12-26): the shared engine/CPersistContext_TransferableComponent.h in place of a local copy; TransferOut and TransferIn are private there, as in the PDBs.\n'
HOWN='#include "engine/CPersistContext_TransferableComponent.h"\n'
LONGOUT='''#include "engine/CPersistContext_TransferableComponent.h"
%s
template <class T>
void CPersistContext_TransferableComponent<T>::TransferOut(CPersistContext& context, CCharString& out)
{
    long value = (long)*Object;
    CPersistTraitsSLONG::TransferOut(context, out, value);
}

template void CPersistContext_TransferableComponent<%s>::TransferOut(CPersistContext& context, CCharString& out);
'''
SL='#define FABLE_RETAIL_CPERSISTTRAITS_SLONG_ONLY\n#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT\n#include "engine/CPersistTraits.h"\n'
SG='?TransferOut@?$CPersistContext_TransferableComponent@%s@@EAEXAAVCPersistContext@@AAVCCharString@@@Z'
SI='?TransferIn@?$CPersistContext_TransferableComponent@%s@@EAEXAAVCPersistContext@@AAVCStringParser@@@Z'
N={}
OPI=''.join('#define FABLE_RETAIL_%s\n'%x for x in 'CTCBASE DEF_CLASS_BASE CTCCREATUREOPINIONOFHERO CTCCREATUREOPINIONOFHERO_SERIALISE'.split())+'#include "engine/CTCCreatureOpinionOfHero.h"\n\n'
def leaf(t,n): return re.sub(r'(?m)^// Leaf: .*$',lambda m:'// Leaf: '+n,t,count=1)
# int
t=src('004b8680'); h=t[:t.index('class CPersistContext;')]; N['004b8680']=SG%'H'
h=leaf(h,N['004b8680']).replace('CPersistContext_TransferableComponent<ENumAcceptedBoasts>','CPersistContext_TransferableComponent<int>',1)
h=one(h,'// Identity (probable): slot 0','// Identity: slot 0'); h=one(h,'''stored by the landed CPersistContext::Transfer<ENumAcceptedBoasts> 0x004B8D70 (CQuestManager::TransferBoasts' "NumAcceptedBoasts").''','stored by the landed CPersistContext::Transfer<int> 0x004B8D70 (CQuestManager::TransferBoasts\' "NumAcceptedBoasts"). The RTTI of the table has the argument int.')
h=re.sub(r'(?s)TransferOutLong\(CPersistContext&, CCharString&, long\*\) 0x009E2560 \(__fastcall; the landed binding name\)','CPersistTraitsSLONG::TransferOut 0x009E2560 (__fastcall: context ecx, out edx, the value by reference)',h)
h=re.sub(r'(?s)// Shape \(family K075.*?\n(?=\S)','',h) if False else h
w('004b8680',h+NOTE+SL+LONGOUT%('','int'))
# EHeroTrainingStatus
N['0057f95e']=SG%'W4EHeroTrainingStatus@@'
w('0057f95e','''// CPersistContext_TransferableComponent<EHeroTrainingStatus>::TransferOut(CPersistContext& context, CCharString& out) -- writes *Object as a long through CPersistTraitsSLONG::TransferOut
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x0057F95E, thiscall, `ret 8`.
// Identity: slot 0 of the component table that the landed CPersistContext::Transfer<EHeroTrainingStatus> 0x00580371 stores; the RTTI of the table names the argument.
//   The row had the argument NUISystem::ETextAlignement before.
// Callee: CPersistTraitsSLONG::TransferOut 0x009E2560 (__fastcall: context ecx, out edx, the value by reference).
%s#pragma optimize("s",on)
'''%(N['0057f95e'],NOTE)+SL+LONGOUT%('#include "engine/EHeroTrainingStatus.h"\n','EHeroTrainingStatus'))
# EScriptingStateGroups
t=src('007ad7d0'); h=t[:t.index('class CPersistContext;')]; N['007ad7d0']=SG%'W4EScriptingStateGroups@@'
w('007ad7d0',leaf(h,N['007ad7d0'])+NOTE+SL+LONGOUT%('#include "engine/EScriptingStateGroups.h"\n','EScriptingStateGroups'))
# EPlaceInHeroSouls
N['00cdcf60']=SG%'W4EPlaceInHeroSouls@@'
w('00cdcf60','''// CPersistContext_TransferableComponent<EPlaceInHeroSouls>::TransferOut(CPersistContext& context, CCharString& out) -- writes *Object as a long through CPersistTraitsSLONG::TransferOut
// Leaf: %s
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CDCF60, 30 bytes, thiscall, `ret 8`.
// Identity: slot 0 of the component table that the landed CPersistContext::Transfer<EPlaceInHeroSouls> 0x00CDCDD0 stores. The row had a made-up class before.
// Callee: CPersistTraitsSLONG::TransferOut 0x009E2560 (__fastcall: context ecx, out edx, the value by reference).
%s'''%(N['00cdcf60'],NOTE)+'#define FABLE_RETAIL_BASE_OBJECT\n#define FABLE_RETAIL_CCHARSTRING\n#define FABLE_RETAIL_CDATAOUTPUTSTREAM\n#define FABLE_RETAIL_CPERSISTTRAITS_TRANSFEROUT\n#include "engine/CPersistContext.h"\n#include "engine/CDataOutputStream.h"\n#include "engine/CPersistTraits.h"\n'+LONGOUT%('#include "engine/CQ_SunnyvaleMasterData.h"\n','EPlaceInHeroSouls'))
# components with their own traits
def comp(a,T,m,sig,f=lambda t:t):
    t=src(a); i=t.index('class CPersistContext_TransferableComponentGenericType'); j=t.index('template <class T>\nvoid CPersistContext_TransferableComponent<T>::')
    t=t[:i]+HOWN+'\n'+t[j:]; t=t.replace('*TransferableValue)','*Object)').replace(', TransferableValue)',', *Object)')
    k=t.index('class CPersistContext;'); N[a]=(SG if m=='TransferOut' else SI)%('V'+T+'@@')
    hd=leaf(t[:k],N[a]).replace('{ vptr; T* TransferableValue; }','{ vptr; T* Object; }')
    if m=='TransferOut' and T!='C2DVector': pass
    b=t[k:].replace('T* value)','T& value)'); w(a,f(hd+NOTE+b))
def opi(t):
    i=t.index('typedef long EOpinion;'); j=t.index('template <class T> struct CPersistTraits'); return t[:i]+OPI+t[j:].replace('CCharString& out, T& value)','CCharString& out, const T& value)')
comp('006859b0','COpinionTransientOffset','TransferOut',0,opi); comp('00686200','COpinionTransientOffset','TransferIn',0,opi)
def fac(t):
    i=t.index('class CCharString { public: struct SBlock* m_pBlock; };'); j=t.index('template <class T> struct CPersistTraits'); return t[:i]+'class CCharString;\n#define FABLE_RETAIL_CFACTION_CTOR_OUTOFLINE\n#include "engine/CFaction.h"\n\n'+t[j:]
comp('006bad20','CFaction','TransferOut',0,fac); comp('006bace0','CFaction','TransferIn',0,fac)
def vec(t):
    i=t.index('class C2DVector {'); j=t.index('template <class T> struct CPersistTraits'); u=t[j:].replace('    T DefaultVal;\n','    T DefaultVal;\n    CPersistTraits() : DefaultVal(0.0f, 0.0f) { }\n'); return t[:i]+'#define FABLE_RETAIL_C2DVECTOR\n#include "engine/C2DVector.h"\n\n'+u
comp('00800430','C2DVector','TransferOut',0,vec); comp('00800400','C2DVector','TransferIn',0,vec)
# homes of the traits functions
T='COpinionTransientOffset'
t=src('006859f0'); N['006859f0']='?TransferOut@?$CPersistTraits@V%s@@@@QAEXAAVCPersistContext@@AAVCCharString@@ABV%s@@@Z'%(T,T)
t=leaf(t,N['006859f0']).replace('CPersistContext*,CCharString&,const','CPersistContext&,CCharString&,const').replace('(CPersistContext* context,CCharString& text','(CPersistContext& context,CCharString& text').replace('TransferOut(*context, text','TransferOut(context, text')
t=t.replace('class COpinionTransientOffset{ public:int a;float b;int c,d;float e;int f;};\n',OPI)
for o,n in (('a','Opinion'),('b','OffsetPerFrameRunIn'),('c','FramesToRunIn'),('d','FramesOfCappedPeak'),('e','OffsetPerFrameRunOut'),('f','FramesToRunOut')): t=re.sub(r'value\.%s\b'%o,'value.'+n,t)
w('006859f0',t)
t=src('00686240'); N['00686240']='?TransferIn@?$CPersistTraits@V%s@@@@QAEXAAVCPersistContext@@AAVCStringParser@@AAV%s@@@Z'%(T,T)
t=leaf(t,N['00686240']); i=t.index('// Label: the catalog'); j=t.index('// Callees:',i)
t=t[:i]+'''// Naming (account C, 2026-12-26): Ego_r.pdb and FableWin.pdb. Its only caller 0x00686200 is slot 1 of the table 0x0125BAB0 of CPersistContext_TransferableComponent<COpinionTransientOffset>;
//   the writer beside it, 0x006859F0, has the same six members. The row had CAppearanceModifierGraphics::CEntry before, from a catalog label.
'''+t[j:]
i=t.index('class CAppearanceModifierGraphics {'); j=t.index('template <class T> struct CPersistTraits;')
t=t[:i]+OPI+t[j:]
t=t.replace('CPersistTraits<CAppearanceModifierGraphics::CEntry>','CPersistTraits<%s>'%T).replace('CPersistContext* context, CStringParser* parser, CAppearanceModifierGraphics::CEntry* value','CPersistContext& context, CStringParser& parser, %s& value'%T)
t=re.sub(r'CPersistContext\* context, CStringParser\* parser,\n\s*CAppearanceModifierGraphics::CEntry\* value','CPersistContext& context, CStringParser& parser, %s& value'%T,t)
t=t.replace('// CPersistTraits<%s>::TransferIn(CPersistContext* context, CStringParser* parser, CEntry* value) -- text load of one appearance-modifier graphics entry'%T,'// CPersistTraits<%s>::TransferIn(CPersistContext& context, CStringParser& parser, %s& value) -- text load of a transient opinion offset'%(T,T))
b=t.index('template <> struct CPersistTraits<%s>'%T); x=t[b:].replace('parser->','parser.').replace('*context, *parser','context, parser')
for o,n in (('Long00','Opinion'),('Float04','OffsetPerFrameRunIn'),('Long08','FramesToRunIn'),('Long0C','FramesOfCappedPeak'),('Float10','OffsetPerFrameRunOut'),('Long14','FramesToRunOut')): x=x.replace('value->'+o,'value.'+n)
x=x.replace('value.Opinion = CPersist','value.Opinion = (EOpinion)CPersist'); w('00686240',t[:b]+x)
t=src('009e7f00'); N['009e7f00']='?TransferOut@?$CPersistTraits@VC2DVector@@@@QAEXAAVCPersistContext@@AAVCCharString@@AAVC2DVector@@@Z'
t=leaf(t,N['009e7f00']).replace('CPersistContext* context, CCharString* out, C2DVector* value','CPersistContext& context, CCharString& out, C2DVector& value').replace('CPersistContext* context, CCharString* out, T* value','CPersistContext& context, CCharString& out, T& value').replace('    *out +=','    out +=').replace('value->','value.')
i=t.index('class C2DVector {'); j=t.index('template <class T> struct CPersistTraits'); t=t[:i]+'#define FABLE_RETAIL_C2DVECTOR\n#include "engine/C2DVector.h"\n\n'+t[j:].replace('    T DefaultVal;\n','    T DefaultVal;\n'); w('009e7f00',t)
open(R+'names2.tsv','w').write(''.join('%s\t%s\n'%x for x in N.items())); print(' '.join(N))
t=src('0040fa20')
t=one(t,'    void TransferOut(CPersistContext* context, CCharString* out, C2DVector* value);   // 0x009E7F00','    void TransferOut(CPersistContext& context, CCharString& out, C2DVector& value);   // 0x009E7F00')
t=one(t,'CPersistTraits<C2DVector>().TransferOut((&context), (&out), &value.ControlDirection);','CPersistTraits<C2DVector>().TransferOut(context, out, value.ControlDirection);')
w('0040fa20',t)
