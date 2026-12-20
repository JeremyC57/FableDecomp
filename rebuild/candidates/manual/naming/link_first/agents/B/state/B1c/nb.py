import sys,bisect
rows=[]
for l in open(sys.argv[1]):
    p=l.rstrip('\n').split('\t')
    if p[0]=='address': continue
    try: a=int(p[0],16)
    except: continue
    rows.append((a,p[3],p[1],p[6] if len(p)>6 else ''))
rows.sort(); addrs=[r[0] for r in rows]
n=int(sys.argv[2])
for x in sys.argv[3:]:
    a=int(x,16); i=bisect.bisect_left(addrs,a)
    print('==',x)
    for j in range(max(0,i-n),min(len(rows),i+n+1)):
        r=rows[j]; print(('>> ' if r[0]==a else '   ')+'%08x %-17s %s'%(r[0],r[1],r[2][:230]))
