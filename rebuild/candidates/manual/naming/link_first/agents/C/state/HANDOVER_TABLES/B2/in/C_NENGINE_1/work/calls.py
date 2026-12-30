import struct,re,glob
S='SCRATCH';X=S+'/lanes/CB3/ne1/'; b=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',b,60)[0]; n=struct.unpack_from('<H',b,pe+6)[0]; o=pe+24+struct.unpack_from('<H',b,pe+20)[0]; secs=[(b[o+40*i:o+40*i+8].strip(b'\0'),)+struct.unpack_from('<IIII',b,o+40*i+8) for i in range(n)]
t=secs[0]; va=0x400000+t[2]; d=b[t[4]:t[4]+t[3]]
want={int(l.split('\t')[0],16):[] for l in open(X+'rawpdb.tsv').read().split('\n')[1:] if l and l.split('\t')[1:4]==['0','0','0']}
i=0
for m in re.finditer(b'[\xe8\xe9]',d):
    p=m.start()
    if p+5<=len(d):
        q=va+p+5+struct.unpack_from('<i',d,p+1)[0]
        if q in want: want[q].append(va+p)
fn=sorted(int(l.split('\t')[0],16) for l in open(S+'/wt_cb3_t/rebuild/manifest/functions.tsv',errors='replace') if re.match('[0-9a-f]{8}\t',l)); import bisect
nm={l.split('\t')[0]:l.split('\t')[1:3] for l in open(S+'/wt_cb3_t/rebuild/manifest/functions.tsv',errors='replace')}
for a,c in want.items():
    f=sorted({'%08x'%fn[bisect.bisect_right(fn,x)-1] for x in c}); print('%08x'%a,[(q,nm[q][0][:40]) for q in f])
