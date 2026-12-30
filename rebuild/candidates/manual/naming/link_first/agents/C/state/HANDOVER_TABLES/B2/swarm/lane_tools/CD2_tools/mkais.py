# mkais.py: R_AISTATE rows of ED3's list whose only shared header is CAIStateGroupBase.h: RS2's draft on HEAD's header (its switch _MEMBERS has the whole virtual list)
import os,re,glob,difflib,collections
L=os.environ['L'];W=os.environ['W'];RS=os.environ['RS'];os.chdir(W)
R=[l.rstrip('\n').split('\t') for l in open(L+'/uc/ed3.tsv')]; idx={f[-12:-4]:f for f in glob.glob('rebuild/src/compiled/*/*/*.cpp')}
rows=[r[0] for r in R if len(r)>5 and 'R_AISTATE' in r[2] and r[5]=='CAIStateGroupBase.h']; out=[];odd=collections.Counter()
for r in rows:
    h=open(idx[r],encoding='utf-8',errors='replace',newline='').read().replace('\r\n','\n'); d=open(f'{RS}/RS2/rows/{r}.cpp',encoding='utf-8',errors='replace',newline='').read().replace('\r\n','\n')
    t=d
    if 'FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS' not in t:
        assert t.count('#define FABLE_RETAIL_CAISTATEGROUPBASE\n')==1,r
        t=t.replace('#define FABLE_RETAIL_CAISTATEGROUPBASE\n','#define FABLE_RETAIL_CAISTATEGROUPBASE\n#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS\n')
    else: odd['has members']+=1
    t=t.replace('// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).\npublic:\n','    // the virtual functions this class declares (FableWin.pdb, one PDB)\npublic:\n')
    open(f'{L}/nv/ais/{r}.cpp','w').write(t); out.append(r)
    gone=[x[1:].strip() for x in difflib.ndiff(h.split('\n'),t.split('\n')) if x.startswith('- ')]
    for g in gone: odd[re.sub(r'0x[0-9A-F]{8}','ADDR',g)[:110]]+=1
open(L+'/uc/ais.txt','w').write('\n'.join(out)+'\n'); print(len(out))
for k,v in odd.most_common(40): print(v,k)
