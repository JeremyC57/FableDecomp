"""dt4make.py: in/C_DEFTAB_4F = constructor rows of C_DEFTAB_2 whose table is whole but for slot names that in/C_DEFTAB_4 cures + those homes + the slot-0 homes (_2s, _7) + Alloc rows of the new headers; the rest of C_DEFTAB_4 is printed"""
import re,sys,os,shutil,glob
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'
src=open(L+'r/dt2sum.py').read().split("c=collections")[0]; sys.argv=['x',L+'r/deftab2.q.out']; exec(src)
sys.path.insert(0,L+'r'); import vt
D=L+'in/C_DEFTAB_4F/'; shutil.rmtree(D+'src',ignore_errors=True); os.makedirs(D+'src'); nm={}
self_={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if '\t' in l}
def leaf(f): return re.search(r'// Leaf: (\S+)',open(f).read()).group(1)
def unit(f): m=re.search(r'_([0-9a-f]{8})\.cpp"\s*$',open(f).read()); return m and m.group(1)
def add(f): r=os.path.basename(f)[:8]; shutil.copy(f,D+'src/'); nm[r]=leaf(f)
have={x[:8] for x in os.listdir(L+'in/C_DEFTAB_4/src')}; F2={l.strip() for l in open(L+'in/C_DEFTAB_2F/rows.txt')}; units=set(); tabs=set()
for r,d in sorted(rows.items()):
    f=L+f'in/C_DEFTAB_2/src/{r}.cpp'
    if r in F2 or d['st']!='SAME' or d['neq']: continue
    b=[x for x in d['s'] if not x.startswith('NOHOME0:')]; need=[x.split(':')[1] for x in b]; short=[x for x in d['t'] if len(set(re.search(r' (\d+)/(\d+) ',x+' ').groups()))>1]
    miss=[a for a in need if a not in have and not self_.get(a,'').startswith(('?Transfer@','?Copy@','?GetSizeofClass@'))]
    if short or miss: print('NOT',r,leaf(f),'short' if short else '',miss); continue
    add(f); units.add(unit(f))
    for a in need:
        if a in have: add(L+f'in/C_DEFTAB_4/src/{a}.cpp')
for d2 in ('2s','7'):
    for f in sorted(glob.glob(L+f'in/C_DEFTAB_{d2}/src/*.cpp')):
        if unit(f) in units and os.path.basename(f)[:8] not in nm and os.path.basename(f)[:8] not in F2: add(f)
H=[os.path.basename(x)[:-2] for x in glob.glob(L+'in/C_DEFTAB_4/hdr/*.h')]
for x in sorted(have):
    f=L+f'in/C_DEFTAB_4/src/{x}.cpp'
    if x not in nm and re.search(r'engine/(%s)\.h'%'|'.join(H),open(f).read()): add(f)
for x in sorted(have):
    f=L+f'in/C_DEFTAB_4/src/{x}.cpp'
    if x not in nm and unit(f) in nm: add(f)
rest=sorted(have-set(nm))
open(D+'rows.txt','w').write(''.join(r+'\n' for r in sorted(nm))); open(D+'names.txt','w').write(''.join(f'{r}={s}\n' for r,s in sorted(nm.items()) if self_.get(r)!=s)); open(D+'desc.py','w').write('D={}\n')
shutil.rmtree(D+'hdr',ignore_errors=True); shutil.copytree(L+'in/C_DEFTAB_4/hdr',D+'hdr'); open(D+'NEW','w').write(''.join(f'rebuild/include/engine/{h}.h\n' for h in sorted(H)))
print(len(nm),'rows; constructors',sum(1 for v in nm.values() if v.startswith('??0')),'slot0',sum(1 for v in nm.values() if v.startswith('??_G')),'rest of _4:',len(rest),' '.join(rest))
shutil.rmtree(D+'tests',ignore_errors=True)
for f in glob.glob(L+'in/C_DEFTAB_4/tests/*/*/*_test.cpp'):
    if f[-17:-9] in nm: o=D+f[len(L+'in/C_DEFTAB_4/'):]; os.makedirs(os.path.dirname(o),exist_ok=True); shutil.copy(f,o)
print('tests',len(glob.glob(D+'tests/*/*/*.cpp')))
