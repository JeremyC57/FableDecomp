# which units changed between two commits: own text, or a repo header (read through any path) ; thin rows follow their unit
import os,re,sys,subprocess,collections,time
t0=time.time(); W=os.environ['W']+'/'; OLD=sys.argv[1]; g=lambda *x:subprocess.run(['git','-C',W,*x],capture_output=True,text=True).stdout.split('\n')
F=[x for x in g('ls-files','rebuild/src/compiled') if re.search(r'_[0-9a-f]{8}\.cpp$',x)]; P={x[-12:-4]:x for x in F}; ch={x for x in g('diff','--name-only',OLD,'HEAD','--','rebuild/src','rebuild/include') if x}
I=re.compile(rb'^\s*#\s*include\s+["<]([^">]+)[">]',re.M); inc={}; TH={}
def kids(f):
    if f not in inc:
        R=[]; b=open(W+f,'rb').read()
        for x in I.findall(b):
            x=x.decode('latin1')
            for c in (os.path.normpath('rebuild/include/'+x),os.path.normpath(os.path.dirname(f)+'/'+x)):
                if os.path.exists(W+c): R.append(c); break
        inc[f]=R
    return inc[f]
memo={}
def reads(f):
    seen=set(); t=[f]
    while t:
        for k in kids(t.pop()):
            if k not in seen: seen.add(k); t.append(k)
    return seen
for a,p in P.items():
    k=[x for x in kids(p) if x.endswith('.cpp')]
    if k: TH[a]=k[0][-12:-4]
c=collections.Counter(); O=open('w/M/units.tsv','w')
for a,p in sorted(P.items()):
    if a in TH: c['thin']+=1; O.write(a+'\tthin\t'+TH[a]+'\n'); continue
    r=reads(p); k='own text changed' if p in ch else 'header changed' if r&ch else 'unchanged'; c[k]+=1; O.write('%s\t%s\t%s\n'%(a,k,' '.join(sorted(x[16:] for x in r&ch)) if k=='header changed' else ''))
print(len(P),'rows',dict(c),'%.0f s'%(time.time()-t0))
