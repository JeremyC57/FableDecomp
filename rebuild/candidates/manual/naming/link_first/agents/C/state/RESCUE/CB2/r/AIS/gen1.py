# gen1.py KIT ROW.. : constructor rows of the AI state groups on the shared headers: comment head of the landed row + switches of the class and of its bases + the landed definition
import json,pickle,re,sys,subprocess,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_cb2_h/'; L=S+'lanes/CB2/'; A=L+'r/AIS/'
J=json.load(open(A+'need.json')); R=pickle.load(open(A+'cover.pkl','rb'))
F={f[-12:-4]:f for f in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True,cwd=W).stdout.split()}
exec(open(A+'over.py').read())   # DEF[class] = extra / replaced switches, SKIP, INC[class] = extra includes before the class header
def chain(c):
    o=[]
    while c in J: o.append(c); c=J[c]['base']; c='CAIStateGroup_WorkBase' if c.startswith('CAIStateGroup_WorkBase<') else c
    return o
def defs(c):
    d=['CAISTATEGROUPBASE','CAISTATEGROUPBASE_MEMBERS']
    for x in reversed(chain(c)):
        s=SET[x] if x in SET else [m[13:] for m in (R[x][2] if R.get(x) else [])]
        d+=[m for m in s if m not in DROP]+DEF.get(x,[])
    return list(dict.fromkeys(d))
def gen(kit,a):
    t=open(W+F[a],errors='replace').read(); ln=t.split('\n'); hd=ln[:next(i for i,x in enumerate(ln) if x.strip() and not x.startswith('//') and not x.startswith('#pragma optimize'))]
    m=re.search(r'^(CAIStateGroup\w*)::\1\(\)',t,re.M) or re.search(r'^(CAIStateGroup\w*)::~?\1\(\)',t,re.M); assert m,(a,'definition')
    c=m.group(1); body=t[m.start():].rstrip()+'\n'; k=J[c]
    body=re.sub(r'\n    : CAIStateGroupBase\(\)\n',"\n",body) if k['base'].startswith('CAIStateGroup_WorkBase') else body
    leaf='??0%s@@QAE@XZ'%c
    if '~' not in m.group(0): hd=[x for x in hd if not x.startswith('// Leaf:')]; hd.insert(1,'// Leaf: '+leaf)
    n=k['slots']; hd.append('// Class (account C, 2026-12-26): the shared headers in place of the local class; the class table has retail\'s whole list.')
    o='\n'.join(hd)+'\n'+''.join('#define FABLE_RETAIL_%s\n'%x for x in defs(c))+''.join('#include "%s"\n'%x for x in INC0+INC.get(c,[]))+'#include "engine/%s.h"\n\n'%c+body
    open(L+'r/%s/e/%s.cpp'%(kit,a),'w').write(o); return c
if __name__=='__main__':
    for a in sys.argv[2:]:
        try: print(a,gen(sys.argv[1],a))
        except AssertionError as e: print(a,'NOT',e)
