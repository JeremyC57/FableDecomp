import sys,re
f=sys.argv[1]; L=open(f).read().splitlines(); out=[]
for l in L:
    if l.startswith('template ') or 'ConstructOne(' in l or 'DestroyOne(' in l or re.match(r'^\S.*\(\w+::\* Reference|^\S.*\(__\w+\* Reference', l):
        for _ in range(3):
            l=re.sub(r'class (\w+(?:<[^()]*?>)?) const &', r'const \1&', l)
        l=l.replace('__thiscall ','').replace('enum ','').replace('class ','').replace('struct ','')
        l=re.sub(r' \*\*', '**', l); l=re.sub(r' \*', '*', l); l=re.sub(r' &', '&', l); l=l.replace('(void)','()')
        while '>>' in l: l=l.replace('>>','> >')
    out.append(l)
open(f,'w').write('\n'.join(out)+'\n')
