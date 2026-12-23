"""leaf_edits.py GROUP... : appends to edits/<GROUP>.jsonl the `// Leaf:` line of every row whose own function changes its name, unless the line is a
short name that is still the method's name. Comment only: bytes and line numbers stay."""
import json,csv
from common import *
I=src_index()
for g in sys.argv[1:]:
    p=ME+'/edits/%s.jsonl'%g;E=[json.loads(l) for l in open(p)];E=[e for e in E if not e.get('leaf')];rows={e['row'] for e in E};n=0
    for f in csv.DictReader(open(ME+'/kits/%s.tsv'%g),delimiter='\t'):
        a=f['address'];nw=f['target_spelling']
        if f['side']!='self' or a not in rows:continue
        t=open(I[a],encoding='utf-8',errors='surrogateescape').read();L=re.findall(r'^// Leaf: *([^\n]*)',t,re.M)
        if not L:print(g,a,'no Leaf line');continue
        if len(L)>1:print(g,a,'several Leaf lines');continue
        m=re.match(r'\?(\w+)@',nw);old=L[0].strip()
        if m and old==m.group(1):continue
        if old==nw:continue
        body=[e for e in E if e['row']==a and '// Leaf:' in e.get('old','')]
        if body:E.append({'file':I[a][len(W)+1:],'row':a,'re':r'\A([^\n]*\n)','new':r'\1// Leaf: '+nw.replace('\\','\\\\')+'\n','count':1,'leaf':1});n+=1;continue
        E.append({'file':I[a][len(W)+1:],'row':a,'re':r'^// Leaf: *[^\n]*','new':'// Leaf: '+nw.replace('\\','\\\\'),'count':1,'leaf':1});n+=1
    open(p,'w').write(''.join(json.dumps(e)+'\n' for e in E));print(g,'leaf lines',n)
