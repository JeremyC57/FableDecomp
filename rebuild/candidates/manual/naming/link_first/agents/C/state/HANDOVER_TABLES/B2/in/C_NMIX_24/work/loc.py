"""loc.py: README table of the local classes that stay although an engine header has the name; compares it with what stands in src"""
import re,os,glob
I='t/rebuild/include/engine/'; H={os.path.basename(p)[:-2] for p in glob.glob(I+'*.h')}; R=[l.rstrip('\n').split('\t') for l in open('stay.tsv')]; have=set()
for r in open('rows.txt').read().split():
    t=re.sub(r'//[^\n]*','',open(f'src/{r}.cpp',encoding='latin-1').read())
    for m in re.finditer(r'^[ \t]*(?:template *<[^>]*> *)?(?:class|struct) (\w+)\s*(?::(?!:)[^;{]*)?\{',t,re.M):
        if m[1] in H: have.add((r,m[1]))
say={(r,x) for r,c,_ in R for x in c.split()}; assert have==say,(sorted(have-say),sorted(say-have))
open('loc.md.txt','w').write('| Row | Class that stays | Why |\n|---|---|---|\n'+''.join(f'| 0x{r.upper()} | {", ".join("`%s`"%x for x in c.split())} | {w} |\n' for r,c,w in R)); print(len(R),'rows',len(say),'classes stay')
