from engine import *
n=0
H={l.split('\t')[0] for l in open(ORD+'APPLY.tsv').read().split('\n')[1:]}
for f in sorted(H):
    if f.endswith('.cpp') and os.path.exists(ORD+'ready/'+f):
        x=Q.rd(ORD+'ready/'+f);b=braces(x);w=Q.wt(f)
        if b and (w is None or braces(w)==0):
            n+=1;d=[l for l in x.split('\n') if re.search(r'namespace \w+(::\w+)? ?\{.*(class|struct) ',l)];print(b,f,d[:2])
print(n)
