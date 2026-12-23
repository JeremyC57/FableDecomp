import sys,struct,re
exe,W=sys.argv[1],sys.argv[2]; T={int(x,16) for x in sys.argv[3:]}
d=open(exe,'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
for i in range(n):
    vs,va,rs,rp=struct.unpack_from('<4I',d,o+40*i+8)
    if va==0x1000: base=0x400000+va; t=d[rp:rp+rs]
rows=sorted(int(l.split('\t')[0],16) for l in open(W+'/rebuild/manifest/functions.tsv',encoding='utf-8',errors='replace') if re.match('[0-9a-f]{8}\t',l))
nm={int(l.split('\t')[0],16):l.split('\t')[2]+'::'+l.split('\t')[1] for l in open(W+'/rebuild/manifest/functions.tsv',encoding='utf-8',errors='replace') if re.match('[0-9a-f]{8}\t',l)}
import bisect
for m in re.finditer(b'[\xe8\xe9]',t):
    i=m.start()
    if i+5>len(t): break
    a=base+i+5+struct.unpack_from('<i',t,i+1)[0]
    if a in T:
        f=rows[bisect.bisect(rows,base+i)-1]; print('%08x'%a,'from %08x in %08x %s'%(base+i,f,nm[f][:90]))
