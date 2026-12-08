# wrapline.py <header rel> <exact existing line (unique)> <macro> <block file: comment lines + replacement line(s)>
# Add-only: wraps one existing line as  #ifdef MACRO / <block> / #else / <existing line> / #endif
import sys,os,shutil
S=os.environ["S"]; W=S+"/w23/wt_DEF32"; A=S+"/w23/agentDEF32"
rel,line,mac,blk=sys.argv[1:5]
dst=f"{A}/HEADERS/{rel}"
if not os.path.exists(dst):
    os.makedirs(os.path.dirname(dst),exist_ok=True); shutil.copy(f"{W}/rebuild/include/{rel}",dst)
L=open(dst,newline='').read().split('\n')
idx=[i for i,l in enumerate(L) if l==line]
if len(idx)!=1: sys.exit(f"line found {len(idx)} times")
if any(mac in l for l in L): sys.exit("macro already present")
i=idx[0]; B=open(blk).read().rstrip('\n').split('\n')
L[i:i+1]=[f"#ifdef {mac}"]+B+["#else",line,"#endif"]
open(dst,'w',newline='').write('\n'.join(L)); print("wrapped line",i+1,"of",rel,"in",mac)
