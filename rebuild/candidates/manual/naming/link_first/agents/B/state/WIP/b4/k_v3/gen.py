import re,sys
O='/opt/fable_lane/p9_b4/x/v3/'
HM=[l for l in open('/opt/fable_lane/p9_b4/w2/rebuild/src/compiled/00/4e/CActiveFile_OnReadFinished_004e726b.cpp').read().split('\n') if l.startswith('#define') or l.startswith('#include')]
DEF=['#define FABLE_RETAIL_DEF_CLASS_BASE','#define FABLE_RETAIL_CCHARSTRING','#define FABLE_RETAIL_CDEFSTRINGTABLE']
R=['#include "rebuild_abi.h"']; F=['#include "stlport/fable_containers.h"']
T={ # key: (type, defines, includes, clear, assign)
'deg':('CDegradableInfo',[],R+F+['#include "engine/CDegradableInfo.h"'],'004545ca','00454467'),
'tex':('CTextureReplacementDef::CEntry',DEF+['#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29'],R+F+['#include "fable_string.h"','#include "engine/CTextureReplacementDef.h"'],'00456389',None),
'rgb':('CRGBColour',[],R+F+['#include "engine/CRGBColour.h"'],'0045bbb7','0045baaa'),
'rev':('CReverbEnvironmentEntry',DEF+['#define FABLE_RETAIL_CSOUNDDEF_MUSICSETENTRIES','#define FABLE_RETAIL_CSOUNDDEF_ENTRY_VECTORS'],R+F+['#include "fable_string.h"','#include "engine/CSoundDef.h"'],'0046117a','00461017'),
'rea':('std::pair<EReactionSpeechType, long>',[],R+F+['#include "engine/EReactionSpeechType.h"'],'0046324a',None),
'opi':('COpinionDeedReactionDef',DEF,R+F+['#include "fable_string.h"','#include "engine/COpinionDeedReactionDef.h"'],'00471df4','00471cc5'),
'emb':('CSubtitleRenderer::CEmbeddedHighlight',['#define FABLE_RETAIL_CWIDESTRING']+DEF+['#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE','#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDED','#define FABLE_RETAIL_CSUBTITLERENDERER_EMBEDDEDHIGHLIGHT_NATURAL_PACK'],R+F+['#include "fable_string.h"','#include "engine/C2DVector.h"','#include "engine/CSubtitleRenderer.h"'],'004940e3',None),
'exp':('CExplosionRing',['#define FABLE_RETAIL_DYNAMIC_EXPLOSION_PASS29'],R+F+['#include "engine/CExplosionRing.h"'],'004e3088','004e2f56'),
'eng':('CEngineGraphic',[],R+F+['#include "engine/CEngineGraphic.h"'],'004e60ca','004e5f70'),
'tmo':('std::pair<EHeroMorphType, CTextureMorphEntry>',[h for h in HM if 'define' in h],[h for h in HM if 'include' in h],'004e70c1','004e6f74'),
'smo':('std::pair<unsigned long, CSkeletalMorphs::CEntry>',DEF,R+F+['#include "engine/CSkeletalMorphs.h"'],'004e740f','004e72c8'),
'pmo':('std::pair<EHeroMorphType, CParticleMorphs::CEntry>',[h for h in HM if 'define' in h],[h for h in HM if 'include' in h],None,'004e711e'),
'att':('std::pair<EAttackHistoryType, EDamageAttribute>',['#define FABLE_RETAIL_CATTACKHISTORYCOMBO'],R+F+['#include "engine/CAttackHistoryCombo.h"'],'004f962f',None)}
CL=['#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE','#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL']
AS=['VECTOR','VECTOR_C','VECTOR_ALLOCATE_COPY_DECL','VECTOR_CLEAR_DECL','UNINIT_COPY_FORCEINLINE','DESTROY_DISPATCH_FORCEINLINE','COPY_SIZE_FORCEINLINE']
M={'CDegradableInfo':'VCDegradableInfo@@','CTextureReplacementDef::CEntry':'VCEntry@CTextureReplacementDef@@','CRGBColour':'VCRGBColour@@','CReverbEnvironmentEntry':'VCReverbEnvironmentEntry@@','COpinionDeedReactionDef':'VCOpinionDeedReactionDef@@','CSubtitleRenderer::CEmbeddedHighlight':'VCEmbeddedHighlight@CSubtitleRenderer@@','CExplosionRing':'VCExplosionRing@@','CEngineGraphic':'VCEngineGraphic@@',
'std::pair<EReactionSpeechType, long>':'U?$pair@W4EReactionSpeechType@@J@std@@','std::pair<EHeroMorphType, CTextureMorphEntry>':'U?$pair@W4EHeroMorphType@@VCTextureMorphEntry@@@std@@','std::pair<unsigned long, CSkeletalMorphs::CEntry>':'U?$pair@KVCEntry@CSkeletalMorphs@@@std@@','std::pair<EHeroMorphType, CParticleMorphs::CEntry>':'U?$pair@W4EHeroMorphType@@VCEntry@CParticleMorphs@@@std@@','std::pair<EAttackHistoryType, EDamageAttribute>':'U?$pair@W4EAttackHistoryType@@W4EDamageAttribute@@@std@@'}
def LF(t,w):
    m=M[t]; p=m.startswith('U?$pair'); v='?$vector@%sV?$allocator@%s@%s@std@@'%(m,m,'2@' if p else 'std@@')

    return ('?_M_clear@'+v+'IAEXXZ') if w=='c' else ('??4'+v+'QAEAAV01@ABV01@@Z')
def uniq(l):
    r=[]
    for x in l:
        if x not in r: r.append(x)
    return r
for k,(t,d,i,c,a) in T.items():
    v='std::vector<%s%s>'%(t,' ' if t.endswith('>') else '')
    if c: open(O+c+'.cpp','w').write('// Leaf: '+LF(t,'c')+'\n'+'\n'.join(uniq(d+(CL if k in('opi','emb') else [])+i)+['#pragma optimize("s", on)','template void %s::_M_clear();'%v])+'\n')
    if a:
        ds=['#define FABLE_RETAIL_STLP_'+x for x in AS]
        if k=='rgb': ds+=['#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL','#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL']
        elif k!='opi': ds+=['#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27']
        if k=='opi': ds+=['#define FABLE_RETAIL_COPINIONDEEDREACTIONDEF_COPY_DECLS','#define FABLE_RETAIL_STLP_FALSE_TAG_POD','#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL']
        open(O+a+'.cpp','w').write('// Leaf: '+LF(t,'a')+'\n'+'\n'.join(uniq((['#pragma optimize("y", off)'] if k=='rgb' else [])+(['#pragma optimize("s", on)'] if k not in('tmo','pmo') else [])+d+ds+i)+(['#pragma optimize("s", on)'] if k in('tmo','pmo') else [])+['template %s& %s::operator=(const %s&);'%(v,v,v)])+'\n')
