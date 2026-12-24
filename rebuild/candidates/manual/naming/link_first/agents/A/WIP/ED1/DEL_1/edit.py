"""edit.py ROOT : deleting destructors as thin rows: the row includes the landed constructor row whose object emits the class's ??_G; cand.txt = row, name, constructor row(s)"""
import os,re,subprocess,sys
K=os.environ['KEEP']+'/DEL_1/'; root=sys.argv[1]; R=[]; H=[]
F={x.rsplit('_',1)[1][:8]:x for x in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split() if x.endswith('.cpp')}
skip=set(open(K+'skip.txt').read().split()) if os.path.exists(K+'skip.txt') else set()
for l in open(K+'cand.txt'):
    q=l.split(); a,s,p=q[:3]
    if a in skip: continue
    m=re.fullmatch(r'\?\?_G([\w@]+?)@@UAEPAXI@Z',s); cls='::'.join(reversed(m[1].split('@'))); f=F[a]; crlf=b'\r\n' in open(f,'rb').read()
    t="// %s::`scalar deleting destructor'(unsigned int) -- the compiler's own function of the class: it runs the destructor and frees the object when bit 0 of the flags is set\n// Leaf: %s\n// Unit: Option S thin row (owner ruling 2026-11-24) of 0x%s, whose file writes the class table and with it this function; it has no code of its own.\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s; the callees are named by the unit.\n#include \"../%s\"\n"%(cls,s,p.upper(),a.upper(),F[p][len('rebuild/'):])
    os.makedirs(os.path.dirname(root+'/'+f),exist_ok=True); open(root+'/'+f,'w',newline='').write(t.replace('\n','\r\n') if crlf else t); R.append(a); H.append((a,p))
open(K+'rows.txt','w').write('\n'.join(R)+'\n'); open(K+'homes.txt','w').write(''.join('%s %s\n'%x for x in H)); print(len(R),'rows')
