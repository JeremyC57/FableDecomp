"""homes.py KIT : after ship dry (objects in $L/work_KIT/obj): (1) undefined names of the new objects nobody defines, with 'also at HEAD'; (2) measure.tsv + home_change.py --report"""
import os,sys,re,subprocess
k=sys.argv[1]; K=os.environ['KITS']+'/'+k; O=os.environ['L']+'/work_%s/obj/'%k; kn=set()
if not os.path.isdir(O): O=K+'/_work/obj/'
for p in ('rebuild/oracles/self_symbols.tsv',K+'/SELF_SYMBOLS.tsv'):
    for l in open(p,encoding='utf-8',errors='replace'): q=l.rstrip('\n').split('\t'); kn|=set(q[1:2]+q[3:4])
for l in open('rebuild/oracles/reloc_bindings.tsv',errors='replace'): kn.add(l.split('\t')[0])
for l in open(K+'/TABLE_CHANGES.tsv'):
    q=l.split('\t'); kn|=set(q[1].split(' -> ')) if len(q)>1 else set()
A=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x0',s); kn={A(x) for x in kn}
U=lambda f:{l.split()[-1] for l in subprocess.run(['llvm-nm','-u',f],capture_output=True,text=True).stdout.splitlines() if l.strip()}
rows=open(K+'/rows.txt').read().split()
for a in rows:
    h=U(O+a+'.head.obj')
    for x in U(O+a+'.new.obj'):
        if A(x) not in kn and x!='__fltused': print('UNDEFINED',a,'also at HEAD' if x in h else 'NEW',x[:200])
SS={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv',errors='replace') if '\t' in l}
N={l.split('\t')[0]:l.split('\t')[1] for l in open(K+'/SELF_SYMBOLS.tsv') if '\t' in l}
O2={}
for l in open(K+'/RENAMED.tsv'):
    q=l.rstrip('\n').split('\t'); O2[q[0]]=q
m=os.environ['L']+'/measure_%s.tsv'%k; w=open(m,'w')
S1=lambda f:[l.split()[-1] for l in subprocess.run(['llvm-nm','--defined-only',f],capture_output=True,text=True).stdout.splitlines()]
import glob
for a in rows:
    f=glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0]; t=open(f,errors='replace').read(); lf=re.search(r'// Leaf: (\S+)',t); h=SS.get(a) or (lf[1] if lf else ''); D=S1(O+a+'.head.obj')
    if h not in D: c=[x for x in D if x.startswith(h)] ; h=c[0] if len(c)==1 else h
    n=N.get(a,h); w.write('\t'.join((a,O+a+'.head.obj',O+a+'.new.obj',h,n))+'\n')
w.close(); print(subprocess.run([sys.executable,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py','--report',K,m],capture_output=True,text=True).stdout)
