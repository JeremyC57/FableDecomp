"""headfault.py LANEFOLDER ROW [EXTRA.cpp] : the row's finished test (LANEFOLDER/tests/ROW.cpp) linked with HEAD's object (LANEFOLDER/obj/h/ROW.obj); names that only HEAD's object uses stay open
(/FORCE:UNRESOLVED), EXTRA.cpp may hold stand-ins for them. Output is not buffered, so the lines before a crash are seen. A line of the test that fails here and passes with the new object is the fault."""
import os,sys,re,subprocess
from pathlib import Path
B,r=sys.argv[1].rstrip('/')+'/',sys.argv[2]; ex=sys.argv[3] if len(sys.argv)>3 else None
W=os.environ['W']; sys.path.insert(0,W+'/tools/decomp_pipeline'); os.environ['FABLE_HDR_OVERLAY']=B+'t/rebuild/include'; import verify_and_land as V
env=V.env(); T=Path(B+'hf'); T.mkdir(exist_ok=True); t=open(B+f'tests/{r}.cpp').read(); assert t.count('int main()\n{')==1; t=t.replace('int main()\n{','int main()\n{\n    setvbuf(stdout, 0, _IONBF, 0);')
def cl(n,s):
    p=T/(n+'.cpp'); o=T/(n+'.obj'); p.write_text(s); o.unlink(missing_ok=True); c=V.cl(['/nologo','/c','/Od','/W3',f'/Fo{o}',str(p)],env)
    if not o.exists(): sys.exit('TCC '+(c.stdout+c.stderr)[-900:])
    return str(o)
O=[cl(r,t)]+([cl(r+'_x',open(ex).read())] if ex else [])
for w,d in (('new','n'),('HEAD','h')):
    x=T/f'{r}.{w}.exe'; x.unlink(missing_ok=True); l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/FORCE',f'/out:{x}',B+f'obj/{d}/{r}.obj']+O,V.toolset_env(env))
    u=sorted({q for z in l.stdout.split('\n') if 'unresolved external' in z for q in re.findall(r'\((\?[^\s)]+)\)',z.split(' referenced in ')[0])})
    if not x.exists(): print(w,'NO EXE',l.stdout[-600:]); continue
    q=subprocess.run([V.WINE,str(x)],capture_output=True,text=True,errors='replace',env=env,timeout=90); print('==',r,w,'rc',q.returncode,'| open names',[z[:70] for z in u]); print('\n'.join(a[:260] for a in q.stdout.split('\n')[:14] if a.strip() and 'wine' not in a and not re.match(r'^\t|^[0-9a-f]{8} ',a)))
