# allocopt.py <Class> <addr>: overlay engine/<Class>.h gains, right after every `class <Class> : ... {` head, an add-only
# `#ifdef FABLE_RETAIL_<CLASS>_ALLOC_DECLS / public: static CAIStateGroupBase* FABLE_FASTCALL Alloc(); private: / #endif` (the GETNAME_ALLOC shape).
import sys,os,re,shutil
A=os.environ['A']; W=os.environ['W']; C,a=sys.argv[1:3]
h=f'{A}/HEADERS/engine/{C}.h'
if not os.path.exists(h): shutil.copy(f'{W}/rebuild/include/engine/{C}.h',h)
M='FABLE_RETAIL_'+C.upper()+'_ALLOC_DECLS'
L=open(h).read().split('\n'); out=[]; n=0
for i,l in enumerate(L):
    if n and 'FABLE_STATIC_ASSERT(' in l: l=l.replace('FABLE_STATIC_ASSERT(',f'FABLE_STATIC_ASSERT_AT({i+1}, ',1)
    out.append(l)
    if re.match(r'\s*class\s+'+re.escape(C)+r'\s*:[^;{]*\{\s*$',l):
        out+=[f'#ifdef {M}   // agent BEH11 (row 0x{a.upper()}): Ego_r.pdb + FableWin.pdb ?Alloc@{C}@@SIPAVCAIStateGroupBase@@XZ, public static; declaration only',
              'public: static CAIStateGroupBase* FABLE_FASTCALL Alloc(); private:','#endif']; n+=1
open(h,'w').write('\n'.join(out)); print(M,n)
