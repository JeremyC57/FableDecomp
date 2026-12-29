"""brief.py ROWS.. : what an agent has to write for a row: the text and, per wrong name, what stands now and what is wanted (demangled); ROWS may be @FILE.
HEADTEXT=1: show HEAD's text, not the prepared one"""
from rel import *
def main(L):
    T=collections.defaultdict(list)
    for x,a,o,w in pickle.load(open(HERE+'todo.pkl','rb')): T[a].append((x,o,w))
    dem.load([o for a in L for _,o,_ in T[a]]+[w for a in L for _,_,w in T[a]])
    for a in L:
        st=HERE+'texts/'+src(a); st=st if os.path.exists(st) else HERE+'t/l1/'+src(a); p=st if os.path.exists(st) and 'HEADTEXT' not in os.environ else W+src(a)
        print('##### ',a,src(a),'(prepared text)' if p==st else '')
        for x,o,w in T[a]: print('  %s %s\n     now  %s\n     want %s\n          %s'%('OWN NAME' if x==a else 'call/data',x,dem.dem(o),dem.dem(w),w))
        print(text(p).strip())
if __name__=='__main__':
    L=[]
    for q in sys.argv[1:]: L+=open(q[1:]).read().split() if q[0]=='@' else [q]
    main(L)
