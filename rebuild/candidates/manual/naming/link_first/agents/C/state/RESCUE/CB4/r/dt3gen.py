"""dt3gen.py: rows of C_DEFTAB_2 whose Alloc unit does not write the constructor (declared there): the constructor on Alloc's own switches and headers -> in/C_DEFTAB_3/src"""
import re,os,subprocess
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; I=L+'in/C_DEFTAB_2/src/'; O=L+'in/C_DEFTAB_3/src/'
ok=set(); bad=set()
for l in open(L+'r/deftab2.q.out'):
    m=re.match(r'([0-9a-f]{8}) (SAME|FAIL)',l)
    if m: (ok if m.group(2)=='SAME' else bad).add(m.group(1))
fs=[p for p in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split()]
F={os.path.basename(p)[-12:-4]:p for p in fs}; n=0
for r in sorted(bad-ok):
    t=open(I+r+'.cpp').read(); c=re.match(r'// (\w+)::',t).group(1); a='rebuild/'+re.search(r'#include "\.\./(.*)"',t).group(1)
    s=open(a).read(); ls=s.split('\n')
    code=[l for l in ls if l.startswith('#define ') or l.startswith('#include ')]
    if not re.search(r'#include "engine/%s\.h"'%c,s): print(r,c,'no header'); continue
    h=open(F[r]).read(); title=re.search(r'^// %s::%s\(.*$'%(c,c),h,re.M); leaf=re.search(r'^// Leaf: .*$',t,re.M).group(0); tab=re.search(r'class table (0x\w+)',t).group(1)
    nm=re.search(r'^// Name: .*$',t,re.M).group(0)
    b=re.search(r'(\d+) bytes',h); opt='#pragma optimize("s"' in h
    com=[title.group(0) if title else f'// {c}::{c}() -- default constructor',leaf,f'// Retail: Fable.exe (TLC, VC7.1) @ 0x{r.upper()}, {b.group(1) if b else "?"} bytes.',nm+f' It stores the class table {tab} (RTTI name {c}).',
      f'// Class: engine/{c}.h with the members and the virtual functions of the PDB class record, on the switches of Alloc 0x{os.path.basename(a)[-12:-4].upper()}, so the table this unit writes has all 25 slots of Fable.exe.',
      '// Shape: the definition modules are compiled for size; the pragma stands behind the includes, so that inline functions of the headers keep the command line\'s setting.']
    open(O+r+'.cpp','w').write('\n'.join(com+code)+f'\n#pragma optimize("s", on)\n\n{c}::{c}()\n{{\n}}\n'); n+=1
print(n)
