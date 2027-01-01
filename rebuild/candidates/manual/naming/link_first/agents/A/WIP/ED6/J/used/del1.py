"""del1.py k/n OUT : every function of every landed row's object (LK2/lp5) that gives memory back (operator delete, free): name, code hash, what it calls, indirect calls; one line per name+code, with the rows"""
import sys,os; sys.path.insert(0,os.environ['KEEP']+'/used'); from scan import *; import hashlib
k,n=map(int,sys.argv[1].split('/')); D=S+'/lanes/LK2/lp5/obj/'; L=sorted(x for x in os.listdir(D) if x.endswith('.obj'))[k::n]; FR={'??3@YAXPAX@Z','_free','??_V@YAXPAX@Z','??3@YAXPAXI@Z'}; G={}; bad=0
for j,x in enumerate(L):
    b=open(D+x,'rb').read()
    if b'??3@YAXPAX' not in b and b'_free\0' not in b and b'??_V@' not in b: continue
    try: o=Ob(D+x)
    except Exception as e: bad+=1; print(x,e); continue
    for f in o.fn:
        try: d,R,sc,v=o.code(f)
        except Exception: bad+=1; continue
        C=[]
        for p,(nm,w,s2,c),t in R:
            if s2==sc and t==20 and c==3: continue
            if t==20: C.append(nm)
        if not FR&set(C): continue
        m=bytearray(d)
        for p,_,t in R: m[p:p+4]=b'\0\0\0\0'
        ind=len(re.findall(rb'\xff[\x10-\x17\x50-\x57\x90-\x97\xd0-\xd7]',bytes(m))); h=hashlib.sha1(bytes(m)+'|'.join(C).encode()).hexdigest()[:8]
        e=G.setdefault((f,h),[len(d),ind,' '.join(C),[]]); e[3].append(x[:-4]+('*' if LEAF.get(x[:-4])==f else ''))
with open(sys.argv[2],'w') as F:
    for (f,h),(l,i,c,r) in G.items(): F.write('\t'.join((f,h,str(l),str(i),c,' '.join(r)))+'\n')
print('END',len(L),'objects',len(G),'functions',bad,'not read')
