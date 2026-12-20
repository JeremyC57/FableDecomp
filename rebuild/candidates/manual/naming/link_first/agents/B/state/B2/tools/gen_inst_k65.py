import sys, re, subprocess
a, sp, out, variant = sys.argv[1:5]
d = subprocess.run(['llvm-undname', sp], capture_output=True, text=True).stdout.strip().splitlines()[-1]
d = re.sub(r'\b(class|struct|union|enum) ', '', d)
while '>>' in d: d = d.replace('>>', '> >')
d = d.replace('__fastcall', 'FABLE_FASTCALL')
ts = sorted(set(re.findall(r'CCountedPointer<(\w+)>', d)))
defs = ['FABLE_RETAIL_GROUP_REMAP_PASS29','FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26','FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL','FABLE_RETAIL_STLP_VECTOR']
if variant in ('cp','cprd'): defs.append('FABLE_RETAIL_CCOUNTEDPOINTER')
if variant == 'cprd': defs.append('FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA')
s = '// Leaf: %s\n' % sp + ''.join('#define %s\n' % x for x in defs)
s += '#include "engine/CCountedPointer.h"\n#include "stlport/fable_containers.h"\n' + ''.join('class %s;\n' % t for t in ts) + '\ntemplate %s;\n' % d
open(out, 'w').write(s)
