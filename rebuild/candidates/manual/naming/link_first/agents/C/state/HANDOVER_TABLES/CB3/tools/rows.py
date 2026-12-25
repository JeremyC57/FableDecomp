import os,re,csv,glob,collections
PL=os.environ['PL'];RS=os.environ['RS']
tsv=lambda p:list(csv.DictReader(open(p,encoding='utf-8'),delimiter='\t',quoting=3))
def prow(p):
    return {m.group(2):m.group(1) for m in re.finditer(r'^--- a/(\S*?([0-9a-f]{8})\.cpp)',open(p,encoding='latin-1').read(),re.M)}
C1D=set(prow(PL+'/C1/patches/SCRIPTDTOR.patch'))
C2D={}
for p in sorted(glob.glob(PL+'/C2/patches/G1_*.patch')):
    for a in prow(p): C2D[a]=os.path.basename(p)[:-6]
C1O=collections.defaultdict(list)
for p in glob.glob(PL+'/C1/patches/*.patch'):
    if 'SCRIPTDTOR' in p: continue
    for a in prow(p): C1O[a].append(os.path.basename(p)[:-6])
C2O=collections.defaultdict(list)
for p in glob.glob(PL+'/C2/patches/P*.patch'):
    for a in prow(p): C2O[a].append(os.path.basename(p)[:-6])
RS1={os.path.basename(f)[:-5]:os.path.basename(os.path.dirname(f)) for f in glob.glob(RS+'/RS1/patches/*/*.diff')}
HOLD={r['row'] for r in tsv(RS+'/RS1/ON_HOLD.tsv')}
OUT={'00d823a0','00e2a900','00e3e720','00ee2db0','00deb000','008d1440'}
HAND={os.path.basename(f)[:8] for f in glob.glob(RS+'/RS1/start_for_hand/*')}
if __name__=='__main__':
    D=C1D|set(C2D)
    print('C1 dtor',len(C1D),'C2 dtor',len(C2D),'both',len(C1D&set(C2D)),'union',len(D))
    n=D-set(RS1); print('no RS1 patch',len(n),'hold',len(n&HOLD),'out',len(n&OUT),'handstart',len(n&HAND),'other C1',len(n&set(C1O)),'other C2',len(n&set(C2O)))
    print(collections.Counter(RS1.get(a,'-') for a in D))
    print(sorted(n&HAND))
