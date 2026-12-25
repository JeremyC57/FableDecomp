# textslots.py: tables of GROUPS2.tsv whose counted length runs into UTF-16 text (the word reads as two printable characters and the table's own address after it is referred to by code)
import os,struct,csv
S='/tmp/claude-0/s/912842151751/scratchpad/'
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
secs=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rd(va,l):
    for vs,rva,rs,ro in secs:
        if rva<=va-0x400000<rva+rs: return d[ro+va-0x400000-rva:][:l]
    return b''
seen={}
for l in open(S+'research/sweep/GROUPS2.tsv'):
    f=l.rstrip('\n').split('\t')
    try: va=int(f[5],16); k=int(f[7])
    except: continue
    key=(f[5],k); seen.setdefault(key,[]).append((f[1],f[4],f[6],f[8],f[9]))
for (t,k),v in sorted(seen.items()):
    w=struct.unpack('<%dI'%k,rd(int(t,16),4*k)) if len(rd(int(t,16),4*k))==4*k else ()
    p=[i for i,x in enumerate(w) if (x&0xff80ff80)==0 and 32<=(x&0xff)<127 and (32<=((x>>16)&0xff)<127)]
    if not p: continue
    p=[i for i in p if i]
    if not p: continue
    i=p[0]; end=int(t,16)+4*i
    if d.count(struct.pack('<I',end)):
        print(t,'listed',k,'true',i,rd(end,60).decode('utf-16le','replace').split('\0')[0][:30],v)
