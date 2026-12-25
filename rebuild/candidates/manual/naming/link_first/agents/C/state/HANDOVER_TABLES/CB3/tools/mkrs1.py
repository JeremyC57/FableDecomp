# mkrs1.py KIT GROUP... : inputs for a kit of RS1 rows with the one-line edit and C1's other edits of the same rows. Writes in/KIT/{KIT,HAND,MODEL}.tsv, rows.txt, EDITS.tsv (row, edit), apply.sh-like list.
import sys,os,csv,glob,re; sys.path.insert(0,os.environ['L']+'/tools'); from rows import *
if os.environ.get("NOHOLD"): HOLD=set()   # main 2026-12-23: 86 rows free
K,G=sys.argv[1],sys.argv[2:]; D=os.environ['L']+'/in/'+K; os.makedirs(D+'/p',exist_ok=True)
UND=set() if os.environ.get('UNDEC') else set('00d02b80 00d37530 00dc3fc0 00e1b1f0 00e7e640 00def6a0'.split())
allr=sorted(a for a,g in RS1.items() if g in G) if not os.path.exists(G[0]) else sorted(open(G[0]).read().split()); out=[(a,"hold" if a in HOLD else "out" if a in OUT else "undecided") for a in allr if a in HOLD|OUT|UND]
R=[a for a in allr if a not in HOLD|OUT|UND]; S=set(R)
COMB={os.path.basename(f)[:8]:f for f in glob.glob(RS+'/RS1/combined/*.cpp')}
def split(p):
    t=open(p,encoding='latin-1',newline='').read(); d={}
    for x in re.split(r'(?m)^(?=(?:diff --git|--- a/))',t):
        m=re.search(r'(?m)^--- a/\S*?([0-9a-f]{8})\.cpp',x)
        if m: d[m.group(1)]=x
    return d
P={os.path.basename(p)[:-6]:split(p) for p in glob.glob(PL+'/C1/patches/*.patch')}
if os.environ.get('UNDEC'): P.update({os.path.basename(p)[:-6]+'_DECL':split(p) for p in glob.glob(PL+'/C1/patches/undecided/*.patch')})   # C_DTORDECL_1, A's yes of 2026-12-23
with open(D+'/EDITS.tsv','w') as f:
    f.write('row\tedit\tfile\n')
    for a in R:
        L=[]
        for g,d in sorted(P.items(),key=lambda x:(x[0]!='SCRIPTDTOR',x[0])):
            if g=='W_NEEDCTOR': continue   # needs C1's header opt-ins (blocks/), not landed
            if a in d:
                q=f'{D}/p/{a}.{g}.patch'; open(q,'w',encoding='latin-1',newline='').write(d[a]); L.append((g,q))
        own_c=os.environ['L']+f'/combined/{a}.cpp'
        if os.path.exists(own_c): L=[('COMBINED',own_c)]
        elif a in COMB: L=[x for x in L if x[0]!='SCRIPTDTOR']; L.insert(0,('COMBINED',COMB[a]))
        elif a in RS1: L.append(('RS1',f'{RS}/RS1/patches/{RS1[a]}/{a}.diff'))
        for g,q in L: f.write(f'{a}\t{g}\t{q}\n')
own=set(); 
with open(D+'/HAND.tsv','w') as f:
    f.write('owner\told\tnew\ttarget\n')
    for p in sorted(glob.glob(PL+'/C2/kits/G1/G1_*.hand.tsv')):
        for l in open(p).read().splitlines()[1:]:
            if l.split('\t')[0] in S: f.write(l+'\n'); own.add(l.split('\t')[0])
with open(D+'/KIT.tsv','w') as f:
    f.write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n')
    if own: f.write('00f35b40\tSCRIPTDTOR\timplicit_destructor\tuse\trespell_existing_model\t??1CEntityScriptBase@@UAE@XZ\t%s\t\n'%','.join(sorted(own)))
open(D+'/MODEL.tsv','w').write('row\n'+''.join(a+'\n' for a in R)); open(D+'/rows.txt','w').write('\n'.join(R)+'\n')
print(K,len(R),'rows; left out',out)
