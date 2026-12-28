"""check.py NN : checks out/BNN.jsonl against in/BNN.list and the tree: every address once, fields, files, old text at its line, every using source covered"""
import json,sys,os,pickle,re
WS='/tmp/claude-0/s/912842151751/scratchpad/tmp1/ws';W=WS.replace('tmp1/ws','wt_coord')+'/';n=sys.argv[1];IT=pickle.load(open(WS+'/items.pkl','rb'));want=open(WS+'/in/B%s.list'%n).read().split();bad=[];seen={}
KIND={'respell','replace-local-class','header-decl','home-rename','data-rename','in-kit','no-change','research-failed'}
TX={}
def lines(f):
    if f not in TX:TX[f]=open(W+f,errors='replace').read().split('\n') if os.path.isfile(W+f) else None
    return TX[f]
for i,l in enumerate(open(WS+'/out/B%s.jsonl'%n),1):
    if not l.strip(): continue
    try:o=json.loads(l)
    except Exception as e: bad.append('line %d: not JSON: %s'%(i,e));continue
    a=o.get('a');e=lambda m:bad.append('%s: %s'%(a,m))
    if a not in want: e('not in this batch');continue
    if a in seen:e('twice')
    seen[a]=o
    for k in ('right','why','conf','kind','edits','hdr','grp','effort'):
        if k not in o:e('field %s is missing'%k)
    if o.get('kind') not in KIND:e('kind '+str(o.get('kind')))
    if o.get('conf') not in('high','medium','low'):e('conf')
    if o.get('kind') in('no-change','in-kit','research-failed'):continue
    if not o.get('right'):e('right is empty')
    if len(o.get('why',''))<15:e('why is too short to be evidence')
    I=IT[a];fs=set()
    for x in o.get('edits',[]):
        f=x.get('f','');fs.add(f);L=lines(f)
        if L is None:e('no such file '+f);continue
        ol=x.get('old','')
        if x.get('l') and ol:
            p=x['l'];seg='\n'.join(L[max(0,p-1):p+ol.count('\n')])
            if ol.strip() not in seg:e('%s:%s does not hold the old text %r'%(f,p,ol[:60]))
        elif not x.get('how'):e('edit without old text needs "how"')
        if not x.get('new') and not x.get('how'):e('edit without new text needs "how"')
    if o.get('right')!=I['home'] and I['home'] and I['home_src'] and I['home_src'] not in fs:e('own name changes but no edit in '+I['home_src'])
    for s,d in I['used'].items():
        if s==o.get('right'):continue
        for k,v in d['loc']:
            own={q for _,q in v}
            if not own&fs and not fs&{f for f,_,_ in k} and not own<=set(o.get('covered',[])): e('no edit for the users %s of %s'%(','.join(sorted(own))[:160],s[:70]))
m=[a for a in want if a not in seen]
if m:bad.append('missing %d: %s'%(len(m),' '.join(m[:12])))
print('B%s: %d of %d addresses, %d problems'%(n,len(seen),len(want),len(bad)));print('\n'.join(bad[:40]));sys.exit(bool(bad))
