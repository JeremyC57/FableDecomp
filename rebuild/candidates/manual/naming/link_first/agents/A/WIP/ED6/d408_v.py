import sys,os,subprocess; sys.path.insert(0,'.')
from hd import new
S=os.environ['S']; T=open(S+'/oc/d408b.LwAx/novt_d0_00d408b0.cpp',encoding='latin1').read()
CT='inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }\n'; DT='inline NScript::CIsThingConscious::~CIsThingConscious() { }\n'
A='#pragma inline_depth(0)\n'+CT+'#pragma inline_depth()\n'; assert CT in T and DT in T
i=T.index('#pragma inline_depth(0)'); j=T.index(DT)+len(DT); blk=T[i:j]; print(repr(blk[:300]))
M='void NScript::CQ_GuildTrainingScript::CSpeedFriend::Main()\n'; I='#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR\n'; H='#define FABLE_RETAIL_NSCRIPT\n'
def mk(b,idt=0,pre='',post=''):
    t=T[:i]+b+T[j:]; 
    if idt: t=t.replace(H,I+H,1)
    if pre: t=t.replace(M,pre+M)
    return t+post
TMP=lambda t:t.replace('{ NScript::CIsThingConscious conscious(Me); SetPredicate(conscious); }','SetPredicate(CIsThingConscious(Me));')
V={'base':T,'dtor_d0':mk('#pragma inline_depth(0)\n'+CT+DT+'#pragma inline_depth()\n'),'idt_dtor_d0':mk('#pragma inline_depth(0)\n'+CT+DT+'#pragma inline_depth()\n',1),
 'idt_main_d1':mk(A+DT,1,'#pragma inline_depth(1)\n','#pragma inline_depth()\n'),'temp':TMP(T),'temp_dtor_d0':TMP(mk('#pragma inline_depth(0)\n'+CT+DT+'#pragma inline_depth()\n')),
 'dtor_decl':mk(A),'dtor_after':mk(A,0,'',DT),'idt_dtor_after':mk(A,1,'',DT),'idt_temp_d0':TMP(mk('#pragma inline_depth(0)\n'+CT+DT+'#pragma inline_depth()\n',1))}
for k in (1,2,3):
    V['idt_dtor_d%d'%k]=mk(A+'#pragma inline_depth(%d)\n'%k+DT+'#pragma inline_depth()\n',1); V['idt_both_d%d'%k]=mk('#pragma inline_depth(%d)\n'%k+CT+DT+'#pragma inline_depth()\n',1)
for n,t in V.items():
    if len(sys.argv)>1 and n not in sys.argv[1:]: continue
    new('w/try','00d408b0',t); r=subprocess.run(['python3','-B','chk.py','w/try','00d408b0'],capture_output=True,text=True).stdout
    print('==',n,[l[:260] for l in r.splitlines() if l.startswith('00d408b0')])
