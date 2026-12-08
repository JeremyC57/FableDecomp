# realmem.py <Class> <branch-macro> <member> <real decl> <comment>: in the overlay engine/<Class>.h, inside the #ifdef <branch-macro> block,
# wrap the opaque `unsigned char <member>[N];` line in #ifdef FABLE_RETAIL_<CLASS>_REAL_<MEMBER> / <real decl> / #else / line / #endif
# (lines added only); FABLE_STATIC_ASSERTs below are pinned to their old line.
import sys,os,re,shutil
A=os.environ['A']; W=os.environ['W']; C,br,mem,real,cmt=sys.argv[1:6]
h=f'{A}/HEADERS/engine/{C}.h'
if not os.path.exists(h): shutil.copy(f'{W}/rebuild/include/engine/{C}.h',h)
M=f'FABLE_RETAIL_{C.upper()}_REAL_{mem.upper()}'
L=open(h).read().split('\n'); out=[]; inb=0; n=0
for i,l in enumerate(L):
    if l.startswith('#ifdef '+br): inb=1
    if n and re.search(r'\bFABLE_STATIC_ASSERT\(',l): l=re.sub(r'\bFABLE_STATIC_ASSERT\(',f'FABLE_STATIC_ASSERT_AT({i+1}, ',l,count=1)
    if inb and not n and re.match(r'\s*unsigned char\s+'+mem+r'\[',l):
        out+=[f'#ifdef {M}   // {cmt}',real,'#else',l,'#endif']; n=1; continue
    out.append(l)
open(h,'w').write('\n'.join(out)); print(M,n)
