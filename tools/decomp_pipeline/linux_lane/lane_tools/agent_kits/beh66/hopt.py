# hopt.py <Class> <SUFFIX> <decl> <comment>: overlay engine/<Class>.h gains, right after every `class <Class> : ... {` head, an add-only
# `#ifdef FABLE_RETAIL_<CLASS>_<SUFFIX>   // <comment>` / <decl> / `#endif` (decl ends with the access that resumes, e.g. `... private:`).
# FABLE_STATIC_ASSERTs below the insertion are pinned to their old line (FABLE_STATIC_ASSERT_AT).
import sys,os,re,shutil
A=os.environ['A']; W=os.environ['W']; C,suf,decl,cmt=sys.argv[1:5]
h=f'{A}/HEADERS/engine/{C}.h'; os.makedirs(os.path.dirname(h),exist_ok=True)
if not os.path.exists(h): shutil.copy(f'{W}/rebuild/include/engine/{C}.h',h)
M='FABLE_RETAIL_'+C.upper()+'_'+suf
L=open(h).read().split('\n'); out=[]; n=0; orig=0
for i,l in enumerate(L):
    if not l.startswith('#ifdef '+M) and not (out and out[-1].startswith('#ifdef FABLE_RETAIL_') and 'agent BEH11' in out[-1]): pass
    if n and re.search(r'\bFABLE_STATIC_ASSERT\(',l): l=re.sub(r'\bFABLE_STATIC_ASSERT\(',f'FABLE_STATIC_ASSERT_AT({i+1}, ',l,1)
    out.append(l)
    if re.match(r'\s*(class|struct)\s+'+re.escape(C)+r'\s*:[^;{]*\{\s*$',l):
        out+=[f'#ifdef {M}   // {cmt}',decl,'#endif']; n+=1
open(h,'w').write('\n'.join(out)); print(M,n)
