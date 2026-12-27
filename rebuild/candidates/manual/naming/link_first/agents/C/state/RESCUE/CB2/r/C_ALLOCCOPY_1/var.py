"""var.py ROW.. : tries variants of the switches for a _M_allocate_and_copy row until one is EQUAL; writes e/ROW.cpp"""
import sys,subprocess,glob,os,re
S='/tmp/claude-0/s/912842151751/scratchpad'; G=S+'/wt_cb2_g/rebuild/'; R=S+'/lanes/CB2/r/C_ALLOCCOPY_1/'
D='#define FABLE_RETAIL_'
SZ='#pragma optimize("s", on)\n'; FP='#pragma optimize("y", off)\n'+SZ
STR=D+'CCHARSTRING\n'
T={ # row: (pragma, defines, includes, type)
'0045cd9b':(SZ,D+'HERO_MODIFIER_GRAPHICS_PASS29\n','#include "engine/CAppearanceModifierGraphics.h"\n','CAppearanceModifierGraphics::CEntry'),
'0045d125':(SZ,'','#include "rebuild_abi.h"\n#include "engine/CSoundPair.h"\n','std::pair<unsigned long, CSoundPair>'),
'0046656f':(SZ,D+'NSPEECHGAINMANAGER_CDIALOGUELAYERDEF_COPY_CTOR\n'+D+'DEF_CLASS_BASE\n'+STR,'#include "fable_string.h"\n#include "engine/NSpeechGainManager.h"\n','NSpeechGainManager::CDialogueLayerDef'),
'0047197a':(SZ,D+'DEF_CLASS_BASE\n'+STR+D+'CDEFSTRINGTABLE\n'+D+'CIVCOUNTEDPOINTER\n','#include "engine/CAnimationEntry.h"\n','std::pair<unsigned long, CAnimationEntry>'),
'005f83d7':(FP,D+'DEF_CLASS_BASE\n','#include "engine/CDefPointer.h"\nclass CHeroAbilityDef;\n','CDefPointer<const CHeroAbilityDef>'),
'005f8bd8':(FP,'','#include "engine/EHeroAbility.h"\n','std::pair<long, EHeroAbility>'),
'0071f2e0':('',D+'DEF_CLASS_BASE\n','#include "engine/CDefPointer.h"\nclass CThingBaseDef;\n','CDefPointer<const CThingBaseDef>'),
'00800380':('',D+'C2DVECTOR\n','#include "engine/C2DVector.h"\n','std::pair<C2DVector, unsigned char>'),
'00a53650':('',STR+D+'C3DANIMATIONSEQUENCEDATA_READ\n','#include "engine/C3DAnimationSequenceData.h"\n','C3DAnimationSequenceData::C3DVectorWord'),
'00920f90':('','','#include "engine/C3DVector.h"\n','C3DVector'),
}
V={'min':'','ff':D+'STLP_UNINIT_COPY_FORCEINLINE\n','ff+pc':D+'STLP_UNINIT_COPY_FORCEINLINE\n'+D+'QUICK_MENU_PAIR_CONSTRUCT_PASS27\n',
'ff+pa':D+'STLP_UNINIT_COPY_FORCEINLINE\n'+D+'QUICK_MENU_PAIR_ALLOCATE_PASS27\n','ff+pa+pc':D+'STLP_UNINIT_COPY_FORCEINLINE\n'+D+'QUICK_MENU_PAIR_ALLOCATE_PASS27\n'+D+'QUICK_MENU_PAIR_CONSTRUCT_PASS27\n',
'ff+cf':D+'STLP_UNINIT_COPY_FORCEINLINE\n'+D+'STLP_CONSTRUCT_FASTCALL\n'+D+'STLP_CONSTRUCT_FASTCALL_DECL\n','ool':'#define FABLE_STLP_OUTOFLINE_UNINIT_COPY\n','ool+pa':'#define FABLE_STLP_OUTOFLINE_UNINIT_COPY\n'+D+'QUICK_MENU_PAIR_ALLOCATE_PASS27\n','ool+pa+ft':'#define FABLE_STLP_OUTOFLINE_UNINIT_COPY\n'+D+'QUICK_MENU_PAIR_ALLOCATE_PASS27\n'+D+'STLP_FALSE_TYPE_CTOR\n'}
import os
O=os.environ.get('VO','').split()
for a in sys.argv[1:]:
    pr,de,inc,ty=T[a]; s=open(glob.glob(G+'src/compiled/*/*/*_%s.cpp'%a)[0]).read()
    h=''.join(l+'\n' for l in s.split('\n')[:next(i for i,l in enumerate(s.split('\n')) if not l.startswith('//'))])
    best=None
    for v,x in V.items():
        if O and v not in O: continue
        open(R+'e/%s.cpp'%a,'w').write(h+pr+D+'STLP_VECTOR_C\n'+D+'STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22\n'+x+de+('#include "fable_compiler.h"\n' if v.startswith('ool') else '')+'#include "stlport/fable_containers.h"\n'+inc+'template %s* std::vector<%s >::_M_allocate_and_copy<const %s*>(unsigned int, const %s*, const %s*);\n'%(ty,ty,ty,ty,ty))
        o=subprocess.run(['timeout','60','bash',S+'/lanes/CB2/tools/try1.sh','C_ALLOCCOPY_1',a],capture_output=True,text=True,env=dict(os.environ,XF='-IZ:%sinc '%R+os.environ.get('XG',''))).stdout
        l=o.split('\n'); print(a,v,l[0][:150],[z[:160] for z in l[1:] if 'error' in z][:2],flush=True)
        if ' EQUAL' in l[0]: break
