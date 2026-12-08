# wrapblock.py <header rel> <first line (1-based)> <count> <macro> <block file> : add-only: #ifdef MACRO / <block> / #else / <the count lines> / #endif
import sys,os,shutil
S=os.environ["S"]; W=S+"/w23/wt_DEF32"; A=S+"/w23/agentDEF32"
rel,first,cnt,mac,blk=sys.argv[1],int(sys.argv[2]),int(sys.argv[3]),sys.argv[4],sys.argv[5]
dst=f"{A}/HEADERS/{rel}"
if not os.path.exists(dst):
    os.makedirs(os.path.dirname(dst),exist_ok=True); shutil.copy(f"{W}/rebuild/include/{rel}",dst)
L=open(dst,newline='').read().split('\n')
if any(mac in l for l in L): sys.exit("macro already present")
i=first-1; orig=L[i:i+cnt]; B=open(blk).read().rstrip('\n').split('\n')
L[i:i+cnt]=[f"#ifdef {mac}"]+B+["#else"]+orig+["#endif"]
open(dst,'w',newline='').write('\n'.join(L)); print("wrapped",cnt,"lines at",first,"of",rel,"in",mac)
