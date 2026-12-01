import json,re,sys,csv
A='/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/lhp36/post_trk/trk/after.json'
d=json.load(open(A))
pool=[l.rstrip('\n').split('\t') for l in open(sys.argv[1])][1:]
tab=[l.rstrip('\n').split('\t') for l in open('/home/user/FableDecomp/rebuild/oracles/reloc_bindings.tsv')][1:]
out=open(sys.argv[2],'w')
for row in pool:
    b=row[0][2:].lower()
    rec=d.get(b,{})
    out.write('== %s %s self=%s status=%s src=%s\n'%(b,rec.get('catalog'),rec.get('self_leaf'),rec.get('status'),rec.get('source')))
    tg=re.findall(r'0x([0-9A-F]{8}): ',row[2])
    for t in tg:
        r=d[t.lower()]
        out.write('  T %s %s status=%s\n     self=%s\n'%(t.lower(),r.get('catalog'),r.get('status'),r.get('self_leaf')))
        for n in r['names']:
            if n!=r.get('self_leaf'):
                w=[x[2] for x in tab if x[0]==n and x[1]==t.lower()]
                out.write('     alt=%s  witnesses=%s\n'%(n,w))
    w=[x for x in tab if x[2]==b]
    for x in w: out.write('  TAB %s -> %s\n'%(x[0],x[1]))
