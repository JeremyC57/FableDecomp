from s8 import *
C=[(k,'i') for k in('constr','itinc','itdec','crnode','insert','iu1','iu2','mfind1')]
M=['STLP_LESS_CCHARSTRING_SIZE_BODY','STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27','CCHARSTRING_FORCEINLINE_LESS']
P28=['STLP_CUISTATE_MAP_OWNERS_PASS28','STLP_TREE_BOUNDS_OUTOFLINE']
for a,m,k in (('p28',M+P28,[]),('p28+C',M+P28,C),('mf',M,[('mfind','n')])):
    print(a); ok,d,l=q2(k,add(m)); show(d)
