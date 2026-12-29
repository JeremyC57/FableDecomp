# show.py KIT: writes the newest checker answer of KIT to state/KIT.check.md and prints it; without a checker answer the newest answer
import json,glob,sys,os
S='SCRATCH/swarm/'; K=sys.argv[1]; best=None
for j in sorted(glob.glob('/root/.claude/projects/-home-user-FableDecomp/46b9a2ab-ba60-59d6-992c-628bb13e9c36/subagents/workflows/*/journal.jsonl'),key=os.path.getmtime):
    for l in open(j):
        d=json.loads(l)
        if d['type']=='result' and isinstance(d['result'],dict) and d['result'].get('kit')==K and not str(d['result'].get('checked','')).lower().startswith('taken over'): best=d['result']
if 'verdict' in best:
    x='# Check of %s: %s\n'%(K,best['verdict'])+''.join('\n## %s (must_fix %s)\n%s\nEvidence: %s\n'%(f['row'],f['must_fix'],f['fault'],f['evidence']) for f in best['faults'])+'\n## Checked\n'+best['checked']+'\n'; open(S+'state/%s.check.md'%K,'w').write(x); print(x)
else:
    for k,v in best.items(): print('##',k); print(v if not isinstance(v,list) else '\n - '.join(['']+v))
