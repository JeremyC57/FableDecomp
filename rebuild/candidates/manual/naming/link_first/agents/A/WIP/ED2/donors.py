"""donors.py : which opt-ins stand in the rows whose copy of a home is right, and not in the rows whose copy is wrong. Input: RS4's compared copies (research/RS4/work/copy.pkl, state 83b8c40e2a; read only) and the rows' own '#define FABLE_RETAIL_*' lines at HEAD.
Writes $L/cure/OPT2.tsv: home, opt-in, equal rows with it, equal rows, differing rows with it, differing rows, score. A suggestion only: curetable2.py compiles and measures each."""
import os,re,pickle,collections,glob
S=os.environ['S']; L=os.environ['L']; os.chdir(os.environ['W'])
C=pickle.load(open(S+'/research/RS4/work/copy.pkl','rb'))[0]; need={l.split('\t')[0] for l in open(L+'/used_copies.tsv')}
E=collections.defaultdict(set); D=collections.defaultdict(set)
for q in C:
    if q[1] in need: (E if q[3]=='equal' else D)[q[1]].add(q[2])
src={f[-12:-4]:f for f in glob.glob('rebuild/src/compiled/*/*/*.cpp')}; M={}
def mac(a):
    if a not in M:
        s=open(src[a],errors='replace').read() if a in src else ''; M[a]=set(re.findall(r'^[ \t]*#[ \t]*define FABLE_RETAIL_(\w+)[ \t]*(?://.*)?$',s,re.M))
    return M[a]
n=0; out=open(L+'/cure/OPT2.tsv','w'); st=collections.Counter()
for h in sorted(need):
    e,d=E[h],D[h]
    if not e or not d: st['no equal copy' if not e else 'no differing']+=1; continue
    ce=collections.Counter(m for a in e for m in mac(a)); cd=collections.Counter(m for a in d for m in mac(a)); r=[]
    for m,c in ce.items():
        pe,pd=c/len(e),cd[m]/len(d); pr=(c/len(e))/((c/len(e))+pd) if c else 0
        if pd<=0.15 and pr>=0.8 and (c>=2 or len(e)<=3): r.append((pe*(1-4*pd),m,c,cd[m]))
    r.sort(reverse=True); st['homes with a suggestion']+=bool(r)
    for s,m,c,x in r[:8]: out.write('%s\tFABLE_RETAIL_%s\t%d\t%d\t%d\t%d\t%.2f\n'%(h,m,c,len(e),x,len(d),s)); n+=1
print(n,dict(st))
