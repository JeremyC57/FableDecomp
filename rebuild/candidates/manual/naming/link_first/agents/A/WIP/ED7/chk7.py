"""chk7.py STAGE [ROWS..] : compiles the rows of STAGE/rows into STAGE/on, HEAD's texts into STAGE/oh (kept), and prints per row: own function equal to Fable.exe, references that go elsewhere, functions gone / new / changed against HEAD"""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0]); from lib7 import *
st=sys.argv[1].rstrip('/'); rows=sys.argv[2:] or open(st+'/rows').read().split(); comp(None,[a for a in rows if not os.path.exists(st+'/oh/%s.obj'%a)],st+'/oh'); comp(st,rows,st+'/on'); g=0; TB=None
for a in rows:
    p,h=st+'/on/%s.obj'%a,st+'/oh/%s.obj'%a
    if not os.path.exists(p): print(a,'** NO OBJECT'); continue
    o=own(p,a); ho=own(h,a) if os.path.exists(h) else []
    if not o: print(a,'** NOT EQUAL; HEAD equal:',bool(ho),[(n[:60],len(v[1])) for n,v in funcs(p).items()][:5]); continue
    n,s,l,T=o[0]; b=refs_ok(T); hb=refs_ok(ho[0][3]) if ho else []; print(a,'EQUAL',l,'sel',s,n[:110],'' if not b else '| refs off: %s (HEAD %d)'%(b,len(hb))); g+=1
    if os.path.exists(h):
        go,ne,ch,O,N=diff(h,p)
        for t,L in(('gone',go),('new',ne),('changed',ch)):
            for k in L: print('     ',t,(len(O[k][1]),O[k][0]) if k in O else '-','>',(len(N[k][1]),N[k][0]) if k in N else '-',k[:140])
print('EQUAL',g,'of',len(rows))
