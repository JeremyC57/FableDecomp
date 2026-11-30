#!/usr/bin/env python3
"""NF498 shared loader: tracker records (rec.json from ns498.py --dump-rec), T3 queue mentions, stream / family keys."""
import json, re, os, collections
R = "/home/user/FableDecomp"
OPENST = ("standin", "split_fixable", "split_unknown", "split_pdb_multi", "catalog_standin", "rtti_conflict", "rtti_identified")
STL_TPL = {"vector", "_Rb_tree", "list", "_List_base", "_Vector_base", "map", "set", "multimap", "multiset", "deque", "_Deque_base",
           "pair", "basic_string", "hash_map", "hashtable", "allocator", "_STLP_alloc_proxy", "std", "_Rb_tree_base", "_Rb_global",
           "_List_global", "less", "auto_ptr", "_Nondebug_string", "priority_queue", "queue", "stack", "_String_base"}
INVENTED = {"AutoTinyCountedHandle", "CIVCP", "PKCTRList", "CRetailTreeIterator", "CVectorMap", "List", "Slot"}
PLACEHOLDER = {"T", "S", "(none)", ""}
CODA = (0x00C086C0, 0x00C89C10)          # libpk + CODA audio engine (docs/pipeline/LIBRARY_LINKING.md)

def load_rec(p):
    return json.load(open(p))

def t3_mentions():
    q = [l.split("\t") for l in open(R + "/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv").read().splitlines()]
    m = collections.defaultdict(list)
    for i, r in enumerate(q[1:], 2):
        if len(r) < 2: continue
        col2 = r[1].lower().replace("0x", "").strip()
        xs = set()
        if re.match(r"^[0-9a-f]{8}$", col2): xs.add(col2)
        xs |= {x.lower() for x in re.findall(r"0x([0-9a-fA-F]{8})", r[1] + " " + (r[2] if len(r) > 2 else ""))}
        for x in xs: m[x].append((i, r[0]))
    return q, m

ALG = {"sort_heap", "fill", "fill_n", "copy", "copy_backward", "find", "find_if", "sort", "make_heap", "push_heap", "pop_heap",
       "lower_bound", "upper_bound", "remove", "remove_if", "unique", "reverse", "swap", "max", "min", "for_each", "count", "count_if",
       "equal", "partial_sort", "stable_sort", "merge", "transform", "distance", "advance", "uninitialized_copy", "uninitialized_fill_n",
       "destroy", "construct", "random_shuffle", "nth_element", "binary_search", "equal_range", "inplace_merge", "partition", "replace"}
def is_stl(r):
    """an STL instance: the batch key is an STLport container / helper template, an STL-internal name (`_`, `__` prefix) or an
    <algorithm> function template (not every symbol that merely takes a std type as a parameter)"""
    k = r["klass"] or ""
    names = r.get("names") or []
    if k in STL_TPL or k in ALG: return True
    if k.startswith("_") and any("@std@@" in s or "@_STL@@" in s for s in names): return True
    return False

def stream_of(t, r):
    st, tier, k = r["status"], r["tier"], (r["klass"] or "(none)")
    a = int(t, 16)
    if st == "split_pdb_multi": return "G"
    if st == "rtti_conflict": return "G"
    if st == "rtti_identified": return "B"
    if tier == "T1": return "A"
    if tier == "T2": return "A2"
    if CODA[0] <= a < CODA[1]: return "F"
    if k.startswith("CCountedPointer"): return "C1"
    if is_stl(r): return "C2"
    if k in INVENTED: return "C3"
    if st == "split_fixable": return "E"
    if k in PLACEHOLDER or re.search(r"_[0-9a-fA-F]{8}$", k): return "D"
    # a function template keyed on its template name (??$GetDef@...): engine template instances, not in the plan's table
    if any(s.startswith("??$") for s in (r.get("names") or [])) and k and not k[0] == "C": return "C4"
    return "X"
