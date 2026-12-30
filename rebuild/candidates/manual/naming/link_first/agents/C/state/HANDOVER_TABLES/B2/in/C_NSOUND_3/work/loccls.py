"""loccls.py SRCDIR ROWS: classes that a row defines itself and the shared headers (libpk, engine) that define the same name; mark N = the class was not in the base text"""
import re,sys,os,glob
L='SCRATCH/lanes/CD2/'; I=L+'n3/t/rebuild/include/'
rx=re.compile(r'^\s*(?:template *<[^>]*> *)?(?:struct|class)\s+(\w+)\b[^;(){}]*\{',re.M)
cl=lambda t:re.sub(r'//.*','',t)
D={}
for f in glob.glob(I+'libpk/*.h')+glob.glob(I+'engine/*.h'):
    for m in rx.finditer(cl(open(f,errors='replace').read())): D.setdefault(m[1],set()).add(f[len(I):])
if __name__=='__main__':
    for r in open(L+'n3/rows.txt').read().split():
        a=set(rx.findall(cl(open(sys.argv[1]+f'/{r}.cpp').read()))); h=glob.glob(L+f'tree/rebuild/src/compiled/{r[:2]}/{r[2:4]}/*_{r}.cpp')[0]; b=set(rx.findall(cl(open(h).read())))
        for c in sorted(a): print(r,'N' if c not in b else ' ',c,' '.join(sorted(D.get(c,[]))[:4]) or '-',sep='\t')
