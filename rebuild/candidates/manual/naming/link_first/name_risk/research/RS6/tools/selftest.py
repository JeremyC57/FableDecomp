"""selftest.py: a deliberate mistake for each check that needs no cl (cl checks: prove.py --break, copies6.py --break, exe_check.py --break)"""
from edit import *; from clean import clean,core; import clproof as C, tempfile, shutil, subprocess, side
def ok(n,c): print('OK  ' if c else 'FAIL',n); return c
R=[]
# 1 the name reader sees one wrong letter
t='class CThing;\nstruct A { void f(CThing& t); };\nvoid g(A* a, CThing* t) { a->f(*t); }\n'
u,d,e=names(t,'/O2'); R.append(ok('name reader: the right name is there, the one with one other letter is not','?f@A@@QAEXAAVCThing@@@Z' in u and '?f@A@@QAEXABVCThing@@@Z' not in u))
# 2 the assembly compare sees another constant
a='int g(int); int f(int x) { return g(x+1); }\n'; b='int g(int); int f(int x) { return g(x+2); }\n'
R.append(ok('assembly compare: equal text equal, other constant found',same_code(a,a,'/O2',[])==[] and bool(same_code(a,b,'/O2',[]))))
# 3 object compare: a wrong map (one name of the pair changed) is reported
o=LK+'/lp4/obj/0052a070.obj'; f,_=C.funcs(o); n=[z[2] for v in f.values() for z in v[1] if z[2].startswith('?')][0]
R.append(ok('object compare: same object equal, wrong target name found',C.compare(o,o,{})[0]==[] and any(x.startswith('RELOC') for x in C.compare(o,o,{n:n+'X'})[0])))
# 4 the tidier refuses to change code
R.append(ok('tidier: code of the text never changes',core('a; b')!=core('a; c') and core(clean('int a;\n    // 0x1\nint b;\n','int a;\n    int c; // 0x1\nint b;\n'))==core('int a;int b;')))
# 5 a patch on a file that changed at the place is not applied
g=sorted(x for x in os.listdir(ME+'/groups') if x.startswith('G'))[0]; p=open(ME+'/groups/'+g+'/rows.patch',encoding='utf-8',errors='surrogateescape',newline='').read(); fn=re.search(r'--- a/(\S+)',p).group(1)
d_=tempfile.mkdtemp(dir=ME+'/work'); 
for q in set(re.findall(r'--- a/(\S+)',p)): os.makedirs(os.path.dirname(d_+'/'+q),exist_ok=True); shutil.copy(W+'/'+q,d_+'/'+q)
import apply as AP
AP.main(d_,[g],False); gone=all(open(d_+'/'+q,encoding='utf-8',errors='replace').read()!=open(W+'/'+q,encoding='utf-8',errors='replace').read() for q in set(re.findall(r'--- a/(\S+)',p)))
[shutil.copy(W+'/'+q,d_+'/'+q) for q in set(re.findall(r'--- a/(\S+)',p))]; s=open(d_+'/'+fn,encoding='utf-8',errors='surrogateescape').read(); m=[l[1:] for l in p.split('--- a/')[1].split('\n') if l.startswith('-') and l[1:].strip()]
open(d_+'/'+fn,'w',encoding='utf-8',errors='surrogateescape').write('// changed\n'.join(['','','','','']) + (s.replace(m[0],m[0]+' /*other*/',1) if m else 'x'))
x,y=AP.main(d_,[g],True); R.append(ok('patches: all of %s apply to clean files; the file with another line is refused'%g,gone and y==1)); shutil.rmtree(d_)
# 6 the choice of the side: a proven name against a made-up one, both ways round
R.append(ok('side: proven name beats a stand-in, STLport instance beats a PDB name of namespace std',side.score('?A@CThing@@QAEXXZ','pdb')>side.score('?A@CThing_Methods@@QAEXXZ','standin') and side.score('?clear@?$_List_base@JV?$allocator@J@std@@@std@@QAEXXZ','std')>side.score('?clear@?$list@J@std@@QAEXXZ','pdb')))
# 7 kinds
R.append(ok('kind of difference: types, class, const told apart',kinds('?f@A@@QAEXH@Z','?f@A@@QAEXJ@Z')==['params'] and 'class' in kinds('?f@A@@QAEXH@Z','?f@B@@QAEXH@Z') and 'const' in kinds('?f@A@@QAEXH@Z','?f@A@@QBEXH@Z')))
print(sum(R),'of',len(R)); sys.exit(0 if all(R) else 1)
