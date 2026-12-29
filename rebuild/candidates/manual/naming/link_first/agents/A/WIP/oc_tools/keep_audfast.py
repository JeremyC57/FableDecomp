"""audfast.py fast|real ARGS.. : tools/decomp_pipeline/reloc_audit.py itself; `fast` hands it the object of the proven set instead of a compile, both leave reloc_bindings.tsv alone (kits keep it)"""
import sys,os,shutil,subprocess
S=os.environ['S']; ROOT=os.environ['FABLE_ROOT']; sys.path.insert(0,ROOT+'/tools/decomp_pipeline'); mode=sys.argv.pop(1); a_=sys.argv; sys.argv=['x']
import csv; csv.field_size_limit(10**9)
import verify_and_land as V, reloc_identity as RI, reloc_audit as A
sys.argv=a_; RI.record_bindings=lambda *a,**k:([],[],[]); O=S+'/lanes/LK2/lp5/obj/'; real=V.cl; n=[0,0]
RW={q[0]:q for q in (l.rstrip('\n').split('\t') for l in open(S+'/lanes/LK2/lp5/rows.tsv'))}
def obj(a):
    q=RW.get(a); f=q[2:4] if q else None
    while q and q[1]=='thin' and q[4]: q=RW.get(q[4].replace(',',' ').split()[0][-12:].replace('.cpp','')[-8:])
    return q[0] if q and q[2:4]==f and q[1]!='thin' else a
def cl(args,e):
    fo=[x[3:] for x in args if x.startswith('/Fo')][0]; a=obj(os.path.basename(fo)[:-4])
    if os.path.exists(O+a+'.obj'): shutil.copyfile(O+a+'.obj',fo); n[0]+=1; return subprocess.CompletedProcess(args,0,'','')
    n[1]+=1; return real(args,e)
if mode=='fast': V.cl=cl
A.main(); print('objects taken',n[0],'compiled',n[1],file=sys.stderr)
