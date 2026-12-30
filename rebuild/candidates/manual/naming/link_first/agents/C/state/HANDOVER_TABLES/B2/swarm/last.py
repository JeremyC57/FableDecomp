# last.py [N]: prints the newest N REAL answers of the preparation workflow in full (LATER answers skipped), then the list
import json,sys
d='/root/.claude/projects/-home-user-FableDecomp/46b9a2ab-ba60-59d6-992c-628bb13e9c36/subagents/workflows/wf_e9928ff6-41a/journal.jsonl'
R=[j['result'] for j in map(json.loads,open(d)) if j.get('type')=='result']
Q=[r for r in R if r and r.get('done')!='LATER' and r.get('checked')!='LATER' and not str(r.get('done','')).startswith('LATER')]
for r in Q[-int(sys.argv[1] if len(sys.argv)>1 else 1):]:
    for k,v in r.items(): print('##',k); print(v if isinstance(v,str) else '\n'.join(map(str,v)) if isinstance(v,list) else v)
print([(r.get('kit'),r.get('state') or r.get('verdict')) for r in Q][-9:],'LATER answers',len(R)-len(Q))
