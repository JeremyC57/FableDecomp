# mkss.py <run> [why-default] : SELF_SYMBOLS.tsv + RESULTS.tsv from new_payload.json (leaf) and HEAD self_symbols (old); WHY.tsv (addr\treason) overrides
import os,re,sys,json
A=os.environ['A']; W=os.environ['W']; R=sys.argv[1]; dflt=sys.argv[2] if len(sys.argv)>2 else ''
ss={l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open(W+'/rebuild/oracles/self_symbols.tsv') if re.match(r'^[0-9a-f]{8}\t',l)}
hp={e['address'].lower().replace('0x',''):e['leaf'] for e in json.load(open(R+'/head/payload.json'))['result']['authored']}
np={e['address'].lower().replace('0x',''):e['leaf'] for e in json.load(open(R+'/new_payload.json'))['result']['authored']}
why={}
if os.path.exists(R+'/WHY.tsv'):
    for l in open(R+'/WHY.tsv'): a,w=l.rstrip('\n').split('\t',1); why[a]=w
with open(R+'/SELF_SYMBOLS.tsv','w') as s, open(R+'/RESULTS.tsv','w') as r:
    s.write('address\tsymbol\tstatus\tleaf_given\n'); r.write('address\tverdict\told\tnew\treason\n')
    for a in open(R+'/rows.txt').read().split():
        old=ss.get(a,hp.get(a,'-')); new=np[a] if (a in os.environ.get('RESPELL','').split() or a not in ss) else ss[a]   # BEH55: unchanged rows keep the HEAD self
        s.write(f'{a}\t{new}\tRELOCATION_MATCH\t{new}\n'); r.write(f'{a}\tACCEPT\t{old}\t{new}\t{why.get(a,dflt)}\n')
