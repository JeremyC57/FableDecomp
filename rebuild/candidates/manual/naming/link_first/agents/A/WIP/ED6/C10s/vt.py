"""wrong variants of the row's sources: each must be noticed by the test"""
import os
V={'00c9c620':[('x[14] = r0;\n    x[15] = r1;','x[14] = r1;\n    x[15] = r0;'),('x[10] = MULT_NORM((r0 - r1) * cPI2_8);','x[10] = MULT_NORM((r0 + r1) * cPI2_8);'),('x[6] = r1;\n    x[7] = r0;','x[6] = r0;\n    x[7] = r1;'),('x[1] = MULT_NORM(r1 * cPI1_8 - r0 * cPI3_8);','x[1] = MULT_NORM(r1 * cPI1_8 + r0 * cPI3_8);')],
 '00c93e30':[('P_LEVEL_0)*.1f)','P_LEVEL_0)*.1)'),('choice=max(choice,0);','choice=max(choice,1);'),('choice=min(choice,P_LEVELS-1);','choice=min(choice,P_LEVELS-2);'),('#define P_LEVEL_0 30.\n','#define P_LEVEL_0 31.\n'),('#define P_LEVEL_0 30.\n','#define P_LEVEL_0 29.\n'),('seed[seedptr]<lin)','seed[seedptr]>lin)'),('float lin=amp+curve[i];','float lin=amp-curve[i];')]}
V['00c9c870']=V['00c9c620']
L=[]
for a,E in V.items():
    s=open('w/T10/s10/%s.cpp'%a,newline='',encoding='latin1').read().replace('\r\n','\n')
    for i,(x,y) in enumerate(E):
        n=s.count(x); d='w/T10/v%d'%i; os.makedirs(d,exist_ok=True)
        if n!=1: print(a,i,'count',n,x[:40]); continue
        open(d+'/%s.cpp'%a,'w',encoding='latin1').write(s.replace(x,y)); L.append((i,a))
open('w/T10/vt.lst','w').write(''.join('%d %s\n'%x for x in sorted(L)))
