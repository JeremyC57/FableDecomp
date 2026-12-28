from engine import *
C=pickle.load(open(BD+'cand1.pkl','rb'))
for f in C:
    if '00bb1760' in f:
        for o,x,*_ in C[f][:1]:
            b=bare(x);print(o,b.count('('),b.count(')'),b.count('{'),b.count('}'),len(x));print(x[-2500:])
