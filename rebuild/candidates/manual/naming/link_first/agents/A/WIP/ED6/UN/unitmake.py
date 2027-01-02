"""unitmake.py KIT PICK.tsv FRESH : PICK (unit, thin rows, file, flag lines) judged again with objects compiled at the head (FRESH/<row>.obj), the rows' tests run with the unit's object, then the sources.
Writes w/UN/<KIT>/: all/<row>.cpp, MV.tsv, CATALOG_EDITS.tsv, TO_STRONG etc are never written (a group that needs one is refused), REFUSED.tsv, ts/ (test stage)"""
import sys,os,shutil; KIT,PICK,FR=sys.argv[1:4]; os.environ['LIB']='1'; D='w/UN/%s/'%KIT; sys.argv=['x',D]; exec(open('w/J/unitgen.py').read().replace("SRC_=open('w/J/dbltab.py').read()","SRC_=open('w/J/dbltab.py').read().replace(\"for k,p in (\",\"for k,p in (('fresh','%s/%%s.obj'%%u),\")"%FR))
shutil.rmtree(D,ignore_errors=True); os.makedirs(D+'all'); os.makedirs(D+'ts/on'); L=[l.rstrip('\n').split('\t') for l in open(PICK)]; J=[]; ref=[]
for u,t,f,_ in L:
    U=[u]+t.split(); r=[x for x in U if not os.path.exists(FR+'/%s.obj'%x)]; assert not r,r
    rows,thin,why,fl,f2=judge(['','','','',u,'',' '.join(U)]); J.append((u,rows,thin,why,fl,f2))
K_=collections.Counter(crt(OP[x[0]]) for x in J); assert len(K_)==1,('units of more than one runtime library, make a kit for each',K_)
def test(a): return 'rebuild/tests/'+CAT[a]['TestSource']
run=[]
for u,rows,thin,why,fl,f in J:
    for a in rows:
        t=test(a); os.makedirs(os.path.dirname(D+'ts/'+t),exist_ok=True); shutil.copy(W+t,D+'ts/'+t); shutil.copy(OP[u],D+'ts/on/%s.obj'%a); run.append(a)
r=subprocess.run(['bash','w/T14/t.sh',D+'ts']+run,capture_output=True,text=True).stdout; open(D+'tests.log','w').write(r); res=dict(re.findall(r'^(00[0-9a-f]{6})\n   ([A-Z_]+ (?:alone|with object)|TCC_FAIL)',r,re.M))
DROP=('Shape','TU','Callee','Convention','Structures','Layout','Data','Module','Grades','Inline-budget','Was ','Inline','Plan','Class')
M={}; E=[]
for u,rows,thin,why,fl,f in J:
    for a in rows:
        if not res.get(a,'').startswith('PASS'): why.append('R6 the test of %s does not pass with the object of the unit: %s'%(a,res.get(a)))
    if why: ref.append((u,' '.join(thin),' | '.join(why))); continue
    FL={a:y for a,x,y in fl}; cl='::'.join(reversed(min((scope(LEAF[a]) for a in rows),key=len)))
    for a in thin:
        H=[]
        for l in open(W+P[a],encoding='latin1').read().replace('\r\n','\n').split('\n'):
            if not l.startswith('//') or l.startswith('// ----'): break
            H.append(l)
        K=[H[0]]; on=True
        for l in H[1:]:
            m=re.match(r'// ?([A-Z][\w-]*)[ \w./@()-]*?[:(]',l)
            if m and not l.startswith('//  '): on=not (m[1]+' ').startswith(DROP)
            if on and not re.match(r'//   Was (landed|a free)|//   Spellings unified',l): K.append(l)
        x=FL.get(a,CAT[a].get('CompilerFlags') or ''); K=[l for l in K if not l.startswith('// Flags:')]; lf=[i for i,l in enumerate(K) if l.startswith('// Leaf: ')]; assert len(lf)==1,(a,lf); K[lf[0]]='// Leaf: '+LEAF[a]
        if CAT[a].get('CompilerFlags') or a in FL: K.insert(lf[0]+1,'// Flags: '+(x if x!='-' else CAT[u].get('CompilerFlags') or ''))
        ob_,hp=f.split(' '); K.append('// Option S thin row (owner ruling 2026-11-24) of 0x%s: the PDB puts the functions of %s%s into one original object, %s. That unit holds this function, equal to retail with all call targets.\n//   The unit is included below with no code of its own.'%(u.upper(),cl,' ('+hp+')' if hp!='-' else '',ob_))
        open(D+'all/%s.cpp'%a,'w',encoding='latin1',newline='').write('\n'.join(K)+'\n#include "../%s"\n'%P[u].split('rebuild/',1)[1]); M[a]='thin row of 0x%s; its own copy of the class is gone'%u.upper()
    E+=fl
open(D+'MV.tsv','w').write(''.join('%s\t%s\n'%x for x in sorted(M.items()))); open(D+'REFUSED.tsv','w').write(''.join('\t'.join(x)+'\n' for x in ref))
if E: open(D+'CATALOG_EDITS.tsv','w').write('address\tfield\told\tnew\n'+''.join('%s\tCompilerFlags\t%s\t%s\n'%x for x in sorted(E)))
print(len(J),'groups,',len(J)-len(ref),'kept,',len(ref),'refused;',len(M),'thin rows,',len(E),'flag lines; tests',collections.Counter(res.values())); [print('REFUSED',*x) for x in ref]
