# addvt.py ROW.. : the VT switch of each class whose table the row emits with a base function where Fable.exe has the class's own (vt6/now_ROW.txt), before the first #define of the row
import sys,re,os
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_ACTION_3/'; H=R+'inc/engine/'
for a in sys.argv[1:]:
    b=open(R+'vt6/now_%s.txt'%a).read(); C={m for m in re.findall(r' BAD \S+ \S+ want \?\w+@(\w+)@@',b)}|{m for m in re.findall(r'\?\?_7(\w+)@@6B@ retail \w+ slots \d+ BAD',b)}
    p=R+'e/%s.cpp'%a; t=open(p,encoding='latin-1').read(); add=[]
    for c in sorted(C):
        s='FABLE_RETAIL_VT_'+c.upper(); f=H+c+'.h'
        if os.path.exists(f) and s in open(f,encoding='latin-1').read() and not re.search(r'#define %s\b'%s,t): add.append(s)
        elif not os.path.exists(f) or s not in open(f,encoding='latin-1').read(): print(a,'no switch for',c)
    if add:
        i=re.search(r'(?m)^#(define|include)',t).start(); t=t[:i]+''.join('#define %s\n'%s for s in add)+t[i:]; open(p,'w',encoding='latin-1').write(t); print(a,add)
