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
SZ_=''.join(D+x+'\n' for x in 'STLP_VECTOR STLP_VECTOR_C STLP_VECTOR_ALLOCATE_COPY_DECL STLP_VECTOR_CLEAR_DECL STLP_UNINIT_COPY_FORCEINLINE STLP_DESTROY_DISPATCH_FORCEINLINE STLP_COPY_SIZE_FORCEINLINE'.split())
O2_=''.join(D+x+'\n' for x in 'STLP_VECTOR STLP_VECTOR_C STLP_VECTOR_ALLOCATE_COPY_DECL STLP_VECTOR_CLEAR_DECL'.split())
PC=D+'QUICK_MENU_PAIR_CONSTRUCT_PASS27\n'; CF=D+'STLP_CONSTRUCT_FASTCALL\n'+D+'STLP_CONSTRUCT_FASTCALL_DECL\n'
O2a=''.join(D+x+'\n' for x in 'STLP_VECTOR_C STLP_VECTOR_ALLOCATE_COPY_DECL'.split())
V={'sz':SZ_,'sz+pc':SZ_+PC,'sz+cf':SZ_+CF,'sz+fc':SZ_+D+'STLP_DESTROY_AUX_FASTCALL\n','o2':O2_,'o2+cl':O2a,'o2+nc':O2a+D+'STLP_COPY_NOINLINE\n#define FABLE_STLP_OUTOFLINE_UNINIT_COPY\n','o2+uc':O2a+'#define FABLE_STLP_OUTOFLINE_UNINIT_COPY\n'}
O1=O2a+D+'STLP_COPY_NOINLINE\n#define FABLE_STLP_OUTOFLINE_UNINIT_COPY\n'
V['n1']=O1+D+'STLP_VECTOR_CLEAR_DECL\n'+D+'STLP_DESTROY_DISPATCH_FORCEINLINE\n'+D+'STLP_DESTROY_AUX_FASTCALL\n'
V['n2']=O1+D+'STLP_DESTROY_DISPATCH_FORCEINLINE\n'+D+'STLP_DESTROY_AUX_FASTCALL\n'
V['n3']=O1+D+'STLP_COPY_SIZE_FORCEINLINE\n'+D+'STLP_DESTROY_DISPATCH_FORCEINLINE\n'
V['n4']=O1+D+'STLP_VECTOR_CLEAR_DECL\n'
V['cp']=O2a+''.join(D+x+'\n' for x in 'STLP_VECTOR_CLEAR_DECL STLP_UNINIT_COPY_FORCEINLINE STLP_DESTROY_DISPATCH_FORCEINLINE STLP_DESTROY_AUX_FASTCALL STLP_FALSE_TAG_POD STLP_COPY_PTRS_FALSE_FASTCALL_DECL'.split())
V['cp+pc']=V['cp']+PC
V['a1']=V['cp+pc'].replace('STLP_DESTROY_AUX_FASTCALL','STLP_DESTROY_AUX_FASTCALL_DECL')+D+'CANIMATIONENTRY_DTOR_DECL\n'
V['a2']=V['cp+pc'].replace('STLP_DESTROY_AUX_FASTCALL','STLP_DESTROY_AUX_NOINLINE_FASTCALL')+D+'CANIMATIONENTRY_DTOR_DECL\n'
V['a3']=V['cp+pc']+D+'CANIMATIONENTRY_DTOR_DECL\n'+D+'STLP_DESTROY_AUX_NOINLINE_FASTCALL\n'
V['b1']=V['sz+pc']+D+'STLP_DESTROY_AUX_FASTCALL_DECL\n'
V['b2']=V['sz+pc']+D+'STLP_DESTROY_AUX_NOINLINE_FASTCALL\n'
M={'0045cc79':'0045cd9b','0045cfde':'0045d125','00466281':'0046656f','00471865':'0047197a','005f9f5a':'005f83d7','005f9074':'005f8bd8','00709660':'007092b0','00721150':'0071f2e0','00800ca0':'00800380','00920ff0':'00920f90','00a54cb0':'00a53650'}
for q,w in M.items():
    if w in T: T[q]=T[w]
import os
O=os.environ.get('VO','').split()
for a in sys.argv[1:]:
    pr,de,inc,ty=T[a]; s=open(glob.glob(G+'src/compiled/*/*/*_%s.cpp'%a)[0]).read()
    h=''.join(l+'\n' for l in s.split('\n')[:next(i for i,l in enumerate(s.split('\n')) if not l.startswith('//'))])
    best=None
    for v,x in V.items():
        if O and v not in O: continue
        open(R+'e/%s.cpp'%a,'w').write(h+pr+x+de+'#include "rebuild_abi.h"\n#include "fable_compiler.h"\n'+'#include "stlport/fable_containers.h"\n'+inc+'template std::vector<%s >& std::vector<%s >::operator=(const std::vector<%s >&);\n'%(ty,ty,ty))
        o=subprocess.run(['timeout','60','bash',S+'/lanes/CB2/tools/try1.sh','C_ALLOCCOPY_1',a],capture_output=True,text=True,env=dict(os.environ,XF='-IZ:%sinc '%R+os.environ.get('XG',''))).stdout
        l=o.split('\n'); print(a,v,l[0][:150],[z[:160] for z in l[1:] if 'error' in z][:2],flush=True)
        if ' EQUAL' in l[0]: break
