import re
I='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/C_ALLOC_2/src/'
E=dict(encoding='utf-8',errors='surrogateescape',newline=''); ch=[]
import glob
for p in sorted(glob.glob(I+'*.cpp')):
    r=p[-12:-4]; t=o=open(p,**E).read()
    if r in ('004b8c00','004aff80','004b49e0','004ba590','004b9af0','005e4430','00540d70','00540da0'): continue
    # a struct template becomes a class template with public members
    for k in ('allocator','vector','deque','list','map','_Rb_tree'):
        t=re.sub(r'(template <[^;{}]*?> )struct ('+k+r')(\s*(?::\s*[^{;]+)?)\{(?![^\n]*\})',r'\1class \2\3{ public:',t)
        t=re.sub(r'(template <[^;{}]*?> )struct ('+k+r')(\s*(?::\s*[^{;]+)?)\{([^\n{}]*)\}',r'\1class \2\3{ public:\4}',t)
        t=re.sub(r'(template <[^;{}]*?> )struct '+k+r';',r'\1class '+k+';',t)
        t=re.sub(r'(template )struct ((?:std::)?'+k+'<)',r'\1class \2',t)
        # private inheritance default of classes
        t=re.sub(r'(class '+k+r'\s*:\s*)(?!public|virtual|private|protected)(?=\w)',r'\1public ',t)
    t=re.sub(r'(template <class \w+> )class less \{',r'\1struct less {',t); t=re.sub(r'(template <class \w+, class \w+> )class pair \{',r'\1struct pair {',t)
    # drop the forward line when the template is defined above
    m=re.search(r'template <class \w+> class allocator[^;\n]*\{',t); f=t.find('template <class _Tp> class allocator;\n')
    if m and f>m.start(): t=t[:f]+t[f+len('template <class _Tp> class allocator;\n'):]
    # protected members of STLport's vector
    def prot(m):
        return 'protected:\n'+m.group(0)+'\npublic:'
    for fn in ('_M_insert_overflow','_M_allocate_and_copy','_M_clear'):
        def one(m):
            return 'protected:\n'+m.group(0)+'public:\n'
        # declaration line(s) up to ; inside the class (indented)
        t=re.sub(r'(?m)^ {4}(?!template)[^\n;{}=]*\b'+fn+r'\([^;{}]*\)(?: const)?;[^\n]*\n',one,t,count=1) if not re.search(r'protected:\n[^\n]*'+fn,t) else t
    if t!=o: open(p,'w',**E).write(t); ch.append(r)
print(len(ch),*ch)
open('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/a2e.rows','w').write('\n'.join(ch)+'\n')
