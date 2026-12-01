import json,sys,csv
csv.field_size_limit(10**9)
rec=json.load(open(sys.argv[1])); tab=set()
for l in open('/home/user/FableDecomp/rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]:
    q=l.split('\t'); tab.add((q[0],q[1]))
for f in sys.argv[2:]:
    for l in open(f).read().splitlines():
        q=l.split('\t')
        if len(q)<2 or len(q[0])!=8: continue
        t,s=q[0],q[1]; r=rec.get(t,{})
        st='SELF' if r.get('self_leaf')==s else ('TABLE' if (s,t) in tab else 'NOT_BOUND')
        print(f.split('/')[-1], t, s, st, r.get('status',''), sep='\t')
