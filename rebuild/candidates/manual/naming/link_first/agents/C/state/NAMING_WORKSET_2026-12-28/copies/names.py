"""names.py ROW|FILE .. : what the naming workset wants changed in the source of a row (or in a header)"""
import sys,glob,json,os,re
S='/tmp/claude-0/s/912842151751/scratchpad/';sys.path.insert(0,S+'tmp1/ws')
D=[json.loads(l) for f in sorted(glob.glob(S+'tmp1/ws/out/*.jsonl')) for l in open(f) if l.strip()]
for q in sys.argv[1:]:
    n=0
    for o in D:
        e=[x for x in o.get('edits',[]) if (re.fullmatch('[0-9a-f]{8}',q) and '_%s.'%q in x.get('f','') or q in x.get('f','').split('/')[-1:] or x.get('f','').endswith(q)) and '/tests/' not in x['f']]
        if e or o['a']==q:
            n+=1;print(q,'<-',o['a'],o['kind'],o['conf'],'effort',o.get('effort'),'grp',o.get('grp'),'\n   right:',o['right'],'\n   needs:',o.get('needs'),'hdr:',o.get('hdr'))
            for x in e: print('   ',json.dumps(x)[:900])
    if not n: print(q,'nothing in the naming workset')
