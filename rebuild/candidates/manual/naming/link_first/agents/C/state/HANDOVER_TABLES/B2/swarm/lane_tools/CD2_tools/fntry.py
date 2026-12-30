# fntry.py OUTDIR SRCDIR ROW...: compile drafts SRCDIR/<row>.cpp; pk_all first line, wrong or reached copies, symbol of the function that stands at the row
import os,subprocess,sys
T,SD=sys.argv[1:3]; os.makedirs(T,exist_ok=True)
for r in sys.argv[3:]:
    o=f'{T}/{r}.obj'; s=f'{SD}/{r}.cpp'
    if os.path.exists(o): os.remove(o)
    if not os.path.exists(s): print('==',r,'NO DRAFT'); continue
    x=subprocess.run(['python3','-I',os.environ['LT']+'/c32x/fx/cc.py',s,o],capture_output=True,text=True)
    if not os.path.exists(o): print('==',r,'NO OBJECT',x.stdout[-500:]); continue
    y=subprocess.run(['python3','-I','-B',os.environ['LT']+'/pk_all/pk_all.py',o,r,'--leaf=x','--tsv','--nohome=rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True).stdout.splitlines()
    print(r,y[0][:170] if y else '?'); [print('    ',l[:200]) for l in y[1:] if '\tEQ' not in l and l.strip()][:12]
