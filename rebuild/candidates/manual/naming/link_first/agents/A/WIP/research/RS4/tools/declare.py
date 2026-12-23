"""declare.py: the edit 'declare instead of define' for a function that a row's own .cpp defines: takes the body away (in the class: `{...}` -> `;`; out of the
class: the whole definition, or `{...}` -> `;` for a template specialization or a function without a class).
 edit(source text, [(line, kind 'in'|'out', demangled parts)]) -> new text.  Used by batch.py."""
import re
TOK=re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|[{}();:]|\n',re.S)
def scan(t,p):
    """from the function's name at p: (start of what goes, end) of `[: init list] { ... }`; None when it is no definition"""
    d=0; init=None; ob=None; depth=0
    for m in TOK.finditer(t,p):
        c=m[0]
        if ob is None:
            if c=='(' : d+=1
            elif c==')': d-=1
            elif d==0 and c==';': return None
            elif d==0 and c==':' and t[m.start():m.start()+2]!='::' and t[m.start()-1]!=':' and init is None and ')' in t[p:m.start()]: init=m.start()
            elif d==0 and c=='{': ob=m.start(); depth=1
        else:
            if c=='{': depth+=1
            elif c=='}':
                depth-=1
                if depth==0: return (init if init is not None else ob),m.end()
    return None
def stmt_start(t,p):
    """start of the declaration that holds p: after the last ; } { : or preprocessor line before it (comments between stay)"""
    # blank out comments and strings, keep the length
    b=list(t[:p])
    for m in re.finditer(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|^[ \t]*#[^\n]*',t[:p],re.S|re.M):
        x=m[0]; b[m.start():m.end()]=(';' if x.lstrip()[:1]=='#' else ' ')*1+' '*(len(x)-1)
    s=''.join(b); q=max(s.rfind(';'),s.rfind('}'),s.rfind('{'))+1
    while q<p and s[q] in ' \t\r\n': q+=1
    return q
def params(t,p):
    """from the function's name at p: start of its parameter list, its end"""
    d=0
    for m in TOK.finditer(t,p):
        if m[0]=='(':
            if d==0: a=m.start()
            d+=1
        elif m[0]==')':
            d-=1
            if d==0: return a,m.end()
def n_call(parts): return parts[-1][0]=='operator()'
def edit(t,defs,body={},drop=False):
    """defs as above; body {index of the definition: text '(parameters) ... }' that takes the place of parameters and body}"""
    ls=[0]
    for m in re.finditer('\n',t): ls.append(m.end())
    E=[]
    for ix,(line,kind,parts) in enumerate(defs):
        n=parts[-1][0]; c=parts[-2][0] if len(parts)>1 else None
        pat=r'operator\s*'+r'\s*'.join(re.escape(x) for x in re.findall(r'\w+|[^\w\s]',n[8:])) if n.startswith('operator') else (r'~\s*'+re.escape(n[1:]) if n[0]=='~' else r'(?<![~\w])'+re.escape(n))
        if kind=='out' and c: pat=re.escape(c)+r'\s*(?:<[^{};()]*>)?\s*::\s*'+pat
        m=next((m for m in re.compile(pat+r'\s*(?:<[^{};()]*>)?\s*\(').finditer(t,ls[max(0,line-1)]) ),None)
        if not m or t.count('\n',ls[max(0,line-1)],m.start())>4: return None,'name not found at line %d'%line
        r=scan(t,m.start())
        if not r: return None,'no body at line %d'%line
        a,e=r
        if ix in body:
            k=m.end()-1
            if n_call(parts): k=t.index('(',t.index(')',k))            # operator()()
            E.append((k,e,body[ix])); continue
        if kind=='out' and c:
            q=stmt_start(t,m.start()); head=t[q:m.start()]
            if re.match(r'template\s*<\s*>',head) and not drop:                     # explicit specialization: keep it as a declaration
                E.append((a,e,';')); 
                k=re.search(r'\binline\b\s*|__forceinline\s*',head)
                if k: E.append((q+k.start(),q+k.end(),''))
            else: E.append((q,e,'')); 
        else: E.append((a,e,';'))
    for a,e,x in sorted(set(E),reverse=True):
        y=e
        if x==';' :
            m=re.match(r'[ \t]*;',t[e:]); y=e+(m.end() if m else 0)
            a=len(t[:a].rstrip()) if t[:a].rstrip()[-1:]==')' or t[:a].rstrip()[-5:]=='const' else a
        t=t[:a]+x+t[y:]
    return t,''
