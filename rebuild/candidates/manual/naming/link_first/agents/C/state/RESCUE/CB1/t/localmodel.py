"""localmodel.py TREE FILE...: types and std helpers a row source writes itself although a shared header has them.
Prints one line per hit; a hit is a question to the reader, not an error."""
import os, re, sys
tree, files = sys.argv[1], sys.argv[2:]
inc = os.path.join(tree, 'rebuild/include'); heads = {}; text = {}
for d, _, fs in os.walk(inc):
    for f in fs:
        if not f.endswith('.h'): continue
        p = os.path.join(d, f); r = os.path.relpath(p, inc); t = open(p, encoding='utf-8', errors='replace').read(); text[r] = t
        for n in re.findall(r'^[ \t]*(?:class|struct)\s+(?:__declspec\(\w+\)\s+)?(\w+)\s*(?::[^;{]*)?\{', t, re.M): heads.setdefault(n, set()).add(r)
hits = 0
for f in files:
    s = re.sub(r'//[^\n]*', '', open(f, encoding='utf-8', errors='replace').read())
    for n in sorted(set(re.findall(r'^[ \t]*(?:class|struct)\s+(?:__declspec\(\w+\)\s+)?(\w+)\s*(?::[^;{]*)?\{', s, re.M))):
        if n in heads: hits += 1; print(os.path.basename(f), 'TYPE', n, ' '.join(sorted(heads[n])[:4]))
    if re.search(r'namespace\s+std\s*\{', s): hits += 1; print(os.path.basename(f), 'STD writes into namespace std')
    if re.search(r'^\s*(?:template\s*<[^>]*>\s*)?[\w:<>&* ]+\boperator\s*(==|!=|<|=)\s*\(', s, re.M): hits += 1; print(os.path.basename(f), 'OPERATOR defines an operator')
print('files', len(files), 'hits', hits)
