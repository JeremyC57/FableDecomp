import os,re
D=os.environ['L']+'/v12/ui/'
A='#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY\n'
B='#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA\n'
NB='// The template members of this object that Fable.exe keeps out of line are size-shaped there (%s); VC7.1 gives a template member the state at the end of the file.\n#pragma optimize("s", on)\n'
btn='~CCountedPointer<CAction> 0x00429B72, list<CActionParam*> 0x0042A141 and 0x0042AB1C'
def do(a,sw,note,extra=''):
    s=open(D+'src.bak1/%s.cpp'%a,encoding='latin-1').read()
    i=s.index('#define FABLE_RETAIL'); s=s[:i]+sw+extra+s[i:]
    if s[-1]!='\n': s+='\n'
    open(D+'src/%s.cpp'%a,'w',encoding='latin-1',newline='').write(s+NB%note)
do('0054e0b0',A,btn+', 0x0042AB01'); do('0054ded0',A,btn); do('0054e1c0',A,btn)
x='#define FABLE_RETAIL_STLP_LIST\n#define FABLE_RETAIL_CFRONTENDBUTTON_MEMBERS\n'
do('0054e1a0',A,btn,x); do('0054e1b0',A,btn,x)
do('0053e4e0',A,btn+', list<long> 0x0042A168')
for a in ('0054f6e0','00550010','00550020'): do(a,B,'CCountedPointer<CFontBank>::Reset 0x0041947A')
