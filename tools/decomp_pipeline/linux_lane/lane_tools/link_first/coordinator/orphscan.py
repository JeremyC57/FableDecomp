# orphscan.py prep|report : gate step 3d for every queued kit at once, at HEAD (orphan_check --symbols census of all names the kits retire).
import sys,os,csv,subprocess,json
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; D=S+'/dc/orph'; os.makedirs(D,exist_ok=True)
q=subprocess.run(['python3',S+'/qedit.py','list'],capture_output=True,text=True).stdout.strip().split('\n')[-1].replace('queue: ','').split()+sys.argv[2:]
info={}
for k in q:
    K=f'{S}/codex_review/kits/{k}'
    if not os.path.exists(K+'/RENAMED.tsv'): print('no RENAMED',k); continue
    sy=[l.split('\t')[0] for l in open(K+'/RENAMED.tsv').read().split('\n') if l.startswith('?') or l.startswith('_')]
    rows=set(open(K+'/rows.txt').read().lower().split())
    for f in ('OWNERS.tsv',): rows|={l.split('\t')[0].lower() for l in open(K+'/'+f).read().split('\n') if l[:1] in '01'} if os.path.exists(K+'/'+f) else set()
    new={l.split('\t')[1] for l in open(K+'/SELF_SYMBOLS.tsv').read().split('\n') if l.count('\t')>1}
    info[k]=(sorted(set(sy)-new),sorted(rows))
if sys.argv[1]=='prep':
    a=sorted({s for v in info.values() for s in v[0]}); open(D+'/symbols.txt','w').write('\n'.join(a)+'\n'); print(len(info),'kits',len(a),'symbols'); json.dump(info,open(D+'/info.json','w'))
else:   # report: read the shared orphan cache (newest entry of each row) instead of compiling
    hits={}; want=set(open(D+'/symbols.txt').read().split('\n'))-{''}; C=S+'/orphan_cache'; new={}
    for e in os.scandir(C):
        a=e.name[:8]; m=e.stat().st_mtime
        if a not in new or new[a][0]<m: new[a]=(m,e.path)
    for a,(m,p) in new.items():
        for l in open(p,errors='replace'):
            q=l.rstrip('\n').split('\t')
            if len(q)>1 and q[1] in want: hits.setdefault(q[1],set()).add((a,q[0]))
    print(len(new),'rows read'); import re; HEADA={}
    W=S+'/wt_coord/rebuild/oracles/'
    for l in open(W+'self_symbols.tsv'):
        q=l.split('\t')
        if len(q)>1 and q[1] in want: HEADA.setdefault(q[1],set()).add(('self',q[0].lower()))
    for l in open(W+'reloc_bindings.tsv'):
        q=l.split('\t')
        if q[0] in want: HEADA.setdefault(q[0],set()).add(('bind',re.sub('^0x','',q[1].lower()).zfill(8)))
    order=json.load(open(D+'/info.json')); 
    for k,(sy,rows) in order.items():
        TC=set()
        for l in open(f'{S}/codex_review/kits/{k}/TABLE_CHANGES.tsv').read().split('\n')[1:]:
            q=l.split('\t')
            if q[0]=='delete' : TC|={(x,y) for x in q if x in want for y in [re.sub('^0x','',z.lower()).zfill(8) for z in q if re.fullmatch(r'(0x)?[0-9a-fA-F]{6,8}',z)]}
        for s in sy:
            keep=[h for h in HEADA.get(s,()) if not (h[0]=='self' and h[1] in rows) and not (h[0]=='bind' and (s,h[1]) in TC)]
            if keep: continue
            left=[h for h in hits.get(s,()) if h[0] not in rows]
            if left:
                by=[j for j in order if j!=k and any(h[0] in order[j][1] for h in left)]
                print(k,s[:130],sorted(left)[:6],'also in kit:',by)
