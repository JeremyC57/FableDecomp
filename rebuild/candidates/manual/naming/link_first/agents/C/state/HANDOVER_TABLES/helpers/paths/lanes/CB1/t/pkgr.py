# pkgr.py ROW LEAF [SRC]: compile ROW's unit (or SRC with ROW's flags), pk_all with LEAF
import sys,os; sys.path.insert(0,os.environ['L']+'/t')
from lib import *
a,l=sys.argv[1:3]; s=sys.argv[3] if len(sys.argv)>3 else src(a); o=L+'/obj/%s.new.obj'%a
print(a,cc(s,o,flags(a)),flags(a))
r=subprocess.run(['python3','-I','-B',LT+'/pk_all/pk_all.py',o,a,'--leaf='+l,'--tsv','--nohome=rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True,cwd=W); print(r.stdout,r.stderr[-300:])
