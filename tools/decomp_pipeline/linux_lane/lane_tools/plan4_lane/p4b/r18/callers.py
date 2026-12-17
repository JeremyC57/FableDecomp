import json,re,sys
S='/tmp/claude-0/s/998039617953/scratchpad'
r=json.load(open(S+'/p4b/r18/rec.json'))
pat=sys.argv[1]
for l in open(S+'/p4b/r17/c6_uc.tsv'):
    f=l.rstrip('\n').split('\t'); a=f[0]
    if not re.search(pat,f[12]): continue
    callers=re.findall(r'\(([0-9a-f]{8})',f[9])
    cs=' '.join('%s:%s'%(c,(r.get(c) or {}).get('status')) for c in callers)
    print(a,(r.get(a) or {}).get('status'),f[11],cs)
