"""formsall.py : for README: per row of w/LEFT1 the copies whose bytes change against HEAD's object (same symbol), and the grade"""
import os,sys
S=os.environ['S']; src=open(S+'/keep/ED6/cmp3.py').read(); A=sys.argv[:]; exec(src[:src.index('\nimport re')])
for a in open('w/LEFT1/rows').read().split():
    N=funcs('w/LEFT1/on/obj/%s.obj'%a); O=funcs('w/LEFT1/oh/obj/%s.obj'%a)
    c=[(k,len(O[k][1]),len(N[k][1]),O[k][0],N[k][0]) for k in N if k in O and N[k][1]!=O[k][1] and len(N[k][1])==len(N[k][1])]
    c=[x for x in c if bytes(N[x[0]][1])!=bytes(O[x[0]][1])]; s=[k for k in N if k in O and N[k][0]!=O[k][0]]
    print(a,'same symbol, other bytes:',[(k[:70],x,y) for k,x,y,_,_ in c],'| strength',[(k[:60],O[k][0],N[k][0]) for k in s],'| new',len(set(N)-set(O)),'gone',len(set(O)-set(N)))
