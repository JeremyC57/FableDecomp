"""tabslots.py TABLE N...: the first N words of a class table in Fable.exe with the own name of the landed row."""
import struct,sys,csv
S='/tmp/claude-0/s/912842151751/scratchpad/'; exe=open(S+'dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',exe,60)[0]; so=pe+24+struct.unpack_from('<H',exe,pe+20)[0]; ns=struct.unpack_from('<H',exe,pe+6)[0]
sec=[struct.unpack_from('<IIII',exe,so+40*i+8) for i in range(ns)]
def rd(a,n):
    for vs,va,rs,ro in sec:
        if va<=a-0x400000<va+rs: return exe[ro+a-0x400000-va:][:n]
nm={}
for l in open('rebuild/oracles/self_symbols.tsv',encoding='utf-8'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: nm[q[0].lower().replace('0x','').zfill(8)]=q[1]
for t in sys.argv[2:]:
    w=struct.unpack('<%dI'%int(sys.argv[1]),rd(int(t,16),4*int(sys.argv[1])))
    print(t,' | '.join('%08x %s'%(x,nm.get('%08x'%x,'-')) for x in w))
