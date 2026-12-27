import sys,struct,collections,csv
d=open(sys.argv[1],'rb').read(); S=sys.argv[2]
pe=struct.unpack_from('<I',d,60)[0];n=struct.unpack_from('<H',d,pe+6)[0];o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
SEC=[struct.unpack_from('<4I',d,o+40*i+8) for i in range(n)]
def off(v):
    for vs,va,rs,rp in SEC:
        if va+0x400000<=v<va+0x400000+rs: return rp+v-va-0x400000
T=collections.OrderedDict()
for l in open('rebuild/manifest/rtti-vtables-full.tsv'):
    p=l.rstrip('\n').split('\t')
    if len(p)<4 or len(p[1])!=8: continue
    try: T.setdefault(p[1],[p[0],{}])[1][int(p[2])]=int(p[3],16)
    except ValueError: pass
F={l.split('\t')[5]:l.split('\t') for l in open(S+'/research/sweep/GROUPS2.tsv')}
c=0
for t,(name,s) in T.items():
    for k in sorted(s):
        a=s[k]; b=struct.pack('<I',a)
        f=off(a)
        prev=d[f-1] if f else 0
        # a function start stands behind padding or a return; a text word is three or four printable characters
        txt=all(32<=x<127 for x in b[:3]) and (b[3]==0)
        start=prev in (0xcc,0x90,0xc3) or d[f-3]==0xc2 or a%16==0
        if txt and not start:
            print(t,name,'slots',max(s)+1,'slot',k,hex(a),repr(b[:3].decode()),'faulty list' if t in F else '','prev',hex(prev)); c+=1
print(len(T),'tables',c,'suspects')
