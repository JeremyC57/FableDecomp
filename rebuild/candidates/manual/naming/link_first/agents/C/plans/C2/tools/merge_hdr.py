"""merge_hdr.py : the rows of group Q that prove take the place of their P6/P8 edits"""
import json
from common import *
ok={}
for l in open(ME+'/tmp/selftest.tsv'):
    x=l.split('\t')
    if x[0]=='Q':ok[x[1]]=x[2].startswith('PROVEN')
q=[json.loads(l) for l in open(ME+'/edits/Q.jsonl')];n=0
for g in('P6','P8'):
    E=[json.loads(l) for l in open(ME+'/edits/%s.jsonl'%g)];r=[]
    for a in dict.fromkeys(e['row'] for e in E):
        if ok.get(a):r+=[e for e in q if e['row']==a];n+=1
        else:r+=[e for e in E if e['row']==a]
    open(ME+'/edits/%s.jsonl'%g,'w').write(''.join(json.dumps(e)+'\n' for e in r))
print('rows on shared headers',n,'left',[a for a in ok if not ok[a]])
