"""callers.py: for every home of the input, the landed rows whose retail bytes (Fable.exe) reach it by call/jmp/jcc rel32 or as a dword; plus every dword in the exe's data
that is the home (table slots)."""
from base import *
EXE=S+'/dl/game/Fable The Lost Chapters/Fable.exe'
def run():
    raw=open(EXE,'rb').read(); homes={int(r['landed_row'],16) for r in IN}
    pe=struct.unpack_from('<I',raw,0x3c)[0]; n=struct.unpack_from('<H',raw,pe+6)[0]; oh=struct.unpack_from('<H',raw,pe+20)[0]
    secs=[]
    for i in range(n):
        o=pe+24+oh+40*i; vs,va,rs,rp=struct.unpack_from('<IIII',raw,o+8); secs.append((raw[o:o+8].rstrip(b'\0').decode(),0x400000+va,vs,rp,rs))
    sizes=CP.retail_bytes(W)
    rows=sorted((int(a,16),len(sizes.get(a,b''))) for a in ent)
    import bisect
    st=[r[0] for r in rows]
    def rowof(va):
        i=bisect.bisect_right(st,va)-1
        return '%08x'%st[i] if i>=0 and va<rows[i][0]+max(rows[i][1],1) else ''
    out=collections.defaultdict(lambda: collections.defaultdict(set)); data=collections.defaultdict(list); nor=collections.defaultdict(list)
    name,va,vs,rp,rs=secs[0]; code=raw[rp:rp+rs]
    for m in re.finditer(rb'[\xe8\xe9]|\x0f[\x80-\x8f]',code):
        e=m.end()
        if e+4>len(code): continue
        t=(va+e+4+struct.unpack_from('<i',code,e)[0])&0xffffffff
        if t in homes:
            r=rowof(va+m.start())
            (out['%08x'%t][r].add('%08x'%(va+m.start())) if r else nor['%08x'%t].append('%08x'%(va+m.start())))
    # dwords
    for nm,sva,vs,rp,rs in secs:
        blob=raw[rp:rp+rs]
        for h in homes:
            b=struct.pack('<I',h); i=blob.find(b)
            while i>=0:
                v=sva+i
                if nm=='.text':
                    r=rowof(v); (out['%08x'%h][r].add('%08x'%v) if r else None)
                else: data['%08x'%h].append('%08x'%v)
                i=blob.find(b,i+1)
    return {k:{a:sorted(b) for a,b in v.items()} for k,v in out.items()},dict(data),dict(nor),secs
callers,slots,norow,secs=cached('callers',run)
if __name__=='__main__':
    print(secs); miss=0; tot=0; bad=[]
    for r in IN:
        for u in r['rows_that_use_it'].split():
            tot+=1
            if u not in callers.get(r['landed_row'],{}): miss+=1; bad.append((r['landed_row'],u,r['name_used'][:60]))
    print('uses',tot,'without a retail reference',miss); print(bad[:25])
    print('homes with slots',sum(1 for r in {x['landed_row'] for x in IN} if r in slots),'callsites outside landed rows',sum(map(len,norow.values())))
    cut=[r for r in IN if int(r['callers'])!=len(r['rows_that_use_it'].split())]; print('entries whose row list is cut:',[(r['landed_row'],r['callers'],len(r['rows_that_use_it'].split())) for r in cut])
