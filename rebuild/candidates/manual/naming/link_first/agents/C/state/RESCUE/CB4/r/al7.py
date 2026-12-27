import re,glob
I='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/in/C_ALLOC_2/src/'
E=dict(encoding='utf-8',errors='surrogateescape',newline=''); d=[]
for p in glob.glob(I+'*.cpp'):
    t=o=open(p,**E).read()
    for k in ('vector','list','_List_base','_Vector_base','deque'):
        if not re.search(r'class _Alloc = allocator<\w+> > (?:class|struct) '+k+r'\b',t): continue
        t=re.sub(r'template ?<(class|typename) (\w+)>(\s+(?:(?:__declspec\(\w+\)|[^;{}()])*?\s)?)'+k+r'<\2>::',
          lambda m:f'template <{m.group(1)} {m.group(2)}, class _Alloc>{m.group(3)}{k}<{m.group(2)}, _Alloc>::',t)
        def hd(m):
            T=m.group(1); return re.sub(r'\b'+k+'<'+T+'>',f'{k}<{T}, _Alloc>',m.group(0))
        t=re.sub(r'template <(?:class|typename) (\w+), class _Alloc>\s[^{;]*?'+k+r'<\1, _Alloc>::[^{;]*',hd,t)
    if t!=o: open(p,'w',**E).write(t); d.append(p[-12:-4])
print(len(d),*d)
