#!/usr/bin/env python3
"""catsandbox506.py <ps1> <addr> <field> <value>: set (or add) one field of one catalog block in a SANDBOX copy of build_candidates.ps1
(never the repo's). Used so a thin row is graded with its owner's flags before the catalog line lands."""
import sys, re
p, a, k, v = sys.argv[1:5]; assert '/home/user/FableDecomp/' not in p
s = open(p, encoding='utf-8-sig').read()
m = re.search(r"(\[pscustomobject\]@\{\n(?:(?!\n    \}).)*?Address = '" + a + r"'.*?)(\n    \})", s, re.S); assert m
blk = m.group(1)
if re.search(r"\n\s+" + k + r" = '[^']*'", blk): nb = re.sub(r"(\n\s+" + k + r" = ')[^']*(')", lambda x: x.group(1) + v + x.group(2), blk)
else: nb = re.sub(r"(\n(\s+)Source = '[^']*')", lambda x: x.group(1) + "\n" + x.group(2) + k + " = '" + v + "'", blk, count=1)
s = s[:m.start(1)] + nb + s[m.end(1):]
open(p, 'w', encoding='utf-8-sig').write(s); print('set', a, k, v)
