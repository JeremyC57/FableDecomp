import os,re
p=os.environ['L']+'/k/C_LISTDEL_1.README.md'; t=open(p).read()
def cut(a,b,new=''):
    global t; i=t.index(a); j=t.index(b,i); t=t[:i]+new+t[j:]
cut('14 are edited. 0 are unwind rows','\n\n## Why','All 14 are edited; no landed unwind row includes one of their files. @@THINJOIN@@')
cut('The new headers stood in a local commit','## Compiler flags'); cut('0 rows get new flags','No flags change.'); cut('The own function of each of these rows is byte-equal','## Callers')
cut('These rows include the file that emits','## Proof','None.\n\n')
open(p,'w').write(re.sub(r'\n{3,}','\n\n',t))
