import struct,sys
P="/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/dl/game/Fable The Lost Chapters/Fable.exe"
d=open(P,'rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]
n=struct.unpack_from('<H',d,pe+6)[0]; so=struct.unpack_from('<H',d,pe+20)[0]
secs=[]
for i in range(n):
    o=pe+24+so+i*40
    secs.append((d[o:o+8].rstrip(b'\0').decode(),struct.unpack_from('<I',d,o+12)[0],struct.unpack_from('<I',d,o+8)[0],struct.unpack_from('<I',d,o+20)[0],struct.unpack_from('<I',d,o+16)[0]))
def rd(a,k):
    r=a-0x400000
    for nm,va,vs,raw,rs in secs:
        if va<=r<va+vs: return d[raw+r-va:raw+r-va+k]
def callers(t):
    out=[]
    for nm,va,vs,raw,rs in secs:
        if nm!='.text': continue
        b=d[raw:raw+min(vs,rs)]
        i=b.find(b'\xe8')
        while i!=-1:
            if i+5<=len(b):
                tgt=0x400000+va+i+5+struct.unpack_from('<i',b,i+1)[0]
                if tgt==t: out.append(0x400000+va+i)
            i=b.find(b'\xe8',i+1)
        # also abs refs (vftable / push)
    return out
def absrefs(t):
    out=[]; pat=struct.pack('<I',t)
    for nm,va,vs,raw,rs in secs:
        b=d[raw:raw+min(vs,rs)]; i=b.find(pat)
        while i!=-1:
            out.append((nm,0x400000+va+i)); i=b.find(pat,i+1)
    return out
if __name__=='__main__':
    for a in sys.argv[1:]:
        t=int(a,16); print(a,'calls',[hex(x) for x in callers(t)],'abs',[(n,hex(x)) for n,x in absrefs(t)])
