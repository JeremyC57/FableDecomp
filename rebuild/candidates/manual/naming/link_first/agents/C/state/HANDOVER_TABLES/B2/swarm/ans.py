"""ans.py KIT: the last answer of the build workflow for KIT"""
import json,sys
r=None
for l in open('/root/.claude/projects/-home-user-FableDecomp/46b9a2ab-ba60-59d6-992c-628bb13e9c36/subagents/workflows/wf_d8ef85ec-be6/journal.jsonl'):
    d=json.loads(l)
    if d.get('type')=='result' and d['result'].get('kit')==sys.argv[1]: r=d['result']
if r:
    for k,v in r.items(): print('##',k); print(v if not isinstance(v,list) else '\n'.join(v))
