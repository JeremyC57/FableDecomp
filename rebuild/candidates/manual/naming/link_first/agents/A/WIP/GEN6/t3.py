from tiers import *
import subprocess,re
OP={}
for l in open(L+'/trk/OPEN.tsv'):
    p=l.rstrip('\n').split('\t'); OP[p[0]]=p
def nm(a): return SELF.get(a) or (('*'+OP[a][7]) if a in OP else '*?')
for x in T:
    if x['tier']!='final': continue
    v='CVtable_'+x['t']
    r=subprocess.run(['grep','-rlE',v,W+'/rebuild/include',W+'/rebuild/src/compiled'],capture_output=True,text=True).stdout.split()
    h=[f.split('/include/')[1] for f in r if '/include/' in f]; c=[re.search(r'([0-9a-f]{8})\.cpp',f).group(1) for f in r if f.endswith('.cpp')]
    m=re.search(r'@@?(\??\$?\w+)@',nm(x['slots'][16])); 
    print(x['t'],'G',x['g'],'D',x['dt'],'| s16',re.sub(r'^\?\w+@','',nm(x['slots'][16]))[:40],'| hdr',h,'| src',' '.join(c),'| callers D:',' '.join(a+k for a,k in callers(x['dt'])),'| st',' '.join(x['st']))
