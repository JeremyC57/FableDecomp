"""xtr.py MARK FILE OUT : the text of a here-document `cat > ...FILE <<'E'` out of my transcript (a call that did not run); writes it to OUT, runs nothing"""
import json,sys,glob
f='/root/.claude/projects/-home-user-FableDecomp/c1a1bb13-3212-5ab4-b34e-d5cda336947d/subagents/agent-a1e671b2c7328614b.jsonl'; mark,name,out=sys.argv[1:4]; key='/'+name+" <<'E'\n"; B=[]
for l in open(f):
    if mark not in l: continue
    c=(json.loads(l).get('message') or {}).get('content')
    for x in c if isinstance(c,list) else []:
        t=x.get('input',{}).get('command','') if isinstance(x,dict) and x.get('type')=='tool_use' else ''
        if key in t: B.append(t.split(key,1)[1].split('\nE\n',1)[0]+'\n')
print(len(B),'found'); B and open(out,'w').write(B[-1])
