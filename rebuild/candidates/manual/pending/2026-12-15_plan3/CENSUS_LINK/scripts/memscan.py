import sys,re
pid=sys.argv[1]; n=0; out=open(sys.argv[2],'wb')
for l in open('/proc/%s/maps'%pid):
    p=l.split()
    if 'r' not in p[1]: continue
    if len(p)>5 and p[5].startswith('/') : continue
    a,b=[int(x,16) for x in p[0].split('-')]
    try:
        with open('/proc/%s/mem'%pid,'rb') as f:
            f.seek(a); d=f.read(b-a)
    except Exception as e: continue
    for m in re.finditer(rb'[^\r\n\x00]{0,300}LNK2005[^\r\n\x00]{0,600}',d):
        out.write(m.group(0)+b'\n'); n+=1
print(n)
