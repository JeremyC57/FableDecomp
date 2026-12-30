"""trim.py: leaves out the helpers of the frame that a test does not use (one-line functions and their comments), until nothing more goes"""
import re
HEAD=re.compile(r'^(?:static |extern "C" )(?:[\w\*]+ )*?(?:__cdecl |__fastcall )?[\w\* ]*?\b(\w+)\(')
def trim(s):
    L=s.split('\n');end=next((i for i,l in enumerate(L) if l.startswith('struct Case')),len(L))
    while 1:
        words={}
        for w in re.findall(r'\w+','\n'.join(L)):words[w]=words.get(w,0)+1
        drop=set()
        for i,l in enumerate(L[:end]):
            if not (l.startswith(('static ','extern "C" ')) and l.rstrip().endswith('}') or l.startswith(('static ','extern "C" ')) and re.search(r'\}\s*//.*$',l)):continue
            m=re.match(r'^(?:static |extern "C" )(?:const )?\w+\*{0,2} (?:__cdecl |__fastcall )?(\w+)\(',l)
            if not m:continue
            n=m[1];alias={n,'_'+n};own=len(re.findall(r'\b%s\b'%n,l))
            if n in('malloc','free','Trap','main'):continue
            if words.get(n,0)<=own and not words.get('_'+n,0):drop.add(i)
        if not drop:break
        # a comment that stood for the dropped line alone goes with it
        for i in sorted(drop):
            j=i-1
            if j>=0 and L[j].startswith('//') and j not in drop and (i+1>=len(L) or i+1 in drop or not L[i+1].startswith(('static','extern')) ):drop.add(j)
        L=[l for i,l in enumerate(L) if i not in drop];end=next((i for i,l in enumerate(L) if l.startswith('struct Case')),len(L))
    return re.sub(r'\n{3,}','\n\n','\n'.join(L))
