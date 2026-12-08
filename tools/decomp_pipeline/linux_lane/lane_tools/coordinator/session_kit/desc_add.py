# usage (repo root): python3 desc_add.py <agent DESCRIPTIVE_NAMES.tsv>  -- appends an agent's descriptive_names lines (header skipped);
# refuses an address that already has a line (one address, one name). Run as a run_template.sh hook, after the land step.
import sys
p='rebuild/oracles/descriptive_names.tsv'; s=open(p).read()
if not s.endswith('\n'): s+='\n'
add=[l for l in open(sys.argv[1]).read().splitlines()[1:] if l.strip()]
have={l.split('\t')[0] for l in s.splitlines()}
for l in add: assert l.split('\t')[0] not in have, l[:20]
open(p,'w').write(s+'\n'.join(add)+'\n'); print('desc added',len(add))
