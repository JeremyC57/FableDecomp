"""dt3make.py: in/C_DEFTAB_3F = constructor rows of C_DEFTAB_3 that are SAME with whole tables + the slot homes of those tables (from _4, slot 0 written here as thin rows on the constructor's unit)"""
import re,sys,os,shutil,glob,subprocess,struct
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'
src=open(L+'r/dt2sum.py').read().split("c=collections")[0]; ex=sys.argv[1:]
open(L+'r/d3all.out','w').write(''.join(open(x,errors='replace').read().replace('\0','') for x in [L+'r/deftab3.q.out']+[L+f'r/d3{k}.out' for k in 'bcdefghijklmn'] if os.path.exists(x)))
sys.argv=['x',L+'r/d3all.out']; exec(src); sys.argv=['x']+ex
sys.path.insert(0,L+'r'); import vt
t=open(L+'r/defthin.py').read(); i=t.index('PD={}'); j=t.index('files={'); exec(t[i:j]); exec(t[t.index('def dtor'):t.index('for r,(c')])
fs=subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split(); F={os.path.basename(p)[-12:-4]:p[len('rebuild/src/'):] for p in fs}
self_={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if '\t' in l}
D=L+'in/C_DEFTAB_3F/'; shutil.rmtree(D+'src',ignore_errors=True); os.makedirs(D+'src'); nm={}
def leaf(f): return re.search(r'// Leaf: (\S+)',open(f).read()).group(1)
def add(f): r=os.path.basename(f)[:8]; shutil.copy(f,D+'src/'); nm[r]=leaf(f)
have={x[:8] for x in os.listdir(L+'in/C_DEFTAB_4/src')}
other={l.strip() for k in ('1','2F','4F','6') for l in open(L+f'in/C_DEFTAB_{k}/rows.txt')}
OUT={l.strip() for l in open(L+'../CB3/in/C_BLOCKDEF_1/rows.txt')}|{'004de8c2','004d405a','00f25cb0','004e284b','00458c19','00f29c10'}
W={}
for l in open(L+'r/defslots.tsv'):
    o,c,tab,s,a,h,want=l.rstrip('\n').split('\t')
    if s=='0': W[a]=(c,tab,want)
for r,d in sorted(rows.items()):
    f=L+f'in/C_DEFTAB_3/src/{r}.cpp'
    if d['st']!='SAME' or r in OUT or r in other or not os.path.exists(f): continue
    if any(len(set(re.search(r' (\d+)/(\d+) ',x+' ').groups()))>1 for x in d['t']): print('NOT short',r); continue
    need=[x.split(':') for x in d['s']]; miss=[a for k,a in need if k!='NOHOME0' and a not in have]
    if miss: print('NOT',r,miss); continue
    add(f)
    for k,a in need:
        if k!='NOHOME0': add(L+f'in/C_DEFTAB_4/src/{a}.cpp'); continue
        c,tab,w=W[a]; g=PD.get(w,{}); e=PD.get(w.replace('??_G','??_E',1),{}); ev=[]
        q=lambda q:', '.join(k+(' 0x'+v.upper().zfill(8) if v else '') for k,v in q.items())
        if g: ev.append(q(g)+(' has it' if len(g)==1 else ' have it'))
        if e: ev.append(q(e)+(' has' if len(e)==1 else ' have')+' the ??_E form')
        if not ev: ev=['no PDB has it; the class is the one of the table (RTTI)']; print('NO PDB',a,w)
        open(D+'src/'+a+'.cpp','w').write(f"// {c}::`scalar deleting destructor'(unsigned int) -- slot 0 of the class table 0x{tab.upper()}: run the destructor 0x{dtor(int(a,16)):08X}, then free the object when flag bit 0 is set\n// Leaf: {w}\n// Name: written by the compiler; {', '.join(ev)}.\n// TU: VC7.1 writes it beside the class table, in the unit of 0x{r.upper()}, included below with no code of its own (Option S).\n#include \"../src/{F[r]}\"\n"); nm[a]=w
for f in glob.glob(L+'in/C_DEFTAB_8/src/*.cpp'): add(f)
shutil.rmtree(D+'hdr',ignore_errors=True); os.makedirs(D+'hdr'); ALL=''.join(open(x).read() for x in glob.glob(D+'src/*.cpp'))
for h in sorted(glob.glob(L+'in/C_DEFTAB_3/hdr/*.h')+glob.glob(L+'in/C_DEFTAB_4/hdr/*.h')+glob.glob(L+'in/C_DEFTAB_8/hdr/*.h')):
    b=os.path.basename(h); o='rebuild/include/engine/'+b; sw=set(re.findall(r'FABLE_RETAIL_\w+',open(h).read())); sw-=set(re.findall(r'FABLE_RETAIL_\w+',open(o).read())) if os.path.exists(o) else set()
    if (os.path.exists(o) and any(re.search(r'#define '+x+r'\b',ALL) for x in sw)) or (not os.path.exists(o) and f'"engine/{b}"' in ALL): shutil.copy(h,D+'hdr/'); print('hdr',b)
open(D+'NEW','w').write(''.join('rebuild/include/engine/'+x+'\n' for x in sorted(os.listdir(D+'hdr'))))
for r,d in rows.items():
    if r in nm and d['neq']: print('NEQ',r,d['neq'])
open(D+'rows.txt','w').write(''.join(r+'\n' for r in sorted(nm))); open(D+'names.txt','w').write(''.join(f'{r}={s}\n' for r,s in sorted(nm.items()) if self_.get(r)!=s)); open(D+'desc.py','w').write('D={}\n')
print(len(nm),' '.join(sorted(nm)))
shutil.rmtree(D+'tests',ignore_errors=True)
for f in glob.glob(L+'in/C_DEFTAB_4/tests/*/*/*_test.cpp'):
    if f[-17:-9] in nm: o=D+f[len(L+'in/C_DEFTAB_4/'):]; os.makedirs(os.path.dirname(o),exist_ok=True); shutil.copy(f,o)
print('tests',len(glob.glob(D+'tests/*/*/*.cpp')))
