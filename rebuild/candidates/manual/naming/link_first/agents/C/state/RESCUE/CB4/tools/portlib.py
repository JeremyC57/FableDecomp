import re
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'
def cut(t,h,new=''):
    i=t.index(h); k=t.index('{',i); d=0
    for j in range(k,len(t)):
        d+=(t[j]=='{')-(t[j]=='}')
        if d==0: break
    return t[:i]+new+t[t.index('\n',j)+1:]
class P:
    def __init__(s,o,kit): s.O=L+'r/'+o+'/'; s.D=L+'in/'+kit+'/src/'
    def __call__(s,r,*subs,cuts=()):
        t=open(s.O+r+'.cpp').read()
        for c in cuts: t=cut(t,*c)
        for a,b in subs:
            assert a in t,(r,a); t=t.replace(a,b)
        open(s.D+r+'.cpp','w').write(t)
    def head(s,r): # comment block of the original
        T=open(s.O+r+'.cpp').read().split('\n'); k=0
        while k<len(T) and (T[k].startswith('//') or not T[k].strip()): k+=1
        return '\n'.join(T[:k]).rstrip()+'\n'
    def write(s,r,t): open(s.D+r+'.cpp','w').write(t)
