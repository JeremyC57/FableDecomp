"""allocp2.py FILE...: gives one-parameter local std container templates (vector list deque _Vector_base _List_base) the allocator parameter. Text only; the object decides."""
import re,sys
CN=('vector','list','deque','_Vector_base','_List_base')
def body_end(t,i):
    d=0
    for j in range(i,len(t)):
        if t[j]=='{': d+=1
        elif t[j]=='}':
            d-=1
            if d==0: return j
for p in sys.argv[1:]:
    t=open(p,errors='surrogateescape').read(); n=0
    for C in CN:
        while True:
            m=re.search(r'template\s*<\s*(class|typename)\s+(\w+)\s*>\s*(class|struct)\s+'+C+r'\b(?!\s*;)(?!\s*<)([^;{]*)\{',t)
            if not m: break
            P=m[2]; A='_Alloc' if P.startswith('_') else 'A'
            e=body_end(t,m.end()-1); b=t[m.end():e]
            b=re.sub(r'\b'+C+r'<\s*'+P+r'\s*>',C,b)
            inh=re.sub(r'\b('+'|'.join(CN)+r')<\s*'+P+r'\s*>',lambda x:x[1]+f'<{P}, {A}>',m[4])
            fwd='' if re.search(r'(class|struct)\s+allocator\b',t[:m.start()]) else f'template <class {P}> class allocator;\n'
            t=t[:m.start()]+fwd+f'template <class {P}, class {A} = allocator<{P}> > {m[3]} {C}{inh}{{'+b+t[e:]; n+=1
            # members defined outside
            def out(x):
                return f'template <class {x[1]}, class {A}>'+re.sub(r'\b'+C+r'<\s*'+x[1]+r'\s*>',f'{C}<{x[1]}, {A}>',x[2])+re.sub(r'\b'+C+r'<\s*'+x[1]+r'\s*>',f'{C}<{x[1]}, {A}>',x[3])
            t=re.sub(r'template\s*<\s*class\s+(\w+)\s*>(\s*(?:template\s*<[^>]*>\s*)?(?:(?!template)[^;{}])*?)(\b'+C+r'<\s*\1\s*>::(?:(?!template)[^;{])*)',out,t)
        t=re.sub(r'(template\s*<\s*class\s+(\w+)\s*>\s*(?:class|struct)\s+'+C+r')\s*;',lambda x:'template <class %s> class allocator; template <class %s, class A = allocator<%s> > class %s;'%(x[2],x[2],x[2],C),t) if n==0 else t
    t=re.sub(r'(template\s*<\s*class(?:\s+\w+)?\s*>\s*)struct(\s+allocator\s*)\{',r'\1class\2{ public:',t); t=re.sub(r'(template\s*<\s*class(?:\s+\w+)?\s*>\s*)struct(\s+allocator\s*;)',r'\1class\2',t)
    open(p,'w',errors='surrogateescape').write(t); print(p[-12:-4],n)
