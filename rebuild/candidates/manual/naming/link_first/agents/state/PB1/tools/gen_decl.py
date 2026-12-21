#!/usr/bin/env python3
"""gen_decl.py (decls_only owner variant of gen_hdrhome.py) ADDR OWNER SYMBOL OUT : HDRHOME candidate row: HEAD row's comment head (Leaf respelt) + the owner's leading
preprocessor block (opt-ins and includes, owner pragmas dropped) + the row's own optimize pragmas after the includes + a home emitter:
explicit instantiation for template symbols, address-of scaffolding helper otherwise. ctor/dtor shapes are refused (exit 3)."""
import sys, glob, re, subprocess, os
def strip_comments(t):
    def rep(m):
        s=m.group(0)
        return ' ' if s.startswith('/') else s
    return re.sub(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'',rep,t,flags=re.S)
def decls_only(text):
    """top-level chunks: keep directives and anything ending in ';' (declarations / type definitions); drop function bodies; recurse namespaces"""
    t=strip_comments(text); out=[]; i=0; n=len(t)
    def chunk(t,i,n):
        res=[]
        while i<n:
            # skip ws
            while i<n and t[i] in ' \t\r\n': i+=1
            if i>=n: break
            if t[i]=='#':
                j=i
                while True:
                    k=t.find('\n',j)
                    if k<0: k=n; break
                    if t[k-1]=='\\' : j=k+1; continue
                    break
                res.append(t[i:k]); i=k+1; continue
            if t[i]=='}': return res,i+1
            # read to ';' at depth 0 or matching '}' of a body
            j=i; dep=0; body=False
            while j<n:
                ch=t[j]
                if ch=='{':
                    if dep==0:
                        head=t[i:j]
                        if re.match(r'\s*(namespace\b[^;{(]*|extern\s+"C"\s*)$',' '+head.replace('"C"','"C"')) or re.match(r'^\s*namespace\b[^;{(]*$',head) or re.match(r'^\s*extern\s*"C"\s*$',text_at(text,t,i,j)):
                            inner,j2=chunk(t,j+1,n)
                            if inner: res.append(head+'{\n'+'\n'.join(inner)+'\n}')
                            i=j2; j=None; break
                    dep+=1
                elif ch=='}':
                    dep-=1
                    if dep==0:
                        # body closed: function definition unless followed by ';' or declarator
                        k=j+1
                        while k<n and t[k] in ' \t\r\n': k+=1
                        head=t[i:t.find('{',i)]
                        is_type=re.match(r'^\s*(template\s*<.*>\s*)?(typedef\s+)?(struct|class|union|enum)\b',head,re.S) and '(' not in re.sub(r'<[^<>]*>','',re.sub(r'__declspec\([^)]*\)','',head)).split(':')[0]
                        if is_type:
                            e=t.find(';',j)
                            res.append(t[i:e+1]); i=e+1; j=None; break
                        if k<n and t[k]==';' and '=' in head:   # initializer
                            res.append(t[i:k+1]); i=k+1; j=None; break
                        if not os.environ.get('TINST_PURE') and (re.match(r'^\s*template\s*<',head) or re.search(r'\b(inline|__inline|__forceinline)\b',head)):
                            res.append(t[i:j+1])   # template / inline definition: emits nothing unless used
                        i=j+1; j=None; break   # function body dropped
                elif ch==';' and dep==0:
                    s=t[i:j+1]
                    if not re.match(r'^\s*template\s+[^<\s]',s): res.append(s)
                    i=j+1; j=None; break
                j+=1
            if j is not None: break
        return res,n
    def text_at(text,t,i,j): return t[i:j]
    res,_=chunk(t,0,n)
    return '\n'.join(res)+'\n'

S='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'; W=S+'/wt_mc1'
a, o, sym, out = sys.argv[1:5]
row = open(glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp' % a)[0]).read().splitlines()
own = open(glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp' % o)[0]).read().splitlines()
dem = subprocess.run(['llvm-undname', sym], capture_output=True, text=True).stdout.splitlines()[1].strip()
if sym.startswith(('??_G', '??_E', '??_D')): print('REFUSE deleting dtor', dem); sys.exit(3)
head = []
for l in row:
    if l.startswith('//'): head.append(l)
    else: break
head = [l for l in head if not re.match(r'//\s*Leaf:', l)]
leafline = '// Leaf: ' + sym
ins = 1 if head else 0
head.insert(ins, leafline)
ownsrc = '\n'.join(own)
pre = [l for l in decls_only(ownsrc).splitlines() if not l.strip().startswith('#pragma')]
prag = [l for l in row if l.startswith('#pragma optimize') or l.startswith('#pragma inline')]
d = re.sub(r'^(public|protected|private): ', '', dem)
d = re.sub(r'\b(static|virtual) ', '', d)
def split_args(s):
    out=[];dep=0;cur=''
    for ch in s:
        if ch in '<(': dep+=1
        if ch in '>)': dep-=1
        if ch==',' and dep==0: out.append(cur.strip()); cur=''
        else: cur+=ch
    if cur.strip() and cur.strip()!='void': out.append(cur.strip())
    return out
if sym.startswith(('??0','??1')):
    mm = re.match(r'(?:virtual )?__thiscall (.*)::(~?[^:(]+)\((.*)\)$', d)
    if not mm: print('NOPARSE', d); sys.exit(4)
    cls, nm, args = mm.groups()
    if '<' in cls:
        if sym.startswith('??1'):
            base = cls.split('<')[0].split('::')[-1]
            emit = ['', '// Explicit instantiation of the shared-header member: emits the pick-any COMDAT retail 0x%s is.' % a.upper(), 'template %s::~%s();' % (cls, base)]
        else:
            base = cls.split('<')[0].split('::')[-1]
            emit = ['', '// Explicit instantiation of the shared-header member: emits the pick-any COMDAT retail 0x%s is.' % a.upper(), 'template %s::%s(%s);' % (cls, base, args)]
    elif sym.startswith('??0'):
        al = split_args(args); ps = ', '.join('%s a%d' % (t, i) for i, t in enumerate(al)); xs = ', '.join('a%d' % i for i in range(len(al)))
        emit = ['', 'namespace {', '// Construction scaffolding (rule 3 home helper): the out-of-line construction makes VC7.1 emit the inline constructor\'s COMDAT',
                '//   in this unit (retail 0x%s is that out-of-line copy); file-local, never called.' % a.upper(),
                '#pragma inline_depth(0)', '%s* ConstructOne(%s)' % (cls, ps), '{', '    return new %s(%s);' % (cls, xs), '}', '#pragma inline_depth()', '}']
    else:
        base = cls.split('::')[-1]
        emit = ['', 'namespace {', '// Destruction scaffolding (rule 3 home helper): the out-of-line destructor call makes VC7.1 emit the inline destructor\'s COMDAT',
                '//   in this unit (retail 0x%s is that out-of-line copy); file-local, never called.' % a.upper(),
                '#pragma inline_depth(0)', 'void DestroyOne(%s* p)' % cls, '{', '    p->%s::~%s();' % (cls, base), '}', '#pragma inline_depth()', '}']
    open(out, 'w').write('\n'.join(head + pre + prag + emit) + '\n')
    print('OK', 'ctordtor', dem); sys.exit(0)
templ = sym.startswith('??$') or '?$' in sym.split('@@')[0] or re.match(r'\?[^@]+@\?\$', sym)
if templ:
    emit = ['', '// Explicit instantiation of the shared-header template body: emits the pick-any COMDAT retail 0x%s is.' % a.upper(),
            'template ' + d + ';']
else:
    m = re.match(r'(.*?) (__thiscall|__cdecl|__fastcall|__stdcall) ((?:[\w<>,:* ]+::)?)(operator\(\)|operator[^(]+|[~\w]+)\((.*)\)( const)?$', d)
    if not m: print('NOPARSE', d); sys.exit(4)
    ret, cc, scope, name, args, cst = m.groups()
    scope = scope[:-2] if scope else ''
    nm = re.sub(r'\W', '', name.replace('operator', 'Operator'))
    if scope and cc == '__thiscall':
        sig = '%s (%s::* Reference%s())(%s)%s' % (ret, scope, nm, args, cst or '')
    else:
        sig = '%s (%s* Reference%s())(%s)' % (ret, cc, nm, args)
    emit = ['', 'namespace {',
            '// Fidelity: scaffolding, not retail: takes the address of the shared header\'s inline %s so this object emits it out of' % (scope + '::' + name if scope else name),
            '// line as a pick-any COMDAT (retail 0x%s is that out-of-line copy). Internal to this TU; never called.' % a.upper(),
            sig, '{', '    return &%s;' % (scope + '::' + name if scope else name), '}', '}']
open(out, 'w').write('\n'.join(head + pre + prag + emit) + '\n')
print('OK', 'templ' if templ else 'addr', dem)
