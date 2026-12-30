"""hdrtry.py [ROW..]: one try for each local class that has an engine header: the row with the header in the class's place, first plain, then with all switches of the header; the row's own function against the lane's object"""
import re,glob,os,sys,subprocess
B='SCRATCH/lanes/CD2/';E=B+'nt2/t/rebuild/include/engine/';H={f[:-2] for f in os.listdir(E)}
os.environ['FABLE_HDR_OVERLAY']=B+'nt2/t/rebuild/include';sys.path[:0]=[B+'tree/tools/decomp_pipeline',B+'tree/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch',B+'x5']
import verify_and_land as V, decl_check as DC
env=V.env()
import threading,signal
def slay():
    for l in subprocess.run(['ps','-eo','pid,args'],capture_output=True,text=True).stdout.split('\n'):
        if 'cl.exe' in l and 'CD2\\nt2\\ht\\' in l and 'grep' not in l: os.kill(int(l.split()[0]),signal.SIGTERM)
def cl(a):
    w=threading.Timer(45,slay); w.start()
    try: return V.cl(a,env)
    finally: w.cancel()
F=dict(l.rstrip('\n').split('\t') for l in open(B+'nt2/flags.tsv'));NM=dict(l.rstrip('\n').split('\t') for l in open(B+'nt2/names.tsv'));W=B+'nt2/ht';os.makedirs(W,exist_ok=True)
def own(o,n):
    s,y=DC.read(o)
    for i,k in ((i,k) for k,i in DC._key(s).items()):
        if str(k[2])==n: return bytes(s[i]['raw']),tuple((a,y[j]['name'] if not re.match(r'\$|\.',y[j]['name']) else '',t) for a,j,t in s[i]['rel'])
def end(t,i):
    k=0
    while True:
        k+=(t[i]=='{')-(t[i]=='}');i+=1
        if not k:return i
R=sys.argv[1:] or [p[-12:-4] for p in sorted(glob.glob(B+'nt2/src/*.cpp'))]
for r in R:
    t=open(B+f'nt2/src/{r}.cpp',encoding='latin-1').read()
    if '#include "../src' in t: continue
    c=re.sub(r'//[^\n]*',lambda m:' '*len(m[0]),t)
    for m in re.finditer(r'(?:^|\n)[^\n]*?\b(class|struct)\s+(?:FABLE_\w+\s+)?(\w+)\s*(:[^;{(]*)?\{',c):
        n=m[2];pre=c[:m.start()+1];d=pre.count('{')-pre.count('}');ns=re.findall(r'namespace\s+(\w+)\s*\{',pre)
        if d and ns and ns[-1]=='std' or 'template' in m[0].split('\n')[-1] and n not in('CIntelligentPointer','CDefPointer','CCountedPointer'): 
            if d and ns and ns[-1]=='std': continue
        q=[x for x in(((ns[-1]+'_'+n) if d and ns else n),n) if x in H]
        if not q: continue
        h=q[0]; a=m.start()+(1 if c[m.start()]=='\n' else 0); e=end(c,m.end()-1)
        while c[e]!=';': e+=1
        ht=open(E+h+'.h',encoding='latin-1').read(); body0=t[a:e]; own_=NM[r].lstrip('?').split('@')[0]
        want=set(re.findall(r'\b(\w+)\s*\(',re.sub(r'//[^\n]*','',body0)))-{n,'defined'}; sw=[]
        for x in re.finditer(r'^#\s*ifdef\s+(FABLE_RETAIL_\w+)([^#]*)',ht,re.M):
            if any(re.search(r'\b'+w+r'\s*\(',x[2]) for w in want): sw.append(x[1])
        sw=sorted(set(sw))[:6]
        res=[]
        for mode in('plain','switches'):
            inc=''.join(f'#ifndef {x}\n#define {x}\n#endif\n' for x in sw) if mode!='plain' else ''
            if mode!='plain' and not sw: continue
            body=t[:a]+t[e+1:]; head=[x.end() for x in re.finditer(r'^#\s*include[^\n]*\n',body[:a],re.M)]; at=head[-1] if head else 0
            if body[:at].count('{')!=body[:at].count('}'): at=0
            u=body[:at]+inc+f'#include "engine/{h}.h"\n'+body[at:]; f=f'{W}/{r}.cpp'; o=f'{W}/{r}.obj'; open(f,'w',encoding='latin-1').write(u)
            if os.path.exists(o): os.unlink(o)
            try: x=cl(['/nologo','/c',*F[r].split(),'/Fo'+o,f]); s=x.stdout+x.stderr
            except Exception as ex: s='error '+type(ex).__name__
            if not os.path.exists(o): k=re.search(r'error (C\d+: [^\n]*)',s); res.append(mode+': '+(k[1][:110] if k else s[-80:]))
            else:
                p=own(o,NM[r]);z=own(B+f'nt2/obj/n/{r}.obj',NM[r]); res.append(mode+': '+('EQUAL' if p==z else 'own name gone' if not p else f'{len(p[0])} bytes, not {len(z[0])}' if len(p[0])!=len(z[0]) else 'same length, other bytes or names'))
        print(r,n,h,' | '.join(res),sep='\t',flush=True)
