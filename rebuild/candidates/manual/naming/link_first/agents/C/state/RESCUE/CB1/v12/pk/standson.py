"""standson.py KITROWS KITHEADERS: which hunks of R1's patches for these files fail on the plain head, and which earlier kit touches the same file"""
import os,re,sys,subprocess,glob
L=os.environ['L'];S=os.environ['S'];H=glob.glob(L+'/v12/kt/head_*')[0];O=L+'/claims_libpk/'
def parts(p):
    t=open(p,encoding='latin-1',newline='').read(); return {re.search(r' b/(\S+)',x.split('\n')[0])[1]:x for x in re.split(r'(?m)^(?=diff --git )',t) if x.startswith('diff')}
P={}
for p in sorted(glob.glob(S+'/r2/R1/patches/R1_*.patch')): 
    for f,x in parts(p).items(): P.setdefault(f,[]).append((os.path.basename(p)[:-6],x))
E={k:set(parts(L+'/k/%s.patch'%k)) for k in('C_ATMOS_1','C_EVENT_LISTS_1','C_BANK_CLASS_1')}
for k in sys.argv[1:]:
    rows=set(open(O+k+'.rows').read().split()); hd=[]
    for j in ('R1_HEADERS_1','C_PKTABLES_1','C_PKTABLES_2','C_PKTABLES_3'):
        hd+=open(O+j+'.headers').read().split()
        if j==k: break
    fs=[f for f in P if (re.search(r'src/compiled/.*_([0-9a-f]{8})\.cpp$',f) or [0,''])[1] in rows or f.replace('rebuild/include/','') in hd]
    bad=[]
    for f in fs:
        for kn,x in P[f]:
            r=subprocess.run(['patch','-p1','--dry-run','-s','-f','-d',H],input=x.encode('latin-1'),capture_output=True)
            if r.returncode: bad.append((f,kn,[q for q in E if f in E[q]]))
    print(k,'files with an R1 text',len(fs),'do not apply on the head',len(bad))
    for b in bad: print('  ',b[0].split('/')[-1],b[1],b[2])
