"""thineq.py KIT : every thin row (#include of another row's source) of a kit: its function in its own built object and in the parent's built object against Fable.exe"""
import sys,os,re,subprocess,glob
L=os.environ['L']+'/'; K=sys.argv[1]; R=L+'r/%s/'%K; O=L+'w_%s/%s/_work/obj/'%(K,K); W=os.environ['S']+'/wt_cb2_g/'; nm={}
sys.path.insert(0,L+'tools')
for l in open(R+'new_names.tsv'):
    q=l.rstrip('\n').split('\t'); nm[q[0]]=q[1]
bad=n=0
for a in open(R+'in.txt').read().split():
    p=R+'e/%s.cpp'%a; p=p if os.path.exists(p) else (glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a) or [''])[0]; t=open(p).read(); m=re.search(r'(?m)^#include "\.\./src/compiled/.*_([0-9a-f]{8})\.cpp"',t)
    if not m: continue
    name=nm.get(a) or (re.search(r'(?m)^// Leaf: (\S+)',t) or [0,''])[1]; r=[]
    for o in (a,m[1]):
        f=O+o+'.new.obj'
        if not os.path.exists(f): r.append('no object'); continue
        x=subprocess.run(['python3',L+'tools/eqretail.py',f,a,'^'+re.escape(name)+'$'],capture_output=True,text=True).stdout.split('\n')[0]; q=re.search(r' (\d+) (EQ|\S+)',x); r.append(q[0].strip() if q else 'none: '+x[:60])
    n+=1; ok=all(z.endswith('EQ') for z in r); bad+=not ok; print(a,'parent',m[1],r,name[:80],'' if ok else '<<<')
print('THINEQ',K,'thin',n,'not equal',bad)
