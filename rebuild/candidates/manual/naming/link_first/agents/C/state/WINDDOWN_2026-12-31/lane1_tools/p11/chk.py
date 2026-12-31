"""chk.py STAGE ROWS..|@FILE : the check while writing a text. Compiles the rows of STAGE (rebuild/src/compiled/.., changed headers in rebuild/include/..), compares each object with HEAD's
and reads every call in Fable.exe. One line per row: grade 1 = only names changed (the row keeps its test), 2 = right, but copies changed (a new test is needed), 3 = right, but a NEW local
class with a shared header (the build refuses it), 0 = not done and why (compiler lines, names that are still wrong). Writes the grades into STAGE/grades.tsv. Use NAMES1_T=<own name> for runs side by side."""
from grade import *
import dem
def main(st,rows):
    WT={x:d['right'] for x,d in D.items()}; H=head(rows); N=new(st,rows); R=evaluate(rows,H,N,WT); F=open(st+'/grades.tsv','a'); c=collections.Counter()
    for a in rows:
        if a not in N: print(a,'0 no text in the stage'); continue
        g,w=grade(a,H[a],N[a],R[a],WT)
        if g and newlocal(a,text(st+'/'+src(a))): g,w=3,'new local class with a shared header: '+' '.join(newlocal(a,text(st+'/'+src(a))))
        print(a,g,w[:int(os.environ.get("CHKW","200"))]); c[g]+=1; F.write('%s\t%d\t%s\n'%(a,g,w[:900]))
        if not g:
            if N[a]['secs'] is None: print('   ','\n    '.join(q[-230:] for q in N[a]['err'].split('\n')[:6]))
            else:
                L=[s for t,s in R[a]['left']]+[s for t,o,s in R[a]['other']]; dem.load(L)
                for t,s in R[a]['left']: print('    %s still %s\n             want  %s'%(t,dem.dem(s),dem.dem(WT.get(t,''))))
                for t,o,s in R[a]['other']: print('    %s other %s'%(t,s[:260]))
    print('CHK',dict(c))
if __name__=='__main__':
    r=[]
    for x in sys.argv[2:]: r+=open(x[1:]).read().split() if x[0]=='@' else [x]
    main(sys.argv[1].rstrip('/'),r)
