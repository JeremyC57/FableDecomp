from s6 import *
A=['prkv','itinc','crnode','insert','iu1','iu2','mins','mfind1']
m3=add(['STLP_LESS_CCHARSTRING_SIZE_BODY','STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27'])
def show(d): print('\n'.join('    '+x[3:75]+' .. '+x[-66:] for x in d))
B=[(k,'i') for k in A]
ok,d,l=q2(B,src); show(d)
ok,d,l=q2(B,m3); show(d)
ok,d,l=q2(B+[('index','n')],m3); show(d)
