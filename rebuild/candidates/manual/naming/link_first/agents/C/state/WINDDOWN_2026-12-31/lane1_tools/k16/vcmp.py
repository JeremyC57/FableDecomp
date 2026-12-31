import sys,re
src=open('../k16/reln.py').read().split("for l in open(")[0]; exec(src)
U={}
for l in open('../k16/used.txt'):
    q=l.rstrip('\n').split('\t'); 
    if len(q)>6: U[q[0],q[6]]=(q[1],q[4])
own={q.split('\t')[0]:q.rstrip('\n').split('\t')[1] for q in open('t/so16/NAMES.tsv')}
for l in open('../k16/va/list.tsv'):
    a,n,k=l.split('\t'); k=int(k); 
    try: b=rd('../k16/va/o%d/obj/%s.obj'%(k,a))
    except Exception as e: print(a,n,'NO OBJECT'); continue
    c=rd('t/so16/obj/%s.obj'%a); print('==',a,n)
    for s in sorted(set(b)|set(c)):
        if s not in b: print('   gone',s[:120],len(c[s][0]))
        elif s not in c: print('   new',s[:120],len(b[s][0]))
        elif b[s]!=c[s]: print('   DIFF',s[:120],len(c[s][0]),'->',len(b[s][0]),'relocs',len(c[s][1]),len(b[s][1]),U.get((a,s),''))
