"""edit.py ROOT : deleting destructors as thin rows: the row includes the landed constructor row whose object emits the class's ??_G; cand.txt.ok = row, name, constructor row(s)"""
import os,re,subprocess,sys
K=os.environ['KEEP']+'/THIN_3/'; root=sys.argv[1]; WHAT={}; R=[]; H=[]
F={x.rsplit('_',1)[1][:8]:x for x in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True).stdout.split() if x.endswith('.cpp')}
skip=set(open(K+'skip.txt').read().split()) if os.path.exists(K+'skip.txt') else set()
for l in open(K+'cand.txt.ok'):
    q=l.split(); a,s,p=q[:3]
    if a in skip: continue
    d=subprocess.run(['llvm-undname',s],capture_output=True,text=True).stdout.strip().split('\n')[-1]; d=re.sub(r'\b(public|private|protected): |\bvirtual |__thiscall |__fastcall |__cdecl |\b(class|struct|enum) ','',d)
    what="the compiler's own function of the class: it runs the destructor and frees the object when bit 0 of the flags is set" if s.startswith('??_G') else WHAT.get(a,'compiled where the unit uses it, with the bytes of Fable.exe')
    if s.startswith('??_G'): d=d.replace('void * ','',1)
    u='writes the class table and with it this function' if s.startswith('??_G') and '@@UAE' in s else 'uses this function, so its object holds it'; f=F[a]; crlf=b'\r\n' in open(f,'rb').read()
    t="// %s -- %s\n// Leaf: %s\n// Unit: Option S thin row (owner ruling 2026-11-24) of 0x%s, whose file %s; it has no code of its own.\n// Retail: Fable.exe (TLC, VC7.1) @ 0x%s; the callees are named by the unit.\n#include \"../%s\"\n"%(d,what,s,p.upper(),u,a.upper(),F[p][len('rebuild/'):])
    os.makedirs(os.path.dirname(root+'/'+f),exist_ok=True); open(root+'/'+f,'w',newline='').write(t.replace('\n','\r\n') if crlf else t); R.append(a); H.append((a,p))
open(K+'rows.txt','w').write('\n'.join(R)+'\n'); open(K+'homes.txt','w').write(''.join('%s %s\n'%x for x in H)); print(len(R),'rows')
import shutil as _s,os as _o
for _n in _o.listdir(_o.path.dirname(_o.path.abspath(__file__))+'/tests'):
    _a=_n[-17:-9]; _s.copy(_o.path.dirname(_o.path.abspath(__file__))+'/tests/'+_n,'rebuild/tests/%s/%s/%s'%(_a[:2],_a[2:4],_n))
