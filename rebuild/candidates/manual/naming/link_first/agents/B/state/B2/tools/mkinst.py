#!/usr/bin/env python3
"""mkinst.py BINDER_SRC SPELLING OUT : candidate self source = binder's #define/#include/#pragma lines + one explicit instantiation."""
import sys, re, subprocess
b, sp, out = sys.argv[1:4]
d = subprocess.run(['llvm-undname', sp], capture_output=True, text=True).stdout.strip().splitlines()[-1]
for k in ('public: ', 'private: ', 'protected: ', 'static ', 'virtual ', '__thiscall '): d = d.replace(k, '')
d = re.sub(r'\b(class|struct|union|enum) ', '', d)
while '>>' in d: d = d.replace('>>', '> >')
lines = [l for l in open(b, errors='replace').read().splitlines() if re.match(r'\s*#\s*(define|include|pragma|if|ifdef|ifndef|endif|else|elif|undef)\b', l)]
open(out, 'w').write('\n'.join(lines) + '\ntemplate ' + d + ';\n')
print(d)
