"""all.py : (clean worktree) TABDTOR_2 whole: edits.patch (ten constructor / Clone rows), the implicit form of 008ec850, names.py (five slot functions), GROUP_1/edit.py (six rows), three thin rows; writes rows_all.txt"""
import os,re,subprocess,sys
K=os.environ['KEEP']; D=K+'/TABDTOR_2/'
run=lambda *a:subprocess.run(a,check=True)
run('git','apply',D+'edits.patch')
F={x.rsplit('_',1)[1][:8]:x for x in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split() if x.endswith('.cpp')}
rd=lambda f:open(f,encoding='utf-8',errors='surrogateescape',newline='').read()
def wr(f,t): open(f,'w',encoding='utf-8',errors='surrogateescape',newline='').write(t)
f=F['008ec850']; t=rd(f); n='\r\n' if '\r\n' in t else '\n'; t=t.replace('\r\n','\n')
t,k=re.subn(r'(?m)^class CDefPointeeBase;\ntemplate <class T> class CDefPointer \{(?:.*\n)*?\};\n','#define FABLE_RETAIL_DEF_CLASS_BASE\n#include "engine/CDefPointer.h"                          // CDefPointer<T> (forced-inline release)\n',t); assert k==1
t,k=re.subn(r'(?m)^.*virtual ~CTCDegradableBase\(\);.*\n','',t); assert k==1
wr(f,t.replace('\n',n))
run('python3',D+'names.py','.'); run('python3',K+'/GROUP_1/edit.py','.')
R=open(D+'rows.txt').read().split()+'00923fd0 00924040 00924260 009242d0 008f55f0'.split()+open(K+'/GROUP_1/rows.txt').read().split()
for a,c,p in (('007b8090','CTCOverheadDisplay','007b7bc0'),('007eef60','CTCSmashableBase','007eebe0'),('008ece80','CTCDegradableBase','008ec850')):
    f=F[a]; n='\r\n' if '\r\n' in rd(f) else '\n'
    wr(f,("// %s::`scalar deleting destructor'(unsigned int) -- the compiler's own function of the class: it runs the destructor and frees the object when bit 0 of the flags is set\n// Leaf: ??_G%s@@UAEPAXI@Z\n// Unit: Option S thin row (owner ruling 2026-11-24) of 0x%s, whose file writes the class table and with it this function; it has no code of its own.\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s; the callees are named by the unit.\n#include \"../%s\"\n"%(c,c,p.upper(),a.upper(),F[p][len('rebuild/'):])).replace('\n',n)); R.append(a)
open(D+'rows_all.txt','w').write('\n'.join(R)+'\n'); print(len(R),'rows in all')
