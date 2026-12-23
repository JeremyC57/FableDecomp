"""usedchg.py 'NEW{}/out' 'HEAD{}/out' ADDR.. : used differing copies that a row's new object adds or changes against its HEAD object.
The two templates name the saved output of lane_tools/pk_all/one.py for the new text and for HEAD's text ({} = address). Example:
  python3 <S>/sr/usedchg.py 'k68/l1/w/n{}/out' 'k68/l1/w/h{}/out' $(ls k68/thin | cut -c1-8)
STOP = the copy is used (reach=y or leaf=y) and is new, or has another size than at HEAD; LOOK = the same for an unused copy. Equal size is not compared by bytes. Exit 1 on STOP."""
import sys
def rd(p):
    r={}
    for l in open(p):
        if 'NEQ  ' in l and 'EQ_AMBIG' not in l: q=l.split(); r[(q[2],q[-1])]=(q[5],'leaf=y' in l or 'reach=y' in l)
    return r
n=s=k=0
for a in sys.argv[3:]:
    try: N,H=rd(sys.argv[1].format(a)),rd(sys.argv[2].format(a))
    except OSError as e: print(a,'NOT READ',e); s+=1; continue
    n+=1
    for c in sorted(N):
        if N[c]!=H.get(c):
            w=H.get(c); u=N[c][1]; s+=u; k+=not u; print('STOP' if u else 'LOOK',a,'copy of',c[0],'HEAD',f'{w[0]} bytes, used {w[1]}' if w else 'none','now',f'{N[c][0]} bytes, used {u}',c[1][:120])
print(f'usedchg: {n} rows, {s} STOP, {k} LOOK'); sys.exit(1 if s else 0)
