#!/usr/bin/env python3
"""deflink.py [-s SYM] obj...: every defined external symbol per object with its COMDAT selection (0 = not COMDAT). Prints the
duplicates a link would reject (a symbol defined in two objects where any definition is non-COMDAT or selection 1 NODUPLICATES)
as `DUP <sym> [(obj, sel, size), ...]`, then `definers <n> duplicates <m>`. With -s SYM also lists each definer of SYM."""
import sys; sys.dont_write_bytecode = True  # no __pycache__ in the tool or worktree tree
import sys, os, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import coff
args = sys.argv[1:]; show = None
if args[:1] == ["-s"]: show = args[1]; args = args[2:]
defs = collections.defaultdict(list)
for o in args:
    for name, sel, size, _ in coff.defined_externals(o): defs[name].append((o.split("/")[-1], sel, size))
bad = 0
for n, l in defs.items():
    if len(l) > 1 and any(s in (0, 1) for _, s, _ in l): bad += 1; print("DUP", n, l)
if show: print(show, defs.get(show))
print("definers", len(args), "duplicates", bad)
