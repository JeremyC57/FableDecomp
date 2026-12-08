# mapsz.py <linkdir> <symbol>: the definer object the link kept for <symbol> and its map span (to the next symbol, incl. padding)
import sys
d,sym=sys.argv[1],sys.argv[2]
L=[l.split() for l in open(d+"/t.map") if l.strip().startswith("0001:") and len(l.split())>=5]
L.sort(key=lambda x:int(x[2],16))
for i,x in enumerate(L):
    if x[1]==sym:
        nxt=int(L[i+1][2],16) if i+1<len(L) else None
        print(f"  kept {sym[:48]}... from {x[-1]}: span {nxt-int(x[2],16) if nxt else '?'} bytes (to the next symbol, incl. padding)")
