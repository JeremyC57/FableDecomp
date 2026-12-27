# rw.py KIT ROW SPEC : e/ROW.cpp rebuilt on the shared headers: comment head kept, defines (common + D: line), includes (common + I: line), body after '---' in SPEC
import sys,re,os,shutil
S='/tmp/claude-0/s/912842151751/scratchpad/'; K,a,sp=sys.argv[1:4]; E=S+'lanes/CB2/r/%s/e/%s.cpp'%(K,a); B=S+'lanes/CB2/r/%s/bak/lm/%s.cpp'%(K,a)
os.path.exists(B) or shutil.copy(E,B)
t=open(B,encoding='latin-1').read(); i=re.search(r'^(#|class |namespace |struct )',t,re.M).start(); head=t[:i]
s=open(sp).read(); h,body=s.split('\n---\n',1); d=dict(l.split(':',1) for l in h.split('\n') if ':' in l)
for x in d.get('X','').split('|'):   # comment lines that are no longer true
    if x.strip(): head='\n'.join(l for l in head.split('\n') if x.strip() not in l)
CD='CCHARSTRING CCLASS DEF_CLASS_BASE BASE_OBJECT CTCBASE CTHING CTHING_GETTC_EXPANDED CTHINGPHYSICAL CTHINGGAMEOBJECT CTHINGCREATUREBASE CTHINGAICREATURE TARGET_CREATURE_POINTER_OWNER_PASS32 CINTELLIGENTPOINTER CINTELLIGENTPOINTER_ASSIGN C3DVECTOR CAISTATEGROUPBASE CAISTATEGROUPBASE_MEMBERS CAIBRAIN_GETCREATURE CAISTATEGROUPBASE_GETCREATURE'.split()
CI=['fable_string.h','engine/fable_ai_action_enums.h','engine/C3DVector.h','engine/CThingAICreature.h','engine/CAIStateGroupBase.h','engine/CAIBrain.h','engine/CTCTargetingBase.h']
no=d.get('N','').split(); D=[x for x in CD if x not in no]+d.get('D','').split(); I=[x for x in CI if x not in no]+d.get('I','').split()
open(E,'w',encoding='latin-1').write(head.rstrip('\n')+'\n'+''.join('#define %s%s\n'%('' if x.startswith('FABLE_') else 'FABLE_RETAIL_',x) for x in D)+''.join('#include "%s"\n'%x for x in I)+'\n'+body)
