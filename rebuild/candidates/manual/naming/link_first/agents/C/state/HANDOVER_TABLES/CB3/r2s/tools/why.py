import sys,pickle,glob,os,ct,re,difflib
import rowfix as F
pat=sys.argv[1]; n=int(sys.argv[2]); full=len(sys.argv)>3
k=0
for p in sorted(glob.glob(F.R+'fix/*.pkl')):
    z=pickle.load(open(p,'rb'))
    if z['ok'] or not re.search(pat,z['why']): continue
    o=os.path.basename(p)[:8]; k+=1
    if k>n: break
    print('=====',o,z['why'],z['notes'][:4],F.Row(o).leaf)
    src=open(ct.path(o),errors='replace').read()
    if z['text']: print('\n'.join(l[:190] for l in difflib.unified_diff(src.splitlines(),z['text'].splitlines(),lineterm='',n=2) if not l.startswith((' //',)))[:3500 if full else 1600])
    if 'own code' in z['why']:
        _,a=ct.asm(o); _,b=ct.asm(o,inc=F.OV,src=z['text']); L=F.Row(o).leaf
        d=[l for l in difflib.unified_diff([x[0] for x in a[L]],[x[0] for x in b.get(L,[])],lineterm='',n=0)][:14]; print('ASM',*d,sep='\n  ')
