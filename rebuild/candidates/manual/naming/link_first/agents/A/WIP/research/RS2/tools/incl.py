"""incl.py: which rows see which shared header (static include graph, conditions ignored). work/incl.pkl: {header relative path: set of rows}"""
import os,re,pickle,collections
S=os.environ['S']; W=S+'/wt_gen/rebuild/'; R=S+'/research/RS2/work/'
I=re.compile(r'^[ \t]*#[ \t]*include[ \t]*"([^"]+)"',re.M)
hd={}
for r,_,fs in os.walk(W+'include'):
    for f in fs:
        p=os.path.join(r,f); hd[os.path.relpath(p,W+'include')]=I.findall(open(p,errors='replace').read())
def res(n,frm=''):
    for c in (os.path.normpath(os.path.join(os.path.dirname(frm),n)),n):
        if c in hd: return c
def clo(h,seen):
    for n in hd[h]:
        c=res(n,h)
        if c and c not in seen: seen.add(c); clo(c,seen)
    return seen
cl={h:clo(h,{h}) for h in hd}
out=collections.defaultdict(set); src={}
for r,_,fs in os.walk(W+'src/compiled'):
    for f in fs:
        m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
        if m:
            s=open(os.path.join(r,f),errors='replace').read(); L=I.findall(s); src[m.group(1)]=L; al=set()
            for n in L:
                c=res(n)
                if c: al|=cl[c]
                elif n.endswith('.cpp'): out['cpp:'+os.path.basename(n)].add(m.group(1))
            for h in al: out[h].add(m.group(1))
pickle.dump(dict(out),open(R+'incl.pkl','wb')); print(len(src),'rows',len(out),'files')
