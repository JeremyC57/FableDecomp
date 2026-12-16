# widen.py ADDR OUT [--alloc] [--iter] : the row's HEAD text with its row-local STLport model widened in place (C5-R1): --iter turns
# _Rb_tree_iterator<V> into STLport 4.6.2's _Rb_tree_iterator<V, _Nonconst_traits<V> >; --alloc gives a 4-parameter _Rb_tree its fifth
# parameter `class _Alloc = allocator<_Value>` (STLport's default). Default: both where applicable.
import sys,re,glob
a,out=sys.argv[1],sys.argv[2]; opts=sys.argv[3:] or ['--iter','--alloc']
f=glob.glob(f'rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp')[0]
t=open(f,encoding='utf-8',newline='').read(); notes=[]
if '--iter' in opts:
    m=re.search(r'template\s*<\s*class\s+(\w+)\s*>\s*struct\s+_Rb_tree_iterator\b',t)
    if m:
        v=m.group(1)
        t=t[:m.start()]+f'template <class {v}> struct _Nonconst_traits {{ }};\ntemplate <class {v}, class _Traits> struct _Rb_tree_iterator'+t[m.end():]
        n0=len(re.findall(r'_Rb_tree_iterator<(\w+)>',t))
        t=re.sub(r'_Rb_tree_iterator<(\w+)>',lambda mm:f'_Rb_tree_iterator<{mm.group(1)}, _Nonconst_traits<{mm.group(1)}> >',t); notes.append(f'iter {v} x{n0}')
if '--alloc' in opts:
    m=re.search(r'template\s*<\s*class\s+(\w+)\s*,\s*class\s+(\w+)\s*,\s*class\s+(\w+)\s*,\s*class\s+(\w+)\s*>\s*class\s+_Rb_tree\s*(?::[^{]*)?\{',t)
    if m:
        K,V,O,C=m.groups()
        hdr=f'template <class {K}, class {V}, class {O}, class {C}, class _Alloc = allocator<{V}> >'
        t=t[:m.start()]+hdr+t[m.start():m.end()][t[m.start():m.end()].index('>')+1:]+t[m.end():]
        # out-of-line definitions: their 4-parameter template headers and _Rb_tree<K, V, O, C> qualifications
        t=re.sub(r'template\s*<\s*class\s+'+K+r'\s*,\s*class\s+'+V+r'\s*,\s*class\s+'+O+r'\s*,\s*class\s+'+C+r'\s*>(?!\s*class\s+_Rb_tree)',
                 f'template <class {K}, class {V}, class {O}, class {C}, class _Alloc>',t)
        n1=len(re.findall(r'_Rb_tree<\s*'+K+r'\s*,\s*'+V+r'\s*,\s*'+O+r'\s*,\s*'+C+r'\s*>',t))
        t=re.sub(r'_Rb_tree<\s*'+K+r'\s*,\s*'+V+r'\s*,\s*'+O+r'\s*,\s*'+C+r'\s*>',f'_Rb_tree<{K}, {V}, {O}, {C}, _Alloc>',t)
        if not re.search(r'class\s+allocator\b',t):
            t=t.replace('namespace std {','namespace std {\ntemplate <class _Tp> class allocator;',1)
        notes.append(f'alloc x{n1}')
open(out,'w',encoding='utf-8',newline='').write(t); print('widened', ', '.join(notes) or 'nothing')
