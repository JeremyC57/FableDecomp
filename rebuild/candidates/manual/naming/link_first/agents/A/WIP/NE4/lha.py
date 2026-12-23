"""lha.py TYPES.txt REGEX: one pass over an llvm-pdbutil types dump; member names (virtual ones with their slot) and data of every class whose name matches"""
import re, sys
want, fl, cur, keep, body, idx = re.compile(sys.argv[2]), {}, None, {}, [], {}
rx = re.compile(r'^ *0x([0-9A-F]+) \| (LF_\w+)')
def close():
    if cur is None: return
    t = ''.join(body); idx[cur] = t
kind = ''
for l in open(sys.argv[1], encoding='latin1'):
    h = rx.match(l)
    if h:
        if kind in ('LF_FIELDLIST', 'LF_CLASS', 'LF_STRUCTURE', 'LF_METHODLIST'): close()
        cur, kind, body = int(h.group(1), 16), h.group(2), [l]
    else: body.append(l)
for k, t in sorted(idx.items()):
    n = re.search(r'LF_(?:CLASS|STRUCTURE) \[size = \d+\] `([^`]*)`', t)
    if not n or 'forward ref' in t or not want.search(n.group(1)): continue
    f = int(re.search(r'field list: (?:0x([0-9A-F]+)|<no type>)', t).group(1) or '0', 16); out = []
    for it in re.split(r'\n\s+- ', idx.get(f, ''))[1:]:
        it = ' '.join(it.split()); m = re.match(r'(LF_\w+) \[name = `([^`]*)`', it); v = re.search(r'vftable offset = (\d+)', it); o = re.search(r'overload list = 0x([0-9A-F]+)', it)
        if not m: out.append(it[:60]); continue
        s = m.group(2)
        if o: s += '{%s}' % ','.join(x if x != '-1' else 'nv' for x in re.findall(r'vftable offset = (-?\d+)', idx.get(int(o.group(1), 16), '')))
        elif m.group(1) == 'LF_ONEMETHOD': s += '[%s]' % (v.group(1) if v else 'nv' if 'virtual' not in it else 'virt')
        elif m.group(1) in ('LF_MEMBER', 'LF_STMEMBER'): s = m.group(1)[3:] + ' ' + s
        out.append(s)
    print('##', n.group(1), hex(k), re.search(r'sizeof \d+', t).group(0)); print('   ', '; '.join(out))
