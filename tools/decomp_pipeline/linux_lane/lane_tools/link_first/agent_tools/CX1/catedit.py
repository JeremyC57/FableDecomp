# catedit.py EDITS.tsv (CX1g): apply CATALOG_EDITS lines (address field old new) to rebuild/build_candidates.ps1 in the cwd, as land_check.sh step 1b does
import re, sys, csv
p = 'rebuild/build_candidates.ps1'; raw = open(p, 'rb').read(); bom = raw[:3] == b'\xef\xbb\xbf'; t = raw.decode('utf-8-sig'); n = 0
for r in csv.DictReader(open(sys.argv[1]), delimiter='\t', quoting=csv.QUOTE_NONE):
    m = re.search(r"\[pscustomobject\]@\{(\r?\n)        Address = '%s'\r?\n" % r['address'].lower(), t); assert m, r['address']
    nl = m.group(1); s = m.start(); e = t.index('    }', m.end()); blk = t[s:e]; f, old, new = r['field'], r['old'], r['new']
    cur = re.search(r"^        %s = '([^']*)'\r?$" % f, blk, re.M)
    if old == '-':
        assert cur is None, (r['address'], f, 'present at HEAD'); i = blk.index('        PassPattern'); blk = blk[:i] + f"        {f} = '{new}'" + nl + blk[i:]
    else:
        assert cur and cur.group(1) == old, (r['address'], f, cur.group(1) if cur else None); blk = blk[:cur.start(1)] + new + blk[cur.end(1):]
    t = t[:s] + blk + t[e:]; n += 1
open(p, 'wb').write(('\ufeff' if bom else '').encode() + t.encode('utf-8')); print('catalog edits', n)
