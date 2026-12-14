#!/usr/bin/env python3
# apply_new_rows.py NEW_ROWS.tsv : add the catalog entry, manifest line, oracle line and boundary start of each new row (run from the repo
# root, after the files are copied). Mirrors what landing 9ef4a61a93 added for 0x00C21010. Idempotent: an address already present is skipped.
import sys, csv, re
rows = list(csv.DictReader(open(sys.argv[1]), delimiter='\t'))
def rd(p): return open(p, encoding='utf-8', newline='').read()
def wr(p, s): open(p, 'w', encoding='utf-8', newline='').write(s)
BC = 'rebuild/build_candidates.ps1'; s = rd(BC); n = 0
end = "    }\r\n)\r\n\r\n$requestedAddresses = @("
assert s.count(end) == 1, 'catalog tail not found'
add = ''
for r in rows:
    if "Address = '%s'" % r['address'] in s: continue
    add += ("    [pscustomobject]@{\r\n        Address = '%s'\r\n        Module = '%s'\r\n        Source = '%s'\r\n        TestSource = '%s'\r\n"
            "        PassPattern = '%s'\r\n    }\r\n") % (r['address'], r['module'], r['source'], r['test'], r['pass']); n += 1
wr(BC, s.replace(end, "    }\r\n" + add + ")\r\n\r\n$requestedAddresses = @("))
def append(p, key, line):
    t = rd(p)
    if re.search(r'(?m)^%s\t' % key, t): return 0
    wr(p, (t if t.endswith('\n') else t + '\n') + line + '\n'); return 1
m = o = b = 0
for r in rows:
    m += append('rebuild/manifest/functions.tsv', r['address'], '\t'.join([r['address'], r['name'], r['module'], 'unknown', 'undefined', '0', '', '0', 'yes', 'accepted'] + [''] * 9))
    o += append('rebuild/oracles/auto-re-candidates.tsv', r['address'], '\t'.join([r['address'], r['module'] + '::' + r['name'], r['length'], r['bytes']]))
    b += append('rebuild/manifest/boundary-starts.tsv', r['address'], '\t'.join([r['address'], r['module'], r['name'], r['length'], r['boundary_note']]))
print('catalog', n, 'manifest', m, 'oracle', o, 'boundary', b)
