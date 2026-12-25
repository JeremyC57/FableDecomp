"""mvrow.py FROM TO ROW...: moves rows between two kits in in/ (names, rows, desc with the prefix constants, src, tests)"""
import sys,re,os,shutil
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/'; A,B,*R=sys.argv[1:]
for f in ('names.txt','rows.txt'):
    a=open(L+A+'/'+f).read().split('\n'); m=[l for l in a if l[:8] in R]; print(f,len(m))
    open(L+A+'/'+f,'w').write('\n'.join(l for l in a if l[:8] not in R)); t=open(L+B+'/'+f).read().rstrip('\n'); open(L+B+'/'+f,'w').write(t+'\n'+'\n'.join(m)+'\n')
a=open(L+A+'/desc.py').read(); b=open(L+B+'/desc.py').read(); ns={}; exec(a,ns); D=ns['D']
for r in R:
    os.replace(L+f'{A}/src/{r}.cpp',L+f'{B}/src/{r}.cpp')
    if r in D:
        a,n=re.subn(r"(?m)^['\"]%s['\"]:.*\n"%r,'',a); assert n==1,r
        b=re.sub(r"(?m)^D=\{\n?",lambda k:'D={\n'+repr(r)+':'+repr(D[r])+',\n',b,count=1)
open(L+A+'/desc.py','w').write(a); open(L+B+'/desc.py','w').write(b); ns={}; exec(b,ns); print('desc',[r for r in R if r in ns['D']])
for f in os.listdir(L+A):
    p=L+A+'/'+f
    if os.path.isfile(p) and any(r in open(p,errors='replace').read() for r in R): print('still named in',f)
if os.path.isdir(L+A+'/tests'): print([t for t in os.listdir(L+A+'/tests') if any(r in t for r in R)])
