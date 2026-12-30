import re,os,glob,collections
D='SCRATCH/lanes/CD2/nt2/'
have={tuple(l.split('\t')) for l in open(D+'classes_left.tsv').read().split('\n') if l}
H=collections.defaultdict(set)
for f in glob.glob(D+'t/rebuild/include/engine/*.h'):
    t=re.sub(r'//[^\n]*','',open(f,encoding='latin-1').read())
    for m in re.finditer(r'^[ \t]*(?:template\s*<[^>]*>\s*)?(?:class|struct)\s+(\w+)[^;{(]*\{',t,re.M): H[m[1]].add(os.path.basename(f))
import sys
for r in open(D+'rows.txt').read().split():
    p=D+f'cure/{r}.cpp'; p=p if os.path.exists(p) else D+f'src/{r}.cpp'
    t=re.sub(r'//[^\n]*','',open(p,encoding='latin-1').read())
    for m in re.finditer(r'^[ \t]*(?:template\s*<[^>]*>\s*)?(?:class|struct)\s+(\w+)[^;{(]*\{',t,re.M):
        if m[1] in H and (r,m[1]) not in have: print(r,m[1],sorted(H[m[1]])[:4])
