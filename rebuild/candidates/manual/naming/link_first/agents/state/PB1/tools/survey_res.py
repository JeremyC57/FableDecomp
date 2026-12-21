import sys,os
S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; D=S+'/p9_pb1'
for l in open(sys.argv[1]):
    a,o,s=l.rstrip('\n').split('\t')
    p=D+'/try/s_%s/out'%o
    if not os.path.exists(p): print(a,o,'NOOUT'); continue
    t=open(p).read().splitlines(); g=t[0] if t else ''
    hit=[x.split() for x in t if not x.startswith('#') and len(x.split())>7 and x.split()[2]==a]
    hit2=[h for h in hit if s.startswith(h[-1][:150])]
    h=(hit2 or hit or [None])[0]
    print(a,o,g.split()[1] if len(g.split())>1 else '?', ' '.join(h[:3]+h[4:6]) if h else 'NOCOPY', 'symok' if hit2 else '')
