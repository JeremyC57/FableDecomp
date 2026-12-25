"""mutants2.py: 11 mistakes in the sources or in the header's new part, as kits in/_MUTS0.._MUTS2; every one must fail its test"""
import os,shutil,re
P='SDIR/lanes/CB3/script1/'; I=P+'../in/'
src=[x for x in open(P+'mutants.py').read().split('\n') if x.startswith(('M=',' {'))]; exec('\n'.join(src)); M[1]['00e1bc70']=('   --ParentClass->NumberOfScreamersAlive;','')
h=open(P+'hdr/CPersonalScript_GlobalThingsScript.h').read(); q='{ PMasterData = (CQ_SunnyvaleMasterData*)data; }'; ini=re.search(r'\n *virtual void Init\(\);[^\n]*',h); assert h.count(q)==1 and ini
H=[h.replace(q,'{ PMasterData = 0; }'),h.replace(ini[0],'',1),h.replace(q,q+'\n    virtual ~CArcheryCompetitionSignpost() { Game = 0; operator delete(0); }')]
kits=[{k:v for k,v in M[0].items() if k!='00cded90'},M[1],{'00cded90':None}]
for i,m in enumerate(kits):
    D=I+f'_MUTS{i}/'; [os.makedirs(D+x,exist_ok=True) for x in('src','tests','hdr')]
    for f in os.listdir(P+'hdr'): shutil.copy(P+'hdr/'+f,D+'hdr/')
    open(D+'hdr/CPersonalScript_GlobalThingsScript.h','w').write(H[i])
    for r,v in m.items():
        t=open(P+f'src/{r}.cpp').read()
        if r not in('00cdeb40','00cded90'): a,b=v; k=t.rfind(a); assert k>=0,(r,a); t=t[:k]+b+t[k+len(a):]
        open(D+f'src/{r}.cpp','w').write(t); shutil.copy(P+f'tests/{r}.cpp',D+'tests/')
    if i==2: shutil.copy(P+'src/00cdeb40.cpp',D+'src/')
    open(D+'rows.txt','w').write('\n'.join(m)+'\n')
