import sys,re
sys.path.insert(0,'/tmp/claude-0/s/998039617953/scratchpad/p8_mc2/tools')
for f in sys.argv[1:]:
    L=open(f).read().split('\n'); b=[]
    for l in L[3:]:
        if l.startswith(('---','+++','@@','-')): continue
        b.append(l[1:])
    out=[]
    for i in range(len(b)-3):
        m=re.match(r'lea e[a-d]x, \[esp \+ (0x[0-9a-f]+)\]',b[i])
        if m and b[i+1].startswith('push') and re.match(r'lea ecx, \[esp \+ 0x1[8c]\]',b[i+2]): out.append(m.group(1))
    print(f,' '.join(out))
