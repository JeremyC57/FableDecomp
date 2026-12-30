"""reasons.py: logs/tests_unnoticed.tsv, one line a place, from join.py, reach.tsv and the reasons below (written after looking at the instructions)"""
exec(open('join.py').read())
S_='the wrong value or the missing instruction gives the same result';D_='the value is written again before it is read, or never read';N_='no run can come to this instruction, or none comes back from it';C_='not covered: the cases do not tell the difference'
BIT=(None,None)
KIND=(S_,'the presence bit has said that the component is there, so the entry found is the right one and passes both limits')
AT=(S_,'the last argument (whether the place is the end) only decides about the elements behind the place, and there are none')
TREE=(S_,'the wrong place only is a wrong hint: insert_unique with a hint finds the right place or the entry that is there')
BUF=(S_,'the wrong shift asks for twice the room; what goes into it is the same')
SIGN=(S_,'the sign of a length divided by 6, 12 or 20: the length is not negative, so the bits shifted down are 0')
LISTHEAD=(D_,'the head of a list or tree just before its memory is given back')
FILL=(S_,'a filler instruction before a loop; the register gets a new value before it is read')
FIRST=(S_,'the stack word has this value already')
START=(D_,'a start value; what is found or made is written over it before it is read')
R=eval(open('reasons_R.txt').read())
NEV=eval(open('reasons_N.txt').read())
G={(q[0],q[1][1:].split()[0]):q[2] for q in (l.rstrip('\n').split('\t') for l in open('garb.tsv'))}
out=['row\tplace\tinstruction\twhat it means\twhy no test notices it'];bad=[]
for r,at,say,k,full,re_ in J:
    if re_=='never':
        t=NEV.get((r,at)) or ('the arm for an object that was not made or for a call of new without memory; it writes the null pointer' if say.startswith('store') and (k in("ANEW","READ","DEAD","NEVERUSED")) else None)
        q=(N_,t)
    elif r in R and at in R[r]:q=R[r][at]
    elif k=='DEAD':q=(D_,'the stack word is not read again before it gets a new value')
    elif k=='ANEW':q=(D_,'a call that gets the address of the word writes it before it is read')
    elif k=='FLAG':q=(None,None)
    elif k=='ENDOFMAP':q=(S_,'the end of the component map, read only to see that the entry found is not the end; the wrong word is not that entry either')
    elif k=='NULLDEF':q=(S_,'the argument that marks the constructor for the null pointer; it does not read it')
    elif k=='KINDBIT':q=BIT
    else:q=(None,None)
    if say.startswith('store') and re_!='never' and q[0]!=C_:                                           # measured: another value in the same place (garb.tsv)
        g=G[r,at]
        if g=='read':q=(S_,'the place holds this value already; any other value is noticed')
        elif g=='not read' and q[0]!=D_:q=(D_,{'FLAG':'the flag word of temporaries: its bits are set again before they are asked, and any other value there goes unnoticed too'}.get(k,'nothing reads it before the next write; any other value there goes unnoticed too'))
        elif g=='not read':q=(D_,q[1]+'; any other value there goes unnoticed too')
    if not q[1]:bad.append((r,at,say,k,re_));continue
    out.append('\t'.join((r,'+'+at,say,q[1],q[0])))
F=eval(open('reasons_F.txt').read())
for l in open('ctlf.log'):
    m=re.match(r'(\w{8}) float.*not noticed: (\[.*)',l)
    for p in eval(m[2]) if m else ():
        at,say=p[1:].split(' ',1);q=F.get((m[1],at));bad.append((m[1],at,say,'float','')) if not q else out.append('\t'.join((m[1],'+'+at,say,q[1],q[0])))
open('SCRATCH/lanes/CB3/in/C_NCURE_6/logs/tests_unnoticed.tsv','w').write('\n'.join(out)+'\n')
import collections
print(len(out)-1,collections.Counter(l.split('\t')[4] for l in out[1:]));print('NO REASON',bad)
used={(r,a) for r,a,*_ in J};print('unused',[(r,a) for r in R for a in R[r] if (r,a) not in used])
