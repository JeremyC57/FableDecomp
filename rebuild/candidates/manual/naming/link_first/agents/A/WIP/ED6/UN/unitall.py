"""unitall.py KIT prep|tests : prep (no compile) = pick is there, objects of the units from FRESH; 'tests' writes the tests of every row of the kit, runs them with the unit's object, and sorts them by the rule of 2 January 2027:
an empty test is always replaced; a test that runs a copy is replaced where the script is right at once; where it is not, the old test stays. No hand work.
Writes w/UN/<KIT>/: g/ (stage of the new tests), ts3/ (tests for the kit), TESTS.tsv (row, unit or thin, old test, kind, result), sample (rows for the changed-instruction run: every empty one, for copies two rows of each kind and length of function)"""
import sys,os,re,shutil,subprocess,collections; sys.path.insert(0,'w/UN'); KIT,FR=sys.argv[1:3]; sys.argv=['x']; import importlib.util as iu
sp=iu.spec_from_file_location('ut','w/UN/unit_test_gen.py'); ut=iu.module_from_spec(sp); sp.loader.exec_module(ut); from stubs import stub; W=os.environ['W']
D='w/UN/%s/'%KIT; G=[l.rstrip('\n').split('\t') for l in open('w/UN/%s.pick.tsv'%KIT)]
for x in('g','ts3'): shutil.rmtree(D+x,ignore_errors=True); os.makedirs(D+x)
os.makedirs(D+'g/on'); R=[]; U={}
for g in G:
    for a in [g[0]]+g[1].split(): U[a]=g[0]; shutil.copy(FR+'/%s.obj'%g[0],D+'g/on/%s.obj'%a)
T={}
for a in U:
    p=ut.one('tests',a,'_test'); old='empty' if stub(open(p,encoding='latin1').read()) else 'copy'; t,k=ut.make(a,D+'g/on/%s.obj'%a); q=p[len(W)+1:]
    if t: os.makedirs(os.path.dirname(D+'g/'+q),exist_ok=True); open(D+'g/'+q,'w',newline='\n').write(t)
    T[a]=[old,k if t else '-','' if t else 'refused: '+k,q]
run=[a for a in U if not T[a][2]]; r=subprocess.run(['nice','bash','w/T14/t.sh',D+'g']+run,capture_output=True,text=True).stdout; open(D+'g/run.txt','w').write(r)
res=dict(re.findall(r'^(00[0-9a-f]{6})\n   ([A-Z_]+ (?:alone|with object)|TCC_FAIL)',r,re.M)); S=collections.defaultdict(list); out=open(D+'TESTS.tsv','w'); sm=[]
for a in sorted(U):
    o,k,w,q=T[a]; w=w or res.get(a,'no result'); ok=w=='PASS with object'
    if ok:
        os.makedirs(os.path.dirname(D+'ts3/'+q),exist_ok=True); shutil.copy(D+'g/'+q,D+'ts3/'+q)
        tb,_=ut.table(D+'g/on/%s.obj'%a); leaf=re.search(r'^// Leaf: (\S+)',open(ut.one('src/compiled',a,''),encoding='latin1').read(),re.M)[1]; import struct; b=open(D+'g/on/%s.obj'%a,'rb').read(); n=struct.unpack_from('<I',b,20+40*(tb[leaf][0]-1)+16)[0]
        if o=='empty' or len(S[k,n])<2: sm.append(a)
        if o!='empty': S[k,n].append(a)
    out.write('\t'.join((a,'unit' if U[a]==a else 'thin',o,k,w,'new' if ok else 'old test stays'))+'\n')
open(D+'sample','w').write('\n'.join(sm)+'\n'); out.close()
c=collections.Counter(tuple(l.rstrip('\n').split('\t')[i] for i in(1,2,5)) for l in open(D+'TESTS.tsv')); [print(*k,n) for k,n in sorted(c.items())]; print('sample',len(sm),'kinds of copy tests',{'%s %d'%k:len(v) for k,v in S.items()}); [print(l.rstrip()) for l in open(D+'TESTS.tsv') if 'old test stays' in l]
