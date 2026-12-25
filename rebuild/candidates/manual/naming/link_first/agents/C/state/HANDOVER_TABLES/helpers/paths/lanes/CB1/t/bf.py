import sys,os; sys.path.insert(0,os.environ['L']+'/t')
from lib import *
print(cc(src('00bf3250'),L+'/obj/bf_new.obj',flags('00bf3250')))
for n,a,l in (('new','00bf3250','??0?$CEngineDynamic3DResource@VCVertexBufferWin32@@$02@@QAE@XZ'),('new','00bf3490','??_G?$CEngineDynamic3DResource@VCVertexBufferWin32@@$02@@UAEPAXI@Z')):
    r=subprocess.run(['python3','-I','-B',LT+'/pk_all/pk_all.py',L+'/obj/bf_%s.obj'%n,a,'--leaf='+l,'--tsv','--nohome=rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True,cwd=W); print(n,a); print(r.stdout[-2500:],r.stderr[-500:])
