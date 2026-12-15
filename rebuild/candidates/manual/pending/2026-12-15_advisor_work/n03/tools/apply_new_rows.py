#!/usr/bin/env python3
# apply_new_rows.py NEW_ROWS.tsv : add the catalog entry, manifest line (when the manifest lacks the row) and oracle line of each new row
# (run from the repo root, after the files are copied). The shape of pending/2026-12-14_csoundevent_slots/apply_new_rows.py, plus
# CompilerFlags (`/O2 /Oy /W3` + the row's extra `// Flags:`, as verify_and_land.py writes it) and Compiler lines. The catalog keeps its
# CRLF line ends and BOM (read and written with newline=''). Boundary starts come from BOUNDS.tsv (c32book.py bounds), relabels from
# MANIFEST_RELABEL.tsv (relabel_tab.py). Idempotent: an address already present is skipped.
import sys, csv, re
rows = list(csv.DictReader(open(sys.argv[1]), delimiter='\t', quoting=csv.QUOTE_NONE))
def rd(p): return open(p, encoding='utf-8', newline='').read()
def wr(p, s): open(p, 'w', encoding='utf-8', newline='').write(s)
BC = 'rebuild/build_candidates.ps1'; s = rd(BC); n = 0
assert '\r\n' in s, 'catalog is not CRLF in this checkout'
end = "    }\r\n)\r\n\r\n$requestedAddresses = @("
assert s.count(end) == 1, 'catalog tail not found'
add = ''
for r in rows:
    if "Address = '%s'" % r['address'] in s: continue
    fl = ("        CompilerFlags = '/O2 /Oy /W3 %s'\r\n" % r['flags']) if r['flags'] else ''
    co = ("        Compiler = '%s'\r\n" % r['compiler']) if r['compiler'] else ''
    add += ("    [pscustomobject]@{\r\n        Address = '%s'\r\n        Module = '%s'\r\n        Source = '%s'\r\n        TestSource = '%s'\r\n"
            "%s%s        PassPattern = '%s'\r\n    }\r\n") % (r['address'], r['module'], r['source'], r['test'], fl, co, r['pass']); n += 1
wr(BC, s.replace(end, "    }\r\n" + add + ")\r\n\r\n$requestedAddresses = @("))
def append(p, key, line):
    t = rd(p)
    if re.search(r'(?m)^%s\t' % key, t): return 0
    wr(p, (t if t.endswith('\n') else t + '\n') + line + '\n'); return 1
m = o = 0
for r in rows:
    if r['manifest'] == 'add':   # the batch_template.sh form of a new manifest line
        m += append('rebuild/manifest/functions.tsv', r['address'], '\t'.join([r['address'], r['module'] + '::' + r['name'], r['module'], 'unknown', 'undefined', '0', '', '0', '', '', 'discovered', 'function_partition'] + [''] * 7))
    o += append('rebuild/oracles/auto-re-candidates.tsv', r['address'], '\t'.join([r['address'], r['module'] + '::' + r['name'], r['length'], r['bytes']]))
print('catalog', n, 'manifest', m, 'oracle', o)
