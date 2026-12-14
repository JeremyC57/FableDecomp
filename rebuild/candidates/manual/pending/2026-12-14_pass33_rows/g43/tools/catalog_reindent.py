#!/usr/bin/env python3
"""catalog_reindent.py <CATALOG_REINDENT.txt>: rewrite the listed catalog blocks of rebuild/build_candidates.ps1 in the catalog's
4 / 8 / 4 form, one key per line. A block indented otherwise is merged into the next block by every regex reader (recheck.py, census),
and c32book reads `Address = '..'` followed by a newline. Keys and values are checked unchanged; afterwards every listed address parses."""
import sys, re
p = 'rebuild/build_candidates.ps1'; raw = open(p, 'rb').read(); bom = raw[:3] == b'\xef\xbb\xbf'; L = raw.decode('utf-8-sig').split('\n'); n = 0
want = open(sys.argv[1]).read().split()
for a in want:
    i = [k for k, l in enumerate(L) if re.match(r"^\s+Address = '%s'" % a, l)]; assert len(i) == 1, a; i = i[0]
    o = i - 1; assert L[o].strip() == '[pscustomobject]@{', (a, L[o])
    c = i
    while L[c].strip() not in ('},', '}'): c += 1
    cr = '\r' if L[o].endswith('\r') else ''; body = []
    for k in range(o + 1, c): body += [x.strip() for x in L[k].rstrip('\r').split("'; ")]
    body = [x if x.endswith("'") else x + "'" for x in body]
    blk = ['    [pscustomobject]@{' + cr] + ['        ' + x + cr for x in body] + ['    ' + L[c].rstrip('\r').strip() + cr]
    kv = lambda s: dict(re.findall(r"(\w+) = '([^']*)'", s))
    assert kv('\n'.join(L[o:c + 1])) == kv('\n'.join(blk)), a
    if blk != L[o:c + 1]: n += 1; L[o:c + 1] = blk
open(p, 'wb').write((b'\xef\xbb\xbf' if bom else b'') + '\n'.join(L).encode('utf-8')); print('catalog blocks rewritten', n)
ps = '\n'.join(L); ent = {kv(b).get('Address', '').lower() for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S)}
miss = [a for a in want if a not in ent]; assert not miss, ('still unparsed', miss)
for a in want: assert re.search(r"Address = '%s'\r?\n" % a, ps), ('c32book form', a)
