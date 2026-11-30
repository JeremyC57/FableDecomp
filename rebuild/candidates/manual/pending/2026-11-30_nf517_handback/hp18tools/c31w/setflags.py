#!/usr/bin/env python3
"""setflags.py <payload.json>...: set the entry's `flags` from its source's `// Flags:` line (none / default / (none) / '-' -> no flags).
Prints the result. Used for NEW unit payloads, whose catalog line will change with them (coordinator edit)."""
import sys, json, re
for p in sys.argv[1:]:
    d = json.load(open(p)); e = d['result']['authored'][0]
    m = re.search(r'^//\s*Flags:[ \t]*(.*)$', e['source_cpp'], re.M); t = m.group(1).strip() if m else ''
    fl = [] if t.lower() in ('', 'none', '(none)', 'default', '-') else t.split()
    if fl: e['flags'] = fl
    else: e.pop('flags', None)
    json.dump(d, open(p, 'w')); print(p.split('/units/')[-1], e.get('flags'))
