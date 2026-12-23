"""class_edit.py: rename a class that a row models itself (struct/class NAME ... { }) to its real name, plain or a template instance.
edit(text, NAME, NEW) with NEW like 'CIntelligentPointer<CThing>', 'CIntelligentPointer<const CThing>' or 'CDynamicObjectHeapBase'.
Only code changes, never comments or strings. An instance becomes `template<> class CIntelligentPointer<CThing> : ...`, so layout and code stay.
The object must afterwards be equal but for names (ccrow.compare)."""
import re,sys
TOK=re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|[A-Za-z_]\w*|\s+|.',re.S)
class No(Exception): pass
def body_end(T,i):
    d=0
    while i<len(T):
        if T[i]=='{': d+=1
        elif T[i]=='}':
            d-=1
            if not d: return i
        i+=1
    raise No('no end of the class')
def nx(T,i,s=1):
    i+=s
    while 0<=i<len(T) and (T[i].isspace() or T[i].startswith('//') or T[i].startswith('/*')): i+=s
    return i
def edit(t,name,new,key='class'):
    m=re.match(r'(\w+)(?:<(const )?(\w+)>)?$',new)
    if not m: raise No('new name '+new)
    base,arg=m.group(1),m.group(3)
    T=TOK.findall(t); out=[]; spec=bool(arg)
    if spec and re.search(r'(?<!template )<\s*class\s+\w+\s*>\s*(struct|class)\s+%s\b'%base,t): prim=True
    else: prim=False
    hdr='engine/%s.h'%base in t
    df=[i for i,x in enumerate(T) if x==name and T[nx(T,i,-1)] in('struct','class') and T[nx(T,i)] in(':','{')]
    if len(df)!=1: raise No('%d definitions of %s'%(len(df),name))
    d0=df[0]; ko=nx(T,d0,-1); 
    # where must the class be: file scope?
    dep=0; ns=0
    for i in range(ko):
        if T[i]=='{': dep+=1
        elif T[i]=='}': dep-=1
    if dep and spec: raise No('%s is defined inside a scope'%name)
    if T[nx(T,ko,-1)]=='>' : raise No('%s is itself a template'%name)
    ob=next(i for i in range(d0,len(T)) if T[i]=='{'); ce=body_end(T,ob)
    was=T[ko]
    typedefd=T[nx(T,ko,-1)]=='typedef'
    if typedefd: raise No('typedef')
    first=next(i for i,x in enumerate(T) if x==name)
    full='%s<%s%s>'%(base,m.group(2) or '',arg) if spec else base
    i=0
    while i<len(T):
        x=T[i]
        if i==ko:
            if spec:
                fw=''
                if not re.search(r'\b(class|struct)\s+%s\b'%arg,''.join(T[:ko])): fw='class %s;\n'%arg
                if not prim and not hdr and not getattr(edit,'_have',None): fw+='template<class T> class %s;\n'%base
                out.append(fw+'template<> '+key)
            else: out.append(key)
        elif x==name:
            j=nx(T,i); p=nx(T,i,-1)
            if i==d0: out.append(full)
            elif ob<i<ce: 
                out.append(base if (T[j]=='(' or T[p]=='~') else full+(' ' if T[i+1:i+2]==['>'] else ''))
            elif T[p] in('struct','class') and T[j]==';':       # forward declaration
                if spec:
                    # drop the key already written
                    k=len(out)-1
                    while out[k].isspace(): k-=1
                    out[k]=('' if hdr or prim else 'template<class T> class %s;\n'%base)+('' if re.search(r'\b(class|struct)\s+%s\b'%arg,''.join(T[:i])) else 'class %s;\n'%arg)+'template<> '+key
                out.append(full)
            elif T[p]=='::' or (T[p]=='~'):                                     # NAME::NAME( / NAME::~NAME
                out.append(base)
            elif T[p]==':' and T[nx(T,p,-1)]==':':
                out.append(base)
            else: out.append(full+(' ' if T[i+1:i+2]==['>'] else ''))
        elif i==ob and key=='class' and was=='struct':
            out.append(x+' public:')
        else: out.append(x)
        i+=1
    r=''.join(out)
    if was=='struct' and key=='class':
        # a struct derives publicly by default
        h=re.search(r'((?:template<> )?class %s\s*:\s*)(?!\s*(?:public|private|protected|virtual)\b)'%re.escape(full),r)
        if h: r=r[:h.end()]+'public '+r[h.end():]
    if spec:                                   # one primary template, one forward declaration
        f='template<class T> class %s;\n'%base
        k=r.find(f)
        if k>=0: r=r[:k+len(f)]+r[k+len(f):].replace(f,'')
    return r
