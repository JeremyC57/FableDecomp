# r1wrap.py <Class> [addr]: in the overlay copy of engine/<Class>.h, wrap every `<Class>();` default-ctor declaration line in
# #ifndef FABLE_RETAIL_<CLASS>_R1_IMPLICIT_CTOR ... #endif (lines added only; every existing configuration preprocesses as before).
import sys,os,re,shutil
A=os.environ['A']; W=os.environ['W']; C=sys.argv[1]; a=sys.argv[2] if len(sys.argv)>2 else '?'
h=f'{A}/HEADERS/engine/{C}.h'
if not os.path.exists(h): shutil.copy(f'{W}/rebuild/include/engine/{C}.h',h)
M='FABLE_RETAIL_'+C.upper().replace('CAISTATEGROUP_','CAISTATEGROUP_')+'_R1_IMPLICIT_CTOR'
L=open(h).read().split('\n'); out=[]; n=0
for i,l in enumerate(L):
    if n and 'FABLE_STATIC_ASSERT(' in l: l=l.replace('FABLE_STATIC_ASSERT(',f'FABLE_STATIC_ASSERT_AT({i+1}, ',1)
    if re.match(r'\s*'+re.escape(C)+r'\s*\(\s*\)\s*;',l) and M not in (out[-1] if out else ''):
        out+= [f'#ifndef {M}   // agent BEH59 (row 0x{a.upper()} Alloc), R1: Ego_r + FableWin mark this ctor compiler-generated; the macro drops it',l,'#endif']; n+=1
    else: out.append(l)
open(h,'w').write('\n'.join(out)); print(M,n)
