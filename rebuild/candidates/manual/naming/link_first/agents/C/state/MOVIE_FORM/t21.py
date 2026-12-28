import sys,os,collections,re; sys.path.insert(0,os.environ['S']+'/tmp1/mv'); from v import *
M='CScriptGameResourceObjectMovieBase'; want={'00ce15e0':954,'00df4be0':531,'00d732f0':789,'00e292c0':791,'00d29db0':963,'00d2a180':1592,'00d22880':1711}
R=sys.argv[1:]; J=[]
SW=['FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE','FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY','FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY','FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY']
for row in R:
    p=S+'/tmp1/mv/p/%s.cpp'%row; t=open(p,encoding='latin-1').read(); inc=[S+'/tmp1/mv/p/inc']
    i=t.index('#define ')
    for k,sw in (('m',SW[:1]),('m4',SW)):
        ad=''.join('#define %s\n'%x for x in sw if '#define %s\n'%x not in t)
        a=t[:i]+'#pragma optimize("g", on)\n#define FABLE_RETAIL_SCOPED_MOVIE_PASS33\n#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR\n'+ad+t[i:]
        s=re.sub(r'\bspeech_movie\b(?!\.movie)','speech.movie',re.sub(r'(?m)^(\s*)%s speech_movie;'%M,r'\1struct SpeechMovie { %s movie; } speech;'%M,a))
        for vol in (8,9): J.append(('t21/%s_%s_%d'%(row,k,vol),s,['/Og-','/d2vol%d'%vol],inc))
for n,r in allrun(J,3):
    if isinstance(r,str): print(n,r[:200]); continue
    row=n[4:12]; o=S+'/tmp1/mv/o/'+n+'/x.obj'; g=lambda p:[v for k,v in r.items() if k.startswith(p)]
    leaf=re.search(r'(?m)^// Leaf: (\S+)',open(S+'/tmp1/mv/p/%s.cpp'%row,encoding='latin-1').read())[1]; b=[k for k in r if k.startswith(leaf)]
    print(n[4:],r[b[0]],'want',want.get(row),short(o,b[0]),'M%s G%s'%(g('??1'+M),g('??_G'+M)),'R',g('??1?$CCountedPointer@V'+M))
