"""rs3_objs.py ROW... : HEAD and new object of the rows of rs3_try.py -> $L/rs3/{h,n}/ROW.obj"""
import os,sys
sys.path.insert(0,os.environ['KEEP']); R=sys.argv[1:]; sys.argv[1:]=[]
import curetable as C
L=os.environ['L']+'/rs3'
for a in R:
    kv=C.ent[a]; r=[C.comptext(C.text(kv),L+'/h/%s.obj'%a,kv),C.comptext(open(L+'/text/%s.cpp'%a,errors='surrogateescape').read(),L+'/n/%s.obj'%a,kv)]
    if r!=[True,True]: print(a,'FAIL')
