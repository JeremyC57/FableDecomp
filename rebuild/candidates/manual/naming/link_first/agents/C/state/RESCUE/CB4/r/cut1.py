"""cut1.py: the four rows of COpinionDeedReactionDef leave C_DEFTAB_1 for the draft kit C_OPINIONVEC_1"""
import os,shutil,re
I='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/'; A=I+'C_DEFTAB_1/'; B=I+'C_OPINIONVEC_1/'; R='00471f60 0047200d 00472033 00479574'.split()
for d in ('src','tests/00/47','hdr'): os.makedirs(B+d,exist_ok=True)
for r in R: shutil.move(A+f'src/{r}.cpp',B+f'src/{r}.cpp')
for f in os.listdir(A+'tests/00/47'):
    if any(r in f for r in R): shutil.move(A+'tests/00/47/'+f,B+'tests/00/47/'+f)
if not os.listdir(A+'tests/00/47'): os.removedirs(A+'tests/00/47')
shutil.move(A+'DIFFCOPY_OK.txt',B+'DIFFCOPY_measured.txt')
for f in 'rows.txt names.txt DESCRIPTIVE.tsv ORACLE_EDITS.tsv KIT.tsv CATALOG_EDITS.tsv HAND.tsv MODEL.tsv'.split():
    T=open(A+f).read().split('\n'); k=[l for l in T if not any(l.startswith(r) or l.startswith(('delete\t'+r,'add\t'+r)) for r in R)]; g=[l for l in T if l not in k]
    head=[T[0]] if f.endswith('.tsv') and T[0] in k and not re.match(r'[0-9a-f]{8}\t',T[0]) else []
    open(A+f,'w').write('\n'.join(k)); open(B+f,'w').write('\n'.join(head+g)+'\n'); print(f,len(T),'->',len(k),'moved',len(g))
p=A+'readme_items.py'; t=open(p).read(); open(B+'readme_items_from_DEFTAB_1.py','w').write(t)
def r(a,b):
    global t; assert t.count(a)>=1,a; t=t.replace(a,b)
r("The constructors of 25 definition","The constructors of 24 definition")
r("**Nineteen deleting","**Eighteen deleting"); r("`LandscapeBackgroundPatch`, 0x0047200D had a parameter of the class `CEngineSubPrimitiveText`; both are slot 0 of the tables of `CSoundDef` (0x012349B4) and `COpinionDeedReactionDef` (0x012361DC).","`LandscapeBackgroundPatch`; it is slot 0 of the table of `CSoundDef` (0x012349B4).")
r("(`COpinionDeedReactionDef`, `CThingGroupDef`,","(`CThingGroupDef`,")
L=t.split('\n'); n=[i for i,l in enumerate(L) if '**0x00472033 takes its real name.**' in l][0]; del L[n]; t='\n'.join(L)
r("**Three tests of deleting destructors are written anew: 0x0045845A, 0x00459AA2 and 0x0047200D.** The row's","**Two tests of deleting destructors are written anew: 0x0045845A and 0x00459AA2.** The row's")
r("0x00459AA2 also checked the pointer the destructor gets, and 0x0047200D that the destructors of the member and of the base each run once per call and that the freed pointer is the object. The new ones check all of this in all three, and no less: also the order of the two destructors in 0x0047200D and the address of its member (+0x3C), a call","0x00459AA2 also checked the pointer the destructor gets. The new ones check all of this in both, and no less: also a call")
r("**Four more new tests**","**Three more new tests**"); t=re.sub(r" 0x00472033 had a test that only printed a line; the new one checks[^']*?is not changed\.","",t)
r("OPEN='","OPEN='**Left out:** the table 0x012361DC of `COpinionDeedReactionDef` with its rows 0x00471F60, 0x0047200D and 0x00479574, and the home 0x00472033. On the shared class 0x0047200D calls `~vector<EOpinionAttitudeType>`, whose home 0x00472033 still has a generated name; the right name would leave thirteen unused differing copies in landed rows outside the kit, and removing nine of them does not break their row. All four go into a later kit. ")
if 'COpinionDeed' in t.split("OPEN='")[1].split('BODY')[-1]: print('check BODY')
open(p,'w').write(t); d={}; exec(t,d); print(d['BODY'][:300]); print(t.count('00472033'),t.count('0047200D'))
