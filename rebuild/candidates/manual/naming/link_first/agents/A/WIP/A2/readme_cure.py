"""readme_cure.py KIT : README of a cure kit from FIT.tsv (proof lines of fitcure.py), CUREK1/CURE2 (settings) and the finished build"""
import os,sys,re,collections
sys.path.insert(0,os.environ['KEEP']); K=sys.argv[1]; sys.argv[1:]=[]; import readme_lib as RL
L=os.environ['L']; N=RL.nums(K); D=N['D']; R=N['rows']; F=collections.defaultdict(list); BE={}
for l in open(L+'/cure/FIT.tsv'):
    q=l.rstrip('\n').split('\t'); F[q[0]].append(q)
for l in open(os.environ['KEEP']+'/CURE_TABLE.tsv'):
    q=l.split('\t')
    if len(q)>12: BE[q[0]]=q[3]
sh=lambda n:n if len(n)<130 else n[:127]+'...'
dt='| Row | Home | Evidence in Fable.exe | Copy, bytes | Home, bytes | Name |\n|---|---|---|---|---|---|\n'; nd=0; ot='| Row | Setting (opt-in or pragma) |\n|---|---|\n'; no=0; hel=[]
for a in R:
    st=open([D+'/stage/'+l.split('\t')[0] for l in open(D+'/FILES.tsv') if l.split('\t')[0].endswith('_%s.cpp'%a) and '/src/' in l][0],errors='replace').read()
    for q in F[a]:
        if q[1]=='ROW': 
            m=re.search(r'helpers (\d+)',q[4]); hel.append((a,int(m[1]))); continue
        assert not q[2].startswith('OPEN'),q
        nd+=1; dt+='| 0x%s | 0x%s | %s | %s | %s | `%s` |\n'%(a.upper(),q[1].upper(),q[2],q[3],q[4],sh(q[6]))
    op=[x for x in re.findall(r'(?m)^#define (FABLE_RETAIL_\w+)   // for the home (.*)$',st)]+[('pragma',x) for x in re.findall(r'(?m)^// The template copies of this object (take .*)$',st)]
    if op: no+=1; ot+='| 0x%s | %s |\n'%(a.upper(),'; '.join('`%s` (%s)'%x if x[0]!='pragma' else x[1] for x in op))
be=collections.Counter(BE.get(a,'same') for a in R); hf='rebuild/include/stlport/fable_container_instances.h'; hx=open(D+'/stage/'+hf).read() if os.path.exists(D+'/stage/'+hf) else ''
t='''# %s: used copies that Fable.exe does not have, first set

Account A kit (editor ED2). %d rows, research list RS4, cure table `used_copies/CURE_TABLE.tsv`. No name, flag or test changes%s. Built with `respell_batch.py prep / build --model --headers` at %s; every check below ran on that commit.
Behaviour of the worst copy in the row: differs %d, not decided %d, same %d.

## 1. What changes, and why

**Problem.** These rows expand templates of the shared headers with their own optimize setting, so their objects hold pick-any copies whose bytes are not Fable.exe's. In retail the linker kept the copy of another file, and that function is landed. The linker may keep any of our copies.

**Edit.** Two means, both measured per row:
1. an opt-in that a shared header already has, or the optimize state at the end of the file: the copy then has the bytes of its home (%d rows, section 3);
2. a declaration of the one instance (ruling R4b): the object holds no copy and calls the landed home (%d declarations, section 2). Opt-ins were tried first.

**Conditions of R4b, checked for every declaration by `declproof.py`.** The call was read in Fable.exe: the row's own function calls the home at the address given, or it calls a function whose copy equals its home and that home calls the instance. The own function and all class tables have HEAD's bytes and relocation names. Only the declared copy leaves the object, together with pick-any helpers that nothing else used (%d in %d rows). Every home is landed and is not touched.
%s
## 2. Declared instances

%s
The sizes differ because the row compiles the template with another optimize setting than the file that retail's copy comes from.

## 3. Opt-ins and pragma states

%s
## 4. Copies in the kit's objects

Right copies %s -> %s, wrong copies %s -> %s.

%s

## 5. Checks

%s
## 6. Not done, not checked

- The full gate and the whole link were not run by the editor.
- Rows of the first proposal that did not pass the conditions stay open in the cure table: 0x0051D870 0x006562E7 0x0065B854 0x00F2D6E0 0x00F3E120 0x005D8978 0x0060C900 0x0060EEB0 0x0061B610 0x0090D030 0x0047E9AE. There another copy in the object would change and still be wrong, or the own function changes.
- The wrong copies left in the table above are open work of the same list.

## Landing
- Queue subject: `land: %d rows call or hold the retail copy of %d template instances (%s)`
- Body: `Name-risk work, research list RS4. These rows held pick-any copies of STLport and engine templates with bytes that Fable.exe does not have. They now declare the instance and call its landed home, as retail does, or take the opt-in that gives the home's bytes. Wrong copies in the %d objects go from %s to %s. No own function changes its bytes. Built at %s.`
'''
hn=('\n**New header** `stlport/fable_container_instances.h` (declarations only, no bodies): %d switches, off by default, one per home that five or more free rows need. No row of the kit defines one of these instances itself.\n'%len(re.findall(r'(?m)^#ifdef ',hx))) if hx else ''
t=t%(K,len(R),', 1 new header' if hx else '',N['commit'],be['differs'],be['not decided'],be['same'],no,nd,sum(x[1] for x in hel),sum(1 for x in hel if x[1]),hn,dt,ot,*N['right'],*N['wrong'],N['copies'],N['checks'],len(R),len({q[1] for a in R for q in F[a] if q[1]!='ROW'}),K,len(R),*N['wrong'],N['commit'])
open(D+'/README.md','w').write(t); print(len(R),'rows',nd,'declarations',no,'opt-in rows',len(t))
