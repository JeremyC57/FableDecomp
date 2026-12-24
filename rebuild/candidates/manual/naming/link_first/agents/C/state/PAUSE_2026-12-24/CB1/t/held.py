# held.py KIT|PATCH...: staged files of the held kits against the files of my patches; also what my files include (closure) and which held files include mine
import os,re,sys,subprocess,glob
S=os.environ['S'];L=os.environ['L'];KK=os.environ['KITS'];R=L+'/headtree'
H={}
def add(k,p): H.setdefault(p,set()).add(k)
names=['C_RES_1','C_MOVIEDTOR_1','C_LHNET_2','C_CHUNKEDFILE_2','C_GUILDWILL_1','C_SPAWNEDHDR_1']
for k in names:
    if not os.path.exists(KK+'/%s/FILES.tsv'%k): print('no FILES',k); continue
    for l in open(KK+'/%s/FILES.tsv'%k).read().split('\n')[1:]:
        if l: add(k,l.split('\t')[0])
ls=subprocess.run(['git','-C',R,'ls-tree','-r','--name-only','origin/FullDecomp','rebuild/candidates/manual'],capture_output=True,text=True).stdout.split('\n')
for p in ls:
    m=re.search(r'/(E1_CALLS_2|E1_CALLS_3|E2_GETSUBDEF_2|E2_STHINGBODY_1)/stage/(rebuild/.*)$',p)
    if m: add(m[1],m[2])
from collections import Counter
print(Counter(k for v in H.values() for k in v))
inc=re.compile(rb'^\s*#\s*include\s*"([^"]+)"',re.M); C={}
def incs(p):
    if p in C: return C[p]
    try: b=open(R+'/'+p,'rb').read()
    except OSError: C[p]=[]; return []
    o=[]
    for q in inc.findall(b):
        q=q.decode(); c=q[3:] if q.startswith('../') else q
        for r in ('rebuild/include/'+q,'rebuild/'+c,os.path.normpath(os.path.dirname(p)+'/'+q)):
            if os.path.exists(R+'/'+r): o.append(r); break
    C[p]=o; return o
def clo(p):
    s=set();w=[p]
    while w:
        for y in incs(w.pop()):
            if y not in s: s.add(y); w.append(y)
    return s
for k in sys.argv[1:]:
    f=k if os.path.exists(k) else L+'/k/%s.patch'%k; mine={l[6:].strip() for l in open(f,encoding='latin1') if l.startswith('+++ b/')}
    both=[(p,sorted(H[p])) for p in sorted(mine) if p in H]; print('==',k,len(mine),'files; staged in both:',both)
    a={}
    for p in mine:
        if '/src/' in p:
            for y in clo(p):
                if y in H and y not in mine: a.setdefault(y,[]).append(p[-12:-4])
    for y,v in sorted(a.items()): print('   includes held',y[16:],sorted(H[y]),len(v),' '.join(sorted(v)[:8]))
    b={}
    for p in H:
        if '/src/' in p:
            for y in clo(p):
                if y in mine: b.setdefault(y,[]).append((p[-12:-4],sorted(H[p])[0]))
    for y,v in sorted(b.items()): print('   held row includes mine',y[8:],len(v),v[:4])
