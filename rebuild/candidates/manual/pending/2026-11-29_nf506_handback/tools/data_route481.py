#!/usr/bin/env python3
"""data_route481.py <out dir> [rows...]: NF481's data-symbol route as a standalone step (for NF480 and later agents).
Respells a caller row's stand-in data extern (C `_g_x_<va>`, `?g_x@@3...`, made-up statics) onto the target's proven PDB data symbol:
`extern <PDB type> <name>;` in the PDB namespaces, or `class Q { <access>: static <type> <name>; };` (bodiless, r3) for a class static.
Each use becomes the PDB name when the types agree, else `(*reinterpret_cast<OLD*>(&PDB))` (a type pun; ruling R481-1 pending).
Protected / private statics are residue (friend lines for data references are not generated).
Prerequisites (your folder <A>, with ENTRIES.tsv): tools/fullspell481.py <A>, then <A>/work/classified.tsv (tools/classify481.py <A> over <A>/work/entries_full.tsv: caller kind target
caller_full pdb_full source) and the locator output <A>/work/ast_all2.jsonl (tools/ast481.py <out.jsonl> <rows...>, or AST481=<file>).
Output: <out>/rows/<a>.cpp, <out>/PLAN.tsv, <out>/RESIDUE.tsv. The VC7.1 objects decide: gate every row (runpair481 + gate438 ALL_EQ
under exactly the PLAN renames, name_gate NO_WORSE, pk, link, xrcheck) and census each old symbol (ref_scan + tablefix481)."""
import os, sys, subprocess
here = os.path.dirname(os.path.abspath(__file__))
sys.exit(subprocess.run([sys.executable, here + '/gen481.py'] + sys.argv[1:], env=dict(os.environ, GEN481_MODES='DATA')).returncode)
