# msgfind.py WORD...: messages sent to main (and texts received) in this agent's own transcript that contain a word
import json,sys
p='/root/.claude/projects/-home-user-FableDecomp/c1a1bb13-3212-5ab4-b34e-d5cda336947d/subagents/agent-a3a2bcfd3db5dbfa6.jsonl'
for l in open(p):
    if not any(w in l for w in sys.argv[1:]): continue
    try: m=json.loads(l)['message']['content']
    except Exception: continue
    for c in ([{'type':'text','text':m}] if isinstance(m,str) else m):
        t=c['input'].get('message','') if c.get('type')=='tool_use' and c.get('name')=='SendMessage' else c.get('text','') if c.get('type')=='text' else ''
        if t and len(t)<9000 and any(w in t for w in sys.argv[1:]): print('=====',c['type'],'\n',t)
