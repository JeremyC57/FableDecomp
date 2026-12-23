"""kinds.py KDIR : strong / pick-any of every row's own function, HEAD object (KDIR/h) and new object (KDIR/n), from own.tsv; prints the changes"""
import subprocess,sys,re
K=sys.argv[1]
def sel(o,name):
    t=subprocess.run(['llvm-readobj','--symbols',o],capture_output=True,text=True).stdout; secs={}; cur=num=sec=None; NZ=lambda n:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',n)
    for l in t.split('\n'):
        l=l.strip()
        if l.startswith('Name: '): cur=l[6:]
        elif l.startswith('Section: '):
            num=l.split('(')[-1].rstrip(')')
            if NZ(cur)==NZ(name): sec=num
        elif l.startswith('Selection: '): secs[num]=l[11:]
    return None if sec in(None,'0') else ('any' if 'Any' in secs.get(sec,'') else 'strong')
r={}
for l in open(K+'/own.tsv'):
    a,h,n=l.rstrip('\n').split('\t'); r.setdefault((sel(K+'/h/%s.obj'%a,h),sel(K+'/n/%s.obj'%a,n)),[]).append(a)
for k,v in r.items(): print(k[0],'->',k[1],len(v),' '.join(v))
