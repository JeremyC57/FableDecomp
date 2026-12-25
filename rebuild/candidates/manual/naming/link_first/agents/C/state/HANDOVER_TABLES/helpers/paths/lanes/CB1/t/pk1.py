# pk1.py ADDR FILE [flags]: compile FILE as row ADDR, print pk_all of its object
import sys,os; sys.path.insert(0,os.environ['L']+'/t')
from lib import *
a,f=sys.argv[1:3]; o=L+'/obj/pk1.obj'
if os.path.exists(o): os.unlink(o)
r=cc(os.path.relpath(os.path.abspath(f),W),o,flags(a)); 
if not os.path.exists(o): print(r); sys.exit()
r=subprocess.run(['python3','-I','-B',LT+'/pk_all/pk_all.py',o,a,'--leaf=x','--tsv','--nohome=rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True,cwd=W); print(a,os.path.basename(f),r.stdout[:900],r.stderr[-300:])
