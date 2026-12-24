"""inline_places.py HOME:CALLER,CALLER ... : does retail call HOME from each named place? A place that holds the function inline does not."""
import struct,os,re,bisect,collections,sys
d=open(os.environ['S']+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
secs=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
starts=sorted({int(x,16) for x in re.findall(r"        Address = '([0-9A-Fa-f]{8})'",open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read())})
def own(x):
    i=bisect.bisect_right(starts,x)-1; return starts[i] if i>=0 else 0
W={int(a.split(':')[0],16):[int(x,16) for x in a.split(':')[1].split(',') if x] for a in sys.argv[1:]}
t=[s for s in secs if s[0].startswith(b'.text')][0]; b=d[t[4]:t[4]+t[3]]; base=0x400000+t[2]
C=collections.defaultdict(list)
for i in range(len(b)-5):
    if b[i] in(0xe8,0xe9):
        x=base+i+5+struct.unpack_from('<i',b,i+1)[0]
        if x in W: C[x].append(base+i)
print(len(starts),'rows known')
for h,cs in W.items():
    called={own(x) for x in C[h]}; i=bisect.bisect_right(starts,h)
    print('%08x to next row %d, called by %d functions:'%(h,starts[i]-h,len(called)),' '.join('%08x%s%s'%(c,'' if c in starts else '(NO ROW)',' CALLS IT' if c in called else ' no call') for c in cs))
