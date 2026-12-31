# setflags.py SPEC: writes the `=flags` lines of SPEC into $W/rebuild/build_candidates.ps1 (CRLF kept); prints before/after
import os,re,sys
p=os.environ['W']+'/rebuild/build_candidates.ps1'; t=open(p,newline='',encoding='utf-8').read(); nl='\r\n' if '\r\n' in t else '\n'
assert os.path.realpath(os.getcwd())==os.path.realpath(os.environ['W']),'cwd is not W'
for l in open(sys.argv[1]).read().split('\n'):
    q=l.split('\t')
    if len(q)<4 or q[1] not in('=flags','=compiler'): continue
    F={'=flags':'CompilerFlags','=compiler':'Compiler'}[q[1]]
    a,_,old,new=q[:4]; m=[x for x in re.finditer(r"\[pscustomobject\]@\{(.*?)\r?\n    \}",t,re.S) if re.search(r"Address = '%s'"%a,x[1],re.I)]; assert len(m)==1,a
    b=m[0][0]; f=re.search(r"\b%s = '([^']*)'"%F,b); assert (f[1] if f else '-')==old,(a,f and f[1])
    if f: n=b.replace(f[0],"%s = '%s'"%(F,new))
    else:
        ls=b.split(nl); i=[i for i,x in enumerate(ls) if re.search(r'^\s*Address = ',x)][0]; ind=re.match(r'\s*',ls[i])[0]; n=nl.join(ls[:-1]+[ind+"%s = '%s'"%(F,new)]+ls[-1:])
    t=t.replace(b,n,1); print(a,old,'->',new)
open(p,'w',newline='',encoding='utf-8').write(t)
