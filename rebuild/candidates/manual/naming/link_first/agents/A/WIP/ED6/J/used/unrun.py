"""unrun.py : for every copy that is still open (verd.py): the blocks that no emulator run reached, each with the test before the jump that leads there and its code -> stdout; stand-in rows marked"""
import sys,os,csv,re,json,collections; sys.path.insert(0,os.environ['KEEP']+'/used'); sys.argv=sys.argv[:1]; from show import *
J=os.environ['KEEP']+'/used/'; R=list(csv.DictReader(open('w/J/SIEVE_ALL.tsv',encoding='latin1'),delimiter='\t',quoting=csv.QUOTE_NONE)); E={}; SI=json.load(open('w/J/standin_rows.json'))
for f in('w/J/EMU_A.0','w/J/EMU_A.1'):
    for l in open(f,encoding='latin1'): q=l.rstrip('\n').split('\t'); E[q[0],q[2]]=q
H=set()
for l in open(J+'HAND.tsv',encoding='latin1'): q=l.split('\t'); H.add((q[0],q[1]))
todo={}
for r in R:
    k=(r['home'],r['group']); e=E.get(k)
    if (r['home'],r['row']) in H or (r['home'],'*') in H or (e and e[3]=='same+'): continue
    todo.setdefault(k,(r,e))
def sig(L,bl):
    A=[t for t in L]; pos={t[0]:i for i,t in enumerate(A)}; o=[]
    for b in bl:
        i=pos.get(b); 
        if i is None: o.append('?%x'%b); continue
        g=[j for j,t in enumerate(A) if t[1][0]=='j' and t[2].strip()=='+%x'%b]
        if i and A[i-1][1][0]=='j' and A[i-1][1]!='jmp': g.append(i-1)
        x=' // '.join(' ; '.join((m+' '+s).replace('dword ptr ','') for _,m,s in A[max(0,j-3):j+1]) for j in g[:2])
        o.append('   [%s]  ==> %s'%(x[:230],' ; '.join((m+' '+s).replace('dword ptr ','') for _,m,s in A[i:i+5])[:210]))
    return o
S_=collections.OrderedDict()
for (h,g),(r,e) in sorted(todo.items()):
    t=e[7] if e else ''; fb=re.search(r'Fable.exe blocks not run: ([0-9a-f ]+)',t); cb=re.search(r'copy blocks not run: ([0-9a-f ]+)',t); P=lambda m:[int(x,16) for x in m[1].split()] if m else []
    try: o=Ob(L7+'w/used/obj/%s.obj'%r['row']); f=[n for n in o.fn if n in BY.get(h,())]; L=side_obj(o,f[0]) if f else []; X=side_exe(int(h,16))
    except Exception as x: print(h,r['row'],'ERR',x); continue
    a,b=sig(X,P(fb)),sig(L,P(cb)); other=re.sub(r'(Fable.exe|copy) blocks not run: [0-9a-f ]+;?','',t).strip(' ;')
    S_[h,r['row']]=('STAND-IN ' if r['row'] in SI else '')+(e[3] if e else 'not run')+' '+r['function'][:95]+' | '+r['finding'][:150]+(' | inside: '+other if other else ''),a,b
for (h,a),(t,x,y) in S_.items():
    print('==',h,a,t)
    same=[z for z in x if z in y]
    for z in x:
        if z not in same: print(' F',z)
    for z in y:
        if z not in same: print(' C',z)
    for z in same: print(' B',z)
