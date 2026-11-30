#!/usr/bin/env python3
"""acc522.py <class> <member> <files...>: per file, the access of <member> declared inside a LOCAL definition of <class> (text scan:
default public for struct, private for class; access labels tracked to the class's closing `};`). 'header' = no local definition."""
import sys, re
k, m = sys.argv[1], sys.argv[2]
for f in sys.argv[3:]:
    t = re.sub(r'//[^\n]*', '', open(f, encoding='utf-8', errors='replace').read())
    res = []
    for mo in re.finditer(r'\b(struct|class)\s+(?:__declspec\(\w+\)\s+)?' + re.escape(k) + r'\b[^;{]*\{', t):
        acc = 'public' if mo.group(1) == 'struct' else 'private'; d = 1; i = mo.end(); seg = ''
        while i < len(t) and d:
            c = t[i]; d += (c == '{') - (c == '}'); seg += c; i += 1
        cur = acc; depth = 0
        for tok in re.finditer(r'\b(public|protected|private)\s*:|\{|\}|\b' + re.escape(m) + r'\s*\(', seg):
            s = tok.group(0)
            if s == '{': depth += 1
            elif s == '}': depth -= 1
            elif depth == 0 and s.rstrip(': ').strip() in ('public', 'protected', 'private'): cur = s.split(':')[0].strip()
            elif depth == 0 and s.startswith(m): res.append(cur)
    print(re.sub(r'.*_([0-9a-f]{8})\.cpp', r'\1', f), ','.join(res) if res else ('header' if not re.search(r'\b(struct|class)\s+(?:__declspec\(\w+\)\s+)?' + re.escape(k) + r'\b[^;{]*\{', t) else 'local-no-decl'), sep='\t')
