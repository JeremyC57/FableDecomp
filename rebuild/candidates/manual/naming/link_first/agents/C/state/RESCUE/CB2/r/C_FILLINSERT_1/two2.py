import os,subprocess
S=os.environ['S'];V=os.environ['L']+'/r/C_FILLINSERT_1/v/'
D=lambda x:''.join('#define FABLE_RETAIL_%s\n'%y for y in x.split())
A='PASS22_CPSCLIGHT_DATABASE_SERIALISE STLP_RANDOM_ACCESS_COPY_BACKWARD STLP_COPY_BACKWARD_NOINLINE STLP_FILL_NOINLINE STLP_UNINITIALIZED_FILL_N_DECL_ONLY STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26 STLP_UNINIT_FILL_N_FORCEINLINE'
B=A+' STLP_VECTOR_RESIZE_OUTOFLINE STLP_VECTOR_OVERFLOW_OUTOFLINE STLP_VECTOR_C'
for a in '00a91640 00b21e90'.split():
    t=open(V+a+'_h.cpp',encoding='latin-1').read(); i=t.index('\n#')+1
    for n,x in (('p',A),('q',B)): open(V+a+'_%s.cpp'%n,'w',encoding='latin-1').write(t[:i]+D(x)+t[i:])
