import os
V=os.environ['L']+'/r/C_FILLINSERT_1/v/'
D=lambda x:''.join('#define FABLE_RETAIL_%s\n'%y for y in x.split())
for a in '00a91640 00b21e90'.split():
    t=open(V+a+'_h.cpp',encoding='latin-1').read(); i=t.index('\n#')+1
    for n,x in (('r','STLP_VECTOR_FILL_INSERT_DECL_ONLY'),('s','STLP_VECTOR_RESIZE_VALUE_DECL_ONLY'),('t','STLP_VECTOR_FILL_INSERT_DECL_ONLY STLP_VECTOR_RESIZE_VALUE_DECL_ONLY')): open(V+a+'_%s.cpp'%n,'w',encoding='latin-1').write(t[:i]+D(x)+t[i:])
