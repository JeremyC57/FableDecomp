#!/usr/bin/env python3
"""anon_hash.py NEW.obj HEAD.obj : the ?A0x hash of the anonymous namespace in the two objects of one row: `<new> <head>` (8 hex digits each), or nothing when at most one of the two has such names.
The hash follows the path a file is compiled at, so land_check.sh's own_head (rebuild/src/compiled/...) and its new object (lv/...) never agree. Step 5 writes HEAD's names with the new object's hash
before it compares the lists, and debt_changed.py asks HEAD's object for its own name. One object is one file and has one hash: more than one ends the run with a message and exit 3.
Read from the names of the symbol table."""
import re, struct, sys
def hashes(path):
    d = open(path, 'rb').read(); _, _, _, symp, nsym, _, _ = struct.unpack_from('<HHIIIHH', d, 0); strt = symp + nsym * 18; r = set(); i = 0
    while i < nsym:
        o = symp + i * 18
        if d[o:o + 4] == b'\0\0\0\0':   # a short name (up to 8 characters) cannot hold the 12 characters of a token
            f = strt + struct.unpack_from('<I', d, o + 4)[0]; r |= set(re.findall(rb'\?A0x([0-9a-f]{8})', d[f:d.index(b'\0', f)]))
        i += 1 + d[o + 17]
    return sorted(x.decode() for x in r)
def pair(new, head):
    n, h = hashes(new), hashes(head)
    for p, x in ((new, n), (head, h)):
        if len(x) > 1: print(f'{len(x)} anonymous-namespace hashes in {p}: {" ".join(x)}'); sys.exit(3)
    return (n[0], h[0]) if n and h else None
if __name__ == '__main__':
    p = pair(*sys.argv[1:3])
    if p: print(*p)
