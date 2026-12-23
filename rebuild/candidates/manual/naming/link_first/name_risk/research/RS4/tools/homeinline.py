"""homeinline.py: the edit 'the row's strong definition becomes the inline one every copy already is' (rule 3, approved shape: inline + scaffolding helper).
 edit(source text, line, parts, demangled) -> (new text, '') or (None, reason). Used by batch.py."""
import re, declare
def sig(u):
    m=re.search(r'__(thiscall|cdecl|stdcall|fastcall) ',u); ret=re.sub(r'^(public|protected|private): ','',u[:m.start()]).replace('virtual ','').replace('static ','').strip()
    d=0; i=m.end(); t=u
    if '::operator()' in t: i=t.index('operator()',i)+10
    while i<len(t):
        c=t[i]
        if t.startswith('operator',i) and not t[i-1].isalnum(): i=t.index('(',i+8) if not t.startswith('operator()',i) else i+10; continue
        if c=='<': d+=1
        elif c=='>': d-=1
        elif c=='(' and d==0: break
        i+=1
    q=t[m.end():i]; d=0; j=i
    while True:
        if t[j]=='(': d+=1
        elif t[j]==')':
            d-=1
            if d==0: break
        j+=1
    return ret,m[1],q,t[i+1:j],t[j+1:].strip()
fix=lambda s: re.sub(r'>(?=>)','> ',s)
def par(x,i):
    """a parameter type with a name put in"""
    if re.search(r'\*\)\(',x): return re.sub(r'\*\)\(','*a%d)('%i,x,count=1)
    return '%s a%d'%(x,i)
def edit(t,line,parts,u,form=0):
    """form 0: address of the function / new / destructor call; 1: for a class that cannot be made or a member that is not public: a base class constructor call,
    an explicit instantiation (which may name private members)"""
    ls=[0]+[m.end() for m in re.finditer('\n',t)]; n=parts[-1][0]; c='::'.join(p[1] for p in parts[:-1]); last=parts[-2][0] if len(parts)>1 else None
    pat=r'operator\s*'+r'\s*'.join(re.escape(x) for x in re.findall(r'\w+|[^\w\s]',n[8:])) if n.startswith('operator') else (r'~\s*'+re.escape(n[1:]) if n[0]=='~' else r'(?<![~\w])'+re.escape(n))
    m=None
    for back in range(0,3):
        m=m or next((m for m in re.compile((re.escape(last)+r'\s*(?:<[^{};()]*>)?\s*::\s*' if last else '')+pat+r'\s*(?:<[^{};()]*>)?\s*\(').finditer(t,ls[max(0,line-1-back)]) if t.count('\n',ls[max(0,line-1)],m.start())<5),None)
    if not m: return None,'definition not found (class function defined in the class?)'
    q=declare.stmt_start(t,m.start()); head=t[q:m.start()]
    if 'inline' in head: return None,'is inline already'
    k=re.match(r'(template\s*<[^{};()]*>\s*)+',head); q+=k.end() if k else 0
    t=t[:q]+'inline '+t[q:]
    ret,cc,qual,args,con=sig(u); A=[] ; d=0; cur=''
    for ch in args:
        if ch in '<(': d+=1
        if ch in '>)': d-=1
        if ch==',' and d==0: A.append(cur.strip()); cur=''
        else: cur+=ch
    if cur.strip() and cur.strip()!='void': A.append(cur.strip())
    static=' static ' in ' '+u.split('__'+cc)[0]
    note='// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.\n'
    if last and n==last:
        P=', '.join(par(x,i) for i,x in enumerate(A)); a_=', '.join('a%d'%i for i in range(len(A)))
        if form: h='#pragma inline_depth(0)\nvoid ReferenceConstructor(%s) { object->%s::%s(%s); }\n#pragma inline_depth()'%(', '.join([c+'* object']+[par(x,i) for i,x in enumerate(A)]),c,last,a_)
        else: h='#pragma inline_depth(0)\nvoid* ReferenceConstructor(%s) { return new %s(%s); }\n#pragma inline_depth()'%(P,c,', '.join('a%d'%i for i in range(len(A))))
    elif n[0]=='~' and form: h='struct __declspec(novtable) ReferenceClass : public %s { ReferenceClass(); ~ReferenceClass(); };\n#pragma inline_depth(0)\nReferenceClass::~ReferenceClass() { }\n#pragma inline_depth()'%c
    elif n[0]=='~': h='#pragma inline_depth(0)\nvoid ReferenceDestructor(%s& object) { object.%s::~%s(); }\n#pragma inline_depth()'%(c,c,last)
    elif ' virtual ' in ' '+u.split('__'+cc)[0]:                         # the address of a virtual member is a jump through the table: call it by its full name
        P=', '.join(['%s%s& object'%('const ' if con.startswith('const') else '',c)]+[par(x,i) for i,x in enumerate(A)]); call='object.%s(%s);'%('::'.join(p[1] for p in parts),', '.join('a%d'%i for i in range(len(A))))
        h='#pragma inline_depth(0)\nvoid ReferenceFunction(%s) { %s }\n#pragma inline_depth()'%(P,call)
        if form: return None,'virtual and not public'
    else:
        fname='::'.join(p[1] for p in parts)
        fp='__fastcall ' if cc=='fastcall' else '__stdcall ' if cc=='stdcall' else ''
        h=('typedef %s (%s%s*FunctionPtr)(%s)%s;\n'+('template <class T, T Function> struct ReferenceFunction { static T Get() { return Function; } };\ntemplate struct ReferenceFunction<FunctionPtr, &%s>;' if form else 'FunctionPtr AddressOfFunction() { return &%s; }'))%(ret,fp,(c+'::') if last and cc=='thiscall' and not static else '',', '.join(A),' const' if con.startswith('const') else '',fname)
    return t.rstrip('\n')+'\n\nnamespace {\n'+note+fix(h)+'\n}\n',''
