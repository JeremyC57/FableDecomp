"""steer.py OUT.tsv : for every (row, switch) of the draft's table "Switches that steer": the row compiled with the kit's headers ($N/view) with and without that #define line; own function and every copy with a home, by pk_all.
Columns: switch, row, own function with, own function without, copies equal with the switch and different (or gone / new) without it."""
import os,re,sys,subprocess,concurrent.futures as F
S=os.environ['S']; N=S+'/lanes/ED7/nc'; V=N+'/view'; W=S+'/wt_gen'; D=W+'/rebuild/candidates/manual/naming/link_first/agents/C/state/WINDDOWN_2026-12-31/C_NCURE_14'
t=open(D+'/README.draft.md').read(); t=t[t.index('## Switches that steer'):]; R=set(open(D+'/in.txt').read().split()); P=[]
for l in t.split('\n'):
    q=l.split(' | ')
    if l.startswith('| FABLE'):
        for a in set(re.findall(r'0x([0-9A-F]{8})(?=[ :]|$)',' '.join(x.split(':')[0]+':' for x in q[2].split('<br>')))):
            if a.lower() in R: P.append((q[0][2:],a.lower()))
P=sorted(set(P)); FL=dict(l.split()[0::1][0:1]+[l.split()[2:]] for l in open(N+'/jobs.txt'))
os.makedirs(N+'/steer',exist_ok=True)
def src(a):
    p=N+'/ov/e/%s.cpp'%a; return p if os.path.exists(p) else D+'/e/%s.cpp'%a
def run(a,tag,text):
    d=N+'/steer/'+tag; os.makedirs(d,exist_ok=True); f=d+'/%s.cpp'%a; open(f,'w').write(text)
    o=subprocess.run(['nice','-n','10','python3','-I','-B',V+'/tools/decomp_pipeline/linux_lane/lane_tools/pk_all/one.py',f,a,d]+FL[a],capture_output=True,text=True,cwd=V,env=dict(os.environ,FABLE_ROOT=V)); x=o.stdout
    g=re.search(r'^grade (\S+)',x,re.M); C={}
    for l in x.split('# old checker')[0].split('\n'):
        q=l.split()
        if len(q)>8 and q[0] in('EQ','NEQ','NEQ_AMBIG') : C[q[-1]]=(q[0],q[2],q[5])
    subprocess.run(['rm','-rf',d]); return (g[1] if g else 'does not compile',C)
base={}
def b(a): return a,run(a,'base_'+a,open(src(a)).read().replace('\r\n','\n'))
def v(p):
    s,a=p; x=open(src(a)).read().replace('\r\n','\n'); y=re.sub(r'(?m)^[ \t]*#[ \t]*define[ \t]+%s\b.*\n'%re.escape(s),'',x)
    if x==y: return p,None
    return p,run(a,'v_%s_%s'%(a,s),y)
with F.ThreadPoolExecutor(2) as E:
    base=dict(E.map(b,sorted({a for _,a in P}))); res=list(E.map(v,P))
o=open(sys.argv[1],'w'); o.write('switch\trow\twith\twithout\tcopies that change\n')
for (s,a),r in res:
    if r is None: o.write('%s\t%s\t\tNOT SET IN THE ROW\t\n'%(s,a)); continue
    B,C=base[a][1],r[1]; ch=['0x%s %s bytes'%(C[k][1].upper(),C[k][2]) for k in sorted(C) if C[k][0]!='EQ' and B.get(k,('EQ',))[0]=='EQ']
    gone=['0x%s gone'%B[k][1].upper() for k in sorted(B) if k not in C]; new=['0x%s written'%C[k][1].upper() for k in sorted(C) if k not in B and C[k][0]=='EQ']
    o.write('%s\t%s\t%s\t%s\t%s\n'%(s,a,base[a][0],r[0],'; '.join(ch+gone+new)))
print(len(P),'pairs'); print('STEEREND')
