#!/usr/bin/env python3
"""absfix528.py <gendir> <outdir> <addr...>: for a generated item 3 row whose header class is abstract on the screen config (VC7.1 C2259),
find in the class's own engine header every opt-in macro (`#ifdef X` / `#if defined(X) ...`) that guards a `virtual` declaration, and
write <outdir>/<a>.cpp = the row with those macros defined after its existing #defines (no header edit; existing opt-ins only, R522-1).
A macro whose block has an #else arm is listed (ELSE) but still added: the leaf grade and pk catch a layout change. Prints per row."""
import sys, os, re
R = '/home/user/FableDecomp/rebuild/include/engine/'
g, out = sys.argv[1:3]; os.makedirs(out, exist_ok=True)
for a in sys.argv[3:]:
    src = open(f'{g}/{a}.cpp').read()
    hdr = re.search(r'#include "engine/([^"]+)"\n(?:#pragma[^\n]*\n)?namespace', src).group(1)
    txt = open(R + hdr, errors='replace').read()
    st = []; add = []; els = set()
    for ln in txt.splitlines():
        m = re.match(r'\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)', ln)
        if m:
            k = m.group(1)
            if k in ('ifdef', 'if'): st.append([x for x in re.findall(r'FABLE_RETAIL_\w+', m.group(2)) if not re.search(r'!\s*defined\s*\(\s*' + x, m.group(2))])
            elif k == 'ifndef': st.append([])
            elif k in ('else', 'elif'):
                if st: els.update(st[-1]); st[-1] = []
            elif k == 'endif' and st: st.pop()
            continue
        if re.search(r'\bvirtual\b', ln) and st and st[-1]:
            for x in st[-1][:1]:
                if x not in add: add.append(x)
    have = re.findall(r'#define (\S+)', src); add = [x for x in add if x not in have and not x.endswith('_H')]
    if add:
        last = list(re.finditer(r'^#define \S+\n', src, re.M))[-1]
        open(f'{out}/{a}.cpp', 'w').write(src[:last.end()] + ''.join(f'#define {x}\n' for x in add) + src[last.end():])
    print(a, hdr, 'add=' + (','.join(add) or '-'), ('ELSE=' + ','.join(sorted(els & set(add)))) if els & set(add) else '')
