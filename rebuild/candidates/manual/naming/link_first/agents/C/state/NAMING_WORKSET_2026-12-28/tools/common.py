import json,glob,re,os,collections as C
S='/tmp/claude-0/s/912842151751/scratchpad/';O=S+'tmp1/ws/out/';W=S+'wt_coord/';ORD=O+'order/'
def load():
    R=[]
    for f in sorted(glob.glob(O+'[BS]*.jsonl')):
        for l in open(f):
            if l.strip():
                d=json.loads(l);d['b']=os.path.basename(f)[:-6];R.append(d)
    return R
def save(R):
    g=C.defaultdict(list)
    for d in R:g[d['b']].append(d)
    for b,v in g.items():
        with open(O+b+'.jsonl','w') as f:
            for d in v:
                x={k:q for k,q in d.items() if k!='b'};f.write(json.dumps(x,ensure_ascii=False)+'\n')
HEX=re.compile(r'(?<![0-9A-Za-z])(?:0x)?([0-9a-fA-F]{8})(?![0-9A-Za-z])')
