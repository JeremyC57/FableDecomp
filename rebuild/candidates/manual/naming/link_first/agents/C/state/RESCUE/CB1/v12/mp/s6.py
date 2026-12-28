from s5 import *
def D(ks,s=src): 
    r=q2(ks,s); return r
def q2(ks,s):
    b=io.StringIO()
    with contextlib.redirect_stdout(b): t('w',put(ks,s))
    l=b.getvalue().split('\n'); d=[x for x in l if x.startswith('   ?')]
    ok=l[0].count("'EQUAL'")==4
    print('+'.join(k+h for k,h in ks),'OK' if ok else re.findall(r"DIFF at \w+",l[0]) or l[:3],len(d),flush=True)
    return ok,d,l
if __name__=='__main__':
    m=add(['STLP_LESS_CCHARSTRING_SIZE_BODY']); q2([],m)
    m2=add(['STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27']); q2([],m2)
    m3=add(['STLP_LESS_CCHARSTRING_SIZE_BODY','STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27']); q2([],m3)
    A=['prkv','itinc','insert','mfind1','mins','iu1','iu2','crnode']
    B=[(k,'i') for k in A]
    ok,d,l=q2(B,src); print('\n'.join(x[:90]+x[-60:] for x in d))
    ok,d,l=q2(B+[('index','n')],src); print('\n'.join(x[:90]+x[-60:] for x in d))
    ok,d,l=q2(B+[('index','n')],m3); print('\n'.join(x[:90]+x[-60:] for x in d))
