"""used.py SUBSTR OBJ.. : who uses the function holding SUBSTR in each object, followed up to a strong function"""
import os,sys
src=open(os.environ['S']+'/keep/ED6/cmp3.py').read(); A=sys.argv[:]; exec(src[:src.index('\nimport re')])
for p in A[2:]:
    F=funcs(p)
    for k,(s,b,R) in F.items():
        if A[1] not in k: continue
        seen={k}; q=[k]; top=[]
        while q:
            x=q.pop()
            for n,(a,c,T) in F.items():
                if n not in seen and any(r==x for _,r in T): seen.add(n); q.append(n); a==1 and top.append(n[:80])
        print(p[-12:-4],s,len(b),k[:60],[r[:50] for _,r in R],'USED by strong',top if top else None,'| users',len(seen)-1)
