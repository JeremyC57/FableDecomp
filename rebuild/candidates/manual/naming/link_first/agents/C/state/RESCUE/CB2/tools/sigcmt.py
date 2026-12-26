"""sigcmt.py TREE OUT.tsv|- FILE.. : parameter lists in the head comments (title and Callees lines) against the PDB name of the function.
title  : `C::f(types)` in the first four comment lines -> the names of the row's own address
callee : `C::f(types) @ 0xADDR` or `C::f(types) 0xADDR`, also over a line break -> the names of ADDR
Names of an address: self_symbols.tsv + reloc_bindings.tsv of TREE, new_names.tsv lines given by env NEW, only those in a PDB name set. No PDB name or no list of types: not read.
OUT: address, line, kind, text now, right text."""
import sys,re,subprocess,collections,glob,os
S='/tmp/claude-0/s/912842151751/scratchpad/'; T,O,F=sys.argv[1],sys.argv[2],sys.argv[3:]
P=set()
for f in glob.glob(S+'research/pdbnames/*.txt'): P|=set(open(f,encoding='latin-1').read().split('\n'))
N=collections.defaultdict(set)
for l in open(T+'/rebuild/oracles/self_symbols.tsv',encoding='latin-1'):
    q=l.rstrip('\n').split('\t'); N[q[0]].add(q[1]) if len(q)>1 and q[1] in P else 0
for l in open(T+'/rebuild/oracles/reloc_bindings.tsv',encoding='latin-1'):
    q=l.rstrip('\n').split('\t'); N[q[1]].add(q[0]) if len(q)>1 and q[0] in P else 0
for f in os.environ.get('NEW','').split():
    for l in open(f):
        q=l.rstrip('\n').split('\t'); N[q[0]].add(q[1]) if q[1] in P else 0
C={}
def dem(x):
    if x not in C:
        r=subprocess.run(['llvm-undname','--no-calling-convention','--no-access-specifier','--no-return-type','--no-member-type',x],capture_output=True,text=True).stdout.splitlines(); C[x]=r[1] if len(r)>1 else ''
    return C[x]
def split(s):
    o=[];d=0;c=''
    for ch in s:
        d+=ch in '<('; d-=ch in '>)'
        if ch==',' and not d: o.append(c.strip()); c=''
        else: c+=ch
    return o+([c.strip()] if c.strip() else [])
B=r'(?:unsigned |signed )?(?:long|int|char|short|float|double|bool|void|wchar_t|__int64)'
def cl(t): return re.sub(r'\b(class|struct|enum|union) ','',t).strip()
def isty(t): return bool(re.match(r'^(const )?(%s|[A-Z][\w:]*(<.*>)?)( const)?[ *&]*(const)?[ *&]*\w*$'%B,cl(t))) and (re.match(r'^(const )?%s'%B,cl(t)) or re.search(r'[*&<]|^(const )?[CE][A-Z]',cl(t)))
def key(t):
    t=cl(t); m=re.match(r'^((?:const )?(?:%s|[\w:]+(?:<.*>)?)(?: const)?[ *&]*)(\w+)?$'%B,t); t=m[1] if m else t
    r=re.search(r'[ *&]*$',t)[0].replace(' ',''); b=t[:len(t)-len(re.search(r'[ *&]*$',t)[0])]; c=bool(re.match(r'const ',b) or re.search(r' const$',b)); b=re.sub(r'^const | const$','',b)
    if '<' in b: b=re.sub(r'\bconst\b|\w+::','',re.sub(r'std::|,\s*(class )?allocator<.*?> ?(?=>)','',b))
    return (c and bool(r),b.replace(' ','').split('::')[-1] if '<' not in b else b.replace(' ',''),r)
def style(t):
    t=cl(t); m=re.match(r'^(.*?) const( ?[*&].*)$',t); t='const '+m[1]+m[2] if m and '<' not in m[1] else t; return re.sub(r' +([*&])',r'\1',t)
out=[];rd=0
def look(a,fn,args,line,kind,adr):
    global rd
    A=split(re.sub(r'\s+',' ',args)); A=[] if A==['void'] else A
    if not A or not all(isty(x) for x in A): return
    c=[]
    for s in N.get(a,()):
        d=dem(s)
        if '(' not in d: continue
        i=d.index('(') if 'operator()' not in d else d.index('(',d.index('operator()')+10); n=re.sub(r'<.*?>','',d[:i]).split('::'); 
        if [x.strip() for x in n[-len(fn):]]!=fn: continue
        z=d[i+1:d.rindex(')')]; c.append([] if z=='void' else split(z))
    if not c: return
    rd+=1; k=[key(x) for x in A]
    if any([key(x) for x in z]==k for z in c): return
    out.append((adr,line,kind,'::'.join(fn)+'('+args.rstrip()+')','::'.join(fn)+'('+', '.join(style(x) for x in c[0])+')'))
for f in F:
    own=re.search(r'([0-9a-f]{8})\.cpp$',f); own=own and own[1]; t=open(f,encoding='latin-1').read().split('\n'); txt='';pos=[]
    for i,l in enumerate(t):
        if i>60 or not l.startswith('//'): 
            if l.startswith('#') or not l.strip(): continue
            break
        b=re.sub(r'^//\s*','',l)+' '; pos+=[i+1]*len(b); txt+=b
    first=True
    for m in re.finditer(r'\b((?:\w+::)+~?\w+)\(((?:[^()]|\([^()]*\))*)\)( const)?\s*(?:@|at|=|\()?\s*(0x0[0-9A-Fa-f]{7})?',txt):
        fn=m[1].split('::'); ln=pos[m.start()]
        if m[4]: look(m[4][2:].lower(),fn[-2:],m[2],ln,'callee',own)
        elif first and ln<=4 and own: look(own,fn[-2:],m[2],ln,'title',own); first=False
if O!='-':
    with open(O,'w') as h: h.write('address\tline\tkind\ttext now\tright text\n'); h.writelines('\t'.join(map(str,x))+'\n' for x in out)
else:
    for x in out: print(*x,sep=' | ')
print('sigcmt: %d files, %d read, %d wrong'%(len(F),rd,len(out)))
