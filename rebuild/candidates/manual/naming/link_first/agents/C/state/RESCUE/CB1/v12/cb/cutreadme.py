import os,re
p=os.environ['L']+'/k/C_CTORBODY_1.README.md'; t=open(p).read()
def cut(a,b,new=''):
    global t; i=t.index(a); j=t.index(b,i); t=t[:i]+new+t[j:]
cut('## The class tables\n','## The nine constructors'); cut('\nRenamed functions of the kit:','## Headers','\n')
cut('The new headers stood in a local commit','## Compiler flags'); cut('0 rows get new flags','No flags change.'); cut('The own function of each of these rows is byte-equal','## Callers')
t=t.replace('- **Tables.** @@TABLES@@\n','- **Tables.** No table changes. @@TABLES@@\n')
open(p,'w').write(re.sub(r'\n{3,}','\n\n',t))
