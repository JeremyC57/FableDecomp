import sys,os
R=sys.argv[1:]; sys.argv=['x','']; sys.path.insert(0,os.environ['L']+'/r/C_ANIMENTRY_1'); import tri
N=os.environ['L']+'/r/C_CONSOLE_1/v/'
for a in R:
    e=''
    if not [f for f in tri.tl.FL if f.endswith('_%s.cpp'%a)]: print(a,'no row'); continue
    open(N+a+'_h.cpp','w',encoding='latin-1').write(tri.src(a)); e=tri.cc(N+a+'_h.cpp',N+a+'_h.obj',a)
    r=tri.cmp('??R?$less@VCCharString@@@std@@QBE_NABVCCharString@@0@Z',N+a+'_h.obj',os.environ['L']+'/r/C_CONSOLE_1/uc_new/009eb220.obj') if not e else e
    print(a,r,flush=True)
    if r=='IDENTICAL': break
