# binds.py <addr>...: every spelling bound to each address: self_symbols (S), reloc_bindings (B:<binder>), landed // Leaf: (L:<file>)
import sys,os,re,glob
W=os.environ['W']; O=W+'/rebuild/oracles/'
want=[a.lower().replace('0x','').zfill(8) for a in sys.argv[1:]]
out={a:[] for a in want}
for l in open(O+'self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if q[0].lower() in out: out[q[0].lower()].append('S '+q[1])
for l in open(O+'reloc_bindings.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2 and q[1].lower() in out: out[q[1].lower()].append('B:'+q[2]+' '+q[0])
for a in want:
    for f in glob.glob(W+'/rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a)):
        for l in open(f,errors='replace'):
            m=re.match(r'//\s*Leaf:\s*(\S+)',l)
            if m: out[a].append('L '+m.group(1)+' '+os.path.basename(f)); break
for a in want:
    c={}
    for x in out[a]:
        k=x.split(' ',1); c.setdefault(k[1].split(' ')[0],[]).append(k[0])
    print(a, ' | '.join('%s [%s]'%(s,','.join(v)) for s,v in c.items()))
