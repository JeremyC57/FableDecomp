"""ctx.py: for every error in k1.log / kk that no test catches: the instructions around the place with the names of the calls"""
import sys,re,glob,os; L='SCRATCH/lanes/CD2/'; sys.path.insert(0,L+'x5'); import fn,capstone
NM=dict(l.rstrip('\n').split('\t') for l in open(L+'n3/names.tsv')); c=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); have={tuple(l.split('\t')[:2]) for l in open(L+'n3/reasons.tsv')} if os.path.exists(L+'n3/reasons.tsv') else set()
B=int(os.environ.get('B','4')); F=int(os.environ.get('F','9'))
for r in sys.argv[1:] or sorted(f[-12:-4] for f in glob.glob(L+'n3/kk/*.log')):
    m=re.findall(r'NOT CAUGHT at \+(\w+) ([^:]*): (.*)',open(L+f'n3/kk/{r}.log').read())
    if not m: continue
    b,R=fn.fn(L+f'n3/obj/n/{r}.obj',NM[r]); R={o:n for o,n,_ in R}; D=[]
    for z in c.disasm(bytes(b),0):
        n=[R[o] for o in range(z.address,z.address+z.size) if o in R]; D.append((z.address,f'{z.mnemonic} {z.op_str}'+(' {'+n[0][:60]+'}' if n else '')))
    for o,k,t in m:
        if (r,o) in have: continue
        i=[j for j,x in enumerate(D) if x[0]==int(o,16)][0]; print('==',r,'+'+o,k); print('\n'.join(('  >> ' if j==i else '     ')+'%x %s'%D[j] for j in range(max(0,i-B),min(len(D),i+F))))
