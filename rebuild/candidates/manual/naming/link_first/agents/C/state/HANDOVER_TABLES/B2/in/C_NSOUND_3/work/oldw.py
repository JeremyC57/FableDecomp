"""oldw.py: the names that the kit takes away (HAND.tsv, and the words of the coordinator), looked up in the sources and tests of all rows: 64 of the kit, the joined rows (own files where the kit gives them, else HEAD's)"""
import re,glob,os
L='SCRATCH/lanes/CD2/'; N=L+'n3/'; I=L+'in/C_NSOUND_3/'
own=open(N+'rows.txt').read().split(); J=[r for r in open(N+'joined.txt').read().split() if r not in own]
FINE={'CHelper',  # also the tests' own word for the two queues in the six unwind rows of 0x00C11D00
 'GetSize','SetTarget','ov_open','LimitA','LimitB','GetDuration','Initialize','CreateSample','StartSound','TimeStep','GetDefaultSettings','CSoundFormat','CPooledResourceManager','CSampleInfo','CMarkedBufferOwner_00c43810','ACSoundEventPool','VCSoundEvent','Update','Insert','Release','Query','Refresh','Step','Advance','Find','Attach','Get'}
W={'CProcessor_00c09110','CSBAgents','CSBDefaultAgents','WorldKey','FrameUpdate','WaitForSprite','AgentCount','CBankDataOwner','RangeMin','RangeMax','SStreamSegment','SReadRequest','CTarget','SEventLevel','SAudioFormatDesc','GetItemStatistics','CPanelItemStats','CActionList','CItemList','CProfileLock','CHelper','CPart3c'}
for l in open(I+'HAND.tsv').read().split('\n')[1:]:
    q=l.split('\t')
    if len(q)<4 or q[1].startswith('__'): continue
    wa=set(re.findall(r'[A-Za-z_]\w{4,}',re.sub(r'@@.*','',re.sub(r'^\?+[_01$]*','',q[1])))); W|={x for x in wa if x not in set(re.findall(r'[A-Za-z_]\w{4,}',q[2]))}
W-=FINE; rx=re.compile(r'\b('+'|'.join(map(re.escape,sorted(W,key=len,reverse=True)))+r')\b'); n=0
def look(r,k,f):
    global n
    for i,l in enumerate(open(f,errors='replace')):
        l2=re.sub(r'#include "\.\./src/compiled/[^"]*"','',l); m=sorted(set(rx.findall(l2)))
        if m: n+=1; print(r,k,i+1,m,'|',l.strip()[:int(os.environ.get('C','150'))])
for r in own+J:
    a=r if r in own else None; h=f'{r[:2]}/{r[2:4]}/*_{r}'
    for k,d,g in(('src','src/',f'rebuild/src/compiled/{h}.cpp'),('test','tests/',f'rebuild/tests/{h}_test.cpp')):
        f=N+d+r+'.cpp' if a else I+d+r+'.cpp'
        if not os.path.exists(f):
            g_=glob.glob(L+'tree/'+g); f=g_[0] if g_ else None
        if f: look(r,k,f)
print(len(W),'words, rows',len(own)+len(J),'hits',n)
