# hedit.py <header relpath e.g. engine/CShopItemDef.h> <class> <block file> [classline-regex]
# Copies the header into the overlay (if absent) and inserts the block before the first `};` that closes the polymorphic class.
import sys,os,re,shutil
S=os.environ["S"]; W=S+"/w23/wt_DEF32"; A=S+"/w23/agentDEF32"
rel,cls,blk=sys.argv[1:4]; rx=sys.argv[4] if len(sys.argv)>4 else r"^class\s+"+cls+r"\s*:\s*public"
dst=f"{A}/HEADERS/{rel}"
if not os.path.exists(dst):
    os.makedirs(os.path.dirname(dst),exist_ok=True); shutil.copy(f"{W}/rebuild/include/{rel}",dst)
L=open(dst,newline='').read().split('\n')
block=open(blk).read().rstrip('\n').split('\n')
macro=re.search(r"#ifdef (\w+)",block[0]).group(1)
if any(macro in l for l in L): sys.exit(f"{macro} already in {rel}")
start=next(i for i,l in enumerate(L) if re.search(rx,l))
end=next(i for i in range(start,len(L)) if L[i].startswith('};'))
L[end:end]=block
open(dst,'w',newline='').write('\n'.join(L)); print("inserted",macro,"into",rel,"before line",end+1)
