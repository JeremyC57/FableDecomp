"""dt2make.py: in/C_DEFTAB_2F from the trials deftab2: constructor rows that are SAME with only whole tables and no wrong slot but slot 0, plus the slot-0 homes of those tables (in/C_DEFTAB_2s). Prints the rest."""
import re,sys,os,shutil
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'
src=open(L+'r/dt2sum.py').read().split("c=collections")[0]; sys.argv=['x',L+'r/deftab2.q.out']; exec(src)
D=L+'in/C_DEFTAB_2F/'; shutil.rmtree(D,ignore_errors=True); os.makedirs(D+'src'); nm={}; units=set(); rest=[]
self_={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if '\t' in l}
def leaf(f): return re.search(r'// Leaf: (\S+)',open(f).read()).group(1)
for r,d in rows.items():
    f=L+f'in/C_DEFTAB_2/src/{r}.cpp'; bad=[x for x in d['s'] if not x.startswith('NOHOME0:')]; short=[x for x in d['t'] if len(set(re.search(r' (\d+)/(\d+) ',x+' ').groups()))>1]
    if d['st']!='SAME' or bad or short or d['neq']: rest.append((r,d['st'],bad,len(short),d['neq'][:1])); continue
    shutil.copy(f,D+'src/'); nm[r]=leaf(f); units.add(re.search(r'_([0-9a-f]{8})\.cpp"',open(f).read()).group(1))
for x in sorted(os.listdir(L+'in/C_DEFTAB_2s/src')):
    f=L+'in/C_DEFTAB_2s/src/'+x
    if re.search(r'_([0-9a-f]{8})\.cpp"',open(f).read()).group(1) in units: shutil.copy(f,D+'src/'); nm[x[:8]]=leaf(f)
open(D+'rows.txt','w').write(''.join(r+'\n' for r in sorted(nm))); open(D+'names.txt','w').write(''.join(f'{r}={s}\n' for r,s in sorted(nm.items()) if self_.get(r)!=s)); open(D+'desc.py','w').write('D={}\n')
print(len(nm),'rows'); 
for x in rest: print(*x)
