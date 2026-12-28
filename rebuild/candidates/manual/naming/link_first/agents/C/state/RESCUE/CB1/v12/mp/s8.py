from s6 import *
m4=add(['STLP_LESS_CCHARSTRING_SIZE_BODY','STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27','CCHARSTRING_FORCEINLINE_LESS'])
def show(d): print('\n'.join('    '+x[3:75]+' .. '+x[-66:] for x in d))
if __name__=='__main__':
    A=['prkv','constr','itinc','itdec','crnode','insert','iu1','iu2','mins','mfind1']; B=[(k,'i') for k in A]
    ok,d,l=q2(B,m4); show(d)
    ok,d,l=q2(B+[('tlb','i'),('mlb','i'),('index','n')],m4); show(d)
    ok,d,l=q2([('mfind','n')]+B,m4); show(d)
    ok,d,l=q2([('mfind','i')]+B,m4)
