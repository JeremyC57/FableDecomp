# mkhome.py COPYROW_SRC OUT LEAF CLASS MEMBER PTRSIG : pick-any home probe = copy row's leading preprocessor prelude + address-taking helper
import sys,re
src,out,leaf,cls,mem,sig=sys.argv[1:7]
pre=[]
for l in open(src).read().split('\n'):
    s=l.strip()
    if s.startswith('//') or s=='' : continue
    if s.startswith('#'): pre.append(l); continue
    break
open(out,'w').write('// probe\n// Leaf: %s\n%s\nnamespace {   // Fidelity: scaffolding, not retail (emits the inline member\'s pick-any COMDAT, as its callers\' copies; never called; r16\'s form)\ntypedef %s;\n%sPtr AddressOf%s() { return &%s::%s; }\n}\n'%(leaf,'\n'.join(pre),sig%(cls,mem+'Ptr'),mem,mem,cls,mem))
