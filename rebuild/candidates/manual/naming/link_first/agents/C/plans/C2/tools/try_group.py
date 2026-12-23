"""try_group.py EDITS.jsonl MAPJSON ROW...: apply the group's edits to copies in tmp/out, compile old and new of the rows, leafeq with the group's map.
MAPJSON: [[row, old self, new self], ...] plus [["-", old, new], ...] for callee names."""
import json,subprocess
from common import *
ed,mj=sys.argv[1:3];rows=sys.argv[3:]
M=json.load(open(mj));open(ME+'/tmp/t1/g.map','w').write('old\tnew\n'+''.join('%s\t%s\n'%(m[1],m[2]) for m in M))
new={m[0]:m[2] for m in M}
if subprocess.run(['python3','tools/apply_edits.py',W,ed,'--out',ME+'/tmp/out']).returncode:sys.exit(1)
I=src_index()
for r in rows:
    f=ME+'/tmp/out/'+os.path.basename(I[r]);print('==',os.path.basename(f));sys.stdout.flush()
    subprocess.run(['nice','-n','10','python3','tools/trial.py',r,f,ME+'/tmp/t1/g.map']+(['--leaf',new[r]] if r in new else []))
