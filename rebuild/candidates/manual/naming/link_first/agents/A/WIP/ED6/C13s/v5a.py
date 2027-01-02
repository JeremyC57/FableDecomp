import os,re
W=os.environ['W']+'/'; P={x[-12:-4]:x for x in open('w/J/cpps.txt').read().split()}
src=lambda a: open(W+P[a],encoding='latin1',newline='').read().replace('\r\n','\n')
s=src('005a4cdd'); h=src('005a30a1'); D=lambda t:[re.match(r'#define (\w+)',l)[1] for l in t.split('\n') if l.startswith('#define')]
new=[d for d in D(h) if d not in D(s)]; print(new)
def put(t,L):
    os.makedirs('w/T13/v/'+t,exist_ok=True); i=s.index('#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA'); open('w/T13/v/%s/005a4cdd.cpp'%t,'w',encoding='latin1',newline='').write(s[:i]+''.join('#define %s\n'%x for x in L)+s[i:])
put('p',['FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE']); put('q',new); put('r',[x for x in new if 'DEF' in x]); put('t',[x for x in new if 'DEF' not in x])
