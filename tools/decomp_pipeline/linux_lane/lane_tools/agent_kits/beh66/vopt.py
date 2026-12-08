# vopt.py <addr> <Class> <vftable hex> <macros,comma> <header> [alloc]: add-only opt-in FABLE_RETAIL_<CLASS>_R1_DECLS in overlay engine/<Class>.h,
# inserted after the class head of the branch active under <macros> (clang -E line markers), declaring every retail vftable slot bound
# to a <Class> spelling that the active branch's class body does not declare (demangled from the bound spelling; access from it), in
# slot order, plus `static CAIStateGroupBase* FABLE_FASTCALL Alloc();` with 'alloc'. Prints the macro and the declarations.
import sys,os,re,subprocess,shutil
A=os.environ['A']; W=os.environ['W']; S=os.environ['S']
a,C,vt_,macros,h=sys.argv[1:6]; want_alloc=len(sys.argv)>6
exec(open(A+'/tools/vtdiff.py').read().split('sv={')[0])
CL=['clang++','-m32','-target','i686-pc-windows-msvc','-fms-extensions','-fms-compatibility','-fms-compatibility-version=13.10','-w','-isystem',S+'/wine/vc71rtm/include','-I',A+'/HEADERS','-I',W+'/rebuild/include']
pre='\n'.join('#define '+m for m in macros.split(',') if m)+f'\n#include "{h}"\n'
hp=f'{A}/HEADERS/engine/{C}.h'
o=subprocess.run(CL+['-E','-x','c++','-'],input=pre,capture_output=True,text=True).stdout
cur=None; ln=0; head=None; body=''
lines=o.split('\n'); i=0
for i,l in enumerate(lines):
    m=re.match(r'# (\d+) "([^"]+)"',l)
    if m: cur=m.group(2); ln=int(m.group(1)); continue
    if re.match(r'\s*(class|struct)\s+'+re.escape(C)+r'\s*:[^;{]*\{\s*$',l) and cur and cur.endswith(f'engine/{C}.h'):
        head=ln; rest='\n'.join(x for x in lines[i+1:] if not x.startswith('# ')); dep=1; j=0
        while dep and j<len(rest):
            dep+={'{':1,'}':-1}.get(rest[j],0); j+=1
        body=rest[:j]; break
    ln+=1
assert head,'no class head'
s=vt(int(vt_,16)); dec=[]
for k in range(1,len(s)):
    sp=nm('%08x'%s[k])
    mm=re.match(r'\?(\w+)@'+re.escape(C)+r'@@([UME])',sp)
    if not mm: continue
    meth=mm.group(1)
    if re.search(r'\b'+meth+r'\s*\(',body): continue
    d=subprocess.run(['llvm-undname',sp],capture_output=True,text=True).stdout.strip().split('\n')[-1]
    acc,rest=d.split(': ',1)
    rest=rest.replace(f'__thiscall {C}::','').replace('(void)','()')
    dec.append((acc,f'    {rest};'.ljust(72)+f'// slot {k} 0x{s[k]:08X} {sp}'))
if want_alloc and not re.search(r'\bAlloc\s*\(',body): dec.insert(0,('public','    static CAIStateGroupBase* FABLE_FASTCALL Alloc();'.ljust(72)+f'// row 0x{a.upper()}'))
if not dec: print('NOTHING'); sys.exit()
M=f'FABLE_RETAIL_{C.upper()}_R1_DECLS'
# the access that resumes after the block: the first access label in the body, else class default
first=re.search(r'\b(public|protected|private)\s*:',body.split(';')[0]+';' if False else body)
resume=None
mh=re.match(r'\s*(public|protected|private)\s*:',body)
resume=mh.group(1) if mh else 'private'
blk=[f'#ifdef {M}   // agent BEH11 (row 0x{a.upper()} Alloc, R1 vftable gate): the retail vftable 0x{int(vt_,16):08X} slots bound to {C} spellings the branch lacks; declarations only']
curacc=None
for acc,t in dec:
    if acc!=curacc: blk.append(f'{acc}:'); curacc=acc
    blk.append(t)
blk+=[f'{resume}:','#endif']
if not os.path.exists(hp): shutil.copy(f'{W}/rebuild/include/engine/{C}.h',hp)
L=open(hp).read().split('\n'); out=[]
for i,l in enumerate(L):
    if i+1>head and re.search(r'\bFABLE_STATIC_ASSERT\(',l): l=re.sub(r'\bFABLE_STATIC_ASSERT\(',f'FABLE_STATIC_ASSERT_AT({i+1}, ',l,count=1)
    out.append(l)
    if i+1==head: out+=blk
open(hp,'w').write('\n'.join(out)); print(M,'at line',head); print('\n'.join(blk))
