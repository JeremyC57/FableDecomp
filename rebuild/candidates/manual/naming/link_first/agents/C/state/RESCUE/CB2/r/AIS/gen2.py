# gen2.py KIT ROW.. : constructor rows of the AI state groups on the shared headers: comment head of the landed row + switches and includes of the landed Alloc row of the class (its donor) + the landed definition
import json,re,sys,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; W=S+'wt_cb2_h/'; L=S+'lanes/CB2/'; A=L+'r/AIS/'
J=json.load(open(A+'need.json')); D=json.load(open(A+'donor.json'))
F={f[-12:-4]:f for f in subprocess.run(['git','ls-files','rebuild/src/compiled'],capture_output=True,text=True,cwd=W).stdout.split()}
PRE={}; ADD={}; TAIL={}
exec(open(A+'over2.py').read())   # PRE[class] = whole prelude lines in place of the donor's; ADD[class] = more switches (without prefix); TAIL[row] = text after the includes
def parts(a):
    t=open(W+F[a],errors='replace').read(); ln=t.split('\n'); hd=ln[:next(i for i,x in enumerate(ln) if x.strip() and not x.startswith('//') and not x.startswith('#pragma optimize'))]
    m=re.search(r'^(inline )?(CAIStateGroup\w*)::(~?)\2\(\)',t,re.M); return t,hd,m
def prelude(c):
    if c in PRE: p=PRE[c]
    else:
        d=D.get(c); assert d and not d[2],(c,'donor',d and d[0]); p=d[1]
    p=['#'+x for x in p]; i=next((k for k,x in enumerate(p) if x.startswith('#include')),len(p))
    return p[:i]+['#define FABLE_RETAIL_'+x for x in ADD.get(c,[]) if '#define FABLE_RETAIL_'+x not in p]+p[i:]
def gen(kit,a):
    t,hd,m=parts(a); assert m,(a,'definition'); c=m.group(2); inl=bool(m.group(1)); body=TAIL.get(a) or t[m.start():].rstrip()+'\n'; k=J.get(c) or {'base':''}
    if k['base'].startswith('CAIStateGroup_WorkBase'): body=re.sub(r'\n    : CAIStateGroupBase\(\)\s*\n( *),',r'\n    :',body); body=re.sub(r'\n    : CAIStateGroupBase\(\)\n',"\n",body)
    if not m.group(3): hd=[x for x in hd if not x.startswith('// Leaf:')]; hd.insert(1,'// Leaf: ??0%s@@QAE@XZ'%c)
    hd=[x for x in hd if not re.match(r'//\s*(Header debt|Model: local)',x)]
    hd.append("// Class (account C, 2026-12-26): the shared headers in place of the local class; the class table has retail's whole list.")
    open(L+'r/%s/e/%s.cpp'%(kit,a),'w').write('\n'.join(hd)+'\n'+'\n'.join(prelude(c))+'\n\n'+body); return c
if __name__=='__main__':
    for a in sys.argv[2:]:
        try: print(a,gen(sys.argv[1],a))
        except AssertionError as e: print(a,'NOT',e)
