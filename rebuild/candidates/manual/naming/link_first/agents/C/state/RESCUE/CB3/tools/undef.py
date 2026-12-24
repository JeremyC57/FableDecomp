# undef.py OLDOBJ NEWOBJ: names that the new object refers to without defining them and the old one does not, and the reverse; functions defined in one only
import sys,os; sys.path[:0]=[os.environ['LT']+'/naming_batch',os.environ['LT']+'/coordinator']
import decl_check as DC
def f(p):
    s,y=DC.read(p); d={x['name'] for x in y.values()} if isinstance(y,dict) else {x['name'] for x in y if x}
    df=set(); K=DC._key(s)
    for k in K: 
        if isinstance(k[2],str): df.add(k[2])
    r={y[j]['name'] for q in K.values() for o,j,t in s[q]['rel']}
    return df,{n for n in r if n[:1] in '?_@'}-df
a,b=f(sys.argv[1]),f(sys.argv[2]); print('new refs',sorted(b[1]-a[1])); print('gone refs',sorted(a[1]-b[1])); print('new defs',sorted(b[0]-a[0])); print('gone defs',sorted(a[0]-b[0]))
