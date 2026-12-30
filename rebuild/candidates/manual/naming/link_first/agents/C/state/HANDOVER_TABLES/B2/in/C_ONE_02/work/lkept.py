"""lkept.py KIT : LOCAL_KEPT.tsv: every class with a body that a row's text defines itself (also `template <>` and after `namespace x {` on one line) and that a shared header defines too; stood at HEAD (own name, or the
local class that the new name replaces) or new. Casts: reinterpret_cast / C pointer casts that HEAD's text does not have."""
import sys,glob,subprocess; from base import *
K=sys.argv[1]; H0=lambda q: subprocess.run(['git','-C',W[:-1],'show','HEAD:'+q],capture_output=True).stdout.decode('latin1').replace('\r\n','\n')
D=re.compile(r'(?m)(?:^|[{};])[ \t]*(?:template\s*<(?:[^<>]|<[^<>]*>)*>\s*)?(class|struct|union)\s+(?:__declspec\([^)]*\)\s*)?((?:\w+::)*\w+)\b(?=[^;(){}=]*\{)')
st=lambda t: re.sub(r'//[^\n]*|/\*.*?\*/','',t,flags=re.S)
def defs(t): return {m[2].split('::')[-1] for m in D.finditer(st(t))}
sh=set()
for p in glob.glob(W+'rebuild/include/**/*',recursive=True):
    if p.endswith(('.h','.inl')): sh|=defs(open(p,encoding='latin1').read())
C=lambda t:(len(re.findall(r'reinterpret_cast\s*<',st(t))),len(re.findall(r'\(\s*(?:const\s+)?(?:unsigned\s+)?[A-Za-z_][\w:]*(?:\s+const)?\s*\*+\s*\)',st(t))))
out=['# '+K]; new=[]; cr=[]; n=0
for a in open('in/%s/rows.txt'%K).read().split():
    k=open('in/%s/src/%s.cpp'%(K,a),encoding='latin1').read(); h=H0('rebuild/src/compiled/'+ent[a]['Source']); dk,dh=defs(k),defs(h)
    for c in sorted(dk&sh):
        if c in dh: out.append('%s\t%s\tstood at HEAD in this row; the names of the kit change, the class does not'%(a,c)); 
        else: new.append((a,c,sorted(dh-dk))); out.append('%s\t%s\tthe local model stood at HEAD under another name; it takes the name that Fable.exe\'s callers use, its members do not change'%(a,c))
    x,y=C(k),C(h)
    if sum(x)>sum(y): cr.append((a,x,y)); n+=sum(x)-sum(y)
print('kept',len(out)-1,'rows',len({l.split('\t')[0] for l in out[1:]}),'new',len(new)); [print('  NEW',*q) for q in new]; print('rows with more casts',len(cr),'casts',n); [print('  ',*q) for q in cr]
json_=out; open('in/%s/LOCAL_KEPT.tsv'%K,'w').write('\n'.join(out)+'\n')
