import os
exec(open(os.environ['L']+'/r/C_EMPTYSCRIPT_1/hd.py').read().rsplit('\nrep([',1)[0])
def mv(t,c,after):
    a='class CPersonalScript_EmptyScript::%s : public'%c; i=t.index(a); j=t.index('\n};\n',i)+4; s=t[i:j]; t=t[:i]+t[j:]
    i=t.index('class CPersonalScript_EmptyScript::%s : public'%after); j=t.index('\n};\n',i)+4; return t[:j]+s+t[j:]
if __name__=='__main__':
    hu=mv(h2,'CUndeadFellow','CCinemaMan')
    b='#define FABLE_RETAIL_EMPTY_SCRIPT_ALIVE_CTOR_PASS31\n'
    g=f43.replace('inline CScriptThing::~CScriptThing() { }\n','inline CScriptThing::CScriptThing() { }\ninline CScriptThing::~CScriptThing() { }\n')
    kM=next(v for v in [nd(JK('x','M','M',mk(OF['f1'])))])
    big=kM[1]
    rep([('d_87u',f87,hu,F,inc),('d_43u',f43,hu,F,inc),('d_43c',g,h2,F,inc),('d_43h',big,kM[2],F,inc),
     ('d_43nr',big.replace('#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES\n','#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES\n#define FABLE_RETAIL_MEANBANDIT_ORIGINAL_BODY\n'),h2,F,inc)])
