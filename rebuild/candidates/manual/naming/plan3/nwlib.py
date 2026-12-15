#!/usr/bin/env python3
"""nwlib.py: shared readers for the PLAN3 measurements. Reads the census NAMING_WORK.tsv (object truth at ec2e9c7464) as data."""
import collections, csv, os, re, sys
ROOT = os.environ.get("FABLE_ROOT", "/home/user/FableDecomp")
CENSUS = os.path.join(ROOT, "rebuild/candidates/manual/pending/2026-12-15_naming_census")
OPEN = ("standin", "split_unknown", "split_fixable", "split_pdb_multi", "rtti_conflict")
csv.field_size_limit(1 << 30)

def region(a):
    v = int(a, 16)
    if v < 0x00401000: return "abs"
    if v < 0x00C00000: return "game"
    if v < 0x00C44000: return "libpk"
    if v < 0x00CB5000: return "audio_sdk"
    if v < 0x00CC0000: return "crt"
    if v < 0x01220000: return "scripts" if 0x00CC0000 <= v < 0x01220000 and v < 0x00F00000 else "game_hi"
    return "data"

def load():
    """-> {addr: dict(status, tracker, sp=[(spelling, class, in_table, n_binders, binders, hint)])}"""
    d = collections.OrderedDict()
    with open(os.path.join(CENSUS, "NAMING_WORK.tsv"), encoding="utf-8", errors="replace") as f:
        h = f.readline().rstrip("\n").split("\t")
        for l in f:
            r = l.rstrip("\n").split("\t")
            r += [""] * (len(h) - len(r))
            x = dict(zip(h, r))
            a = x["address"]
            e = d.setdefault(a, dict(status=x["object_status"], tracker=x["tracker_status"], sp=[]))
            b = [y for y in x["binders"].split(",") if y]
            e["sp"].append(dict(s=x["spelling"], c=x["class"], t=x["in_table"], n=int(x["n_binders"] or 0), b=b, hint=x["pdb_same_scope_names"], fo=x["only_funclet_binders"]))
    return d

_SC = re.compile(r"^\?\??[^@]*?@((?:[^@?]+@)+)@")
def scope(sym):
    """outermost-last class scope of a mangled name: '?F@C@N@@...' -> 'N::C'; template scopes -> the template name; '' for globals."""
    if sym.startswith("??_7") or sym.startswith("??_8") or sym.startswith("??_R"):
        m = re.match(r"^\?\?_[78R]\d?(.*?)@@6B", sym)
        body = m.group(1) if m else sym[4:]
    elif sym.startswith("??$"):
        m = re.match(r"^\?\?\$([^@]+)@", sym)
        return (m.group(1) if m else "?") + "<>()"
    elif sym.startswith("??"):
        # operator / special: ??0C@@..., ??_GC@@...
        m = re.match(r"^\?\?(?:_?[0-9A-Z])(.*)$", sym)
        body = m.group(1) if m else ""
    elif sym.startswith("?"):
        i = sym.find("@")
        body = sym[i + 1:] if i > 0 else ""
    else:
        return ""
    if body.startswith("@"): return ""
    if body.startswith("?$"):
        j = body.find("@")
        return body[2:j] + "<>"
    parts = []
    for p in body.split("@"):
        if not p: break
        if p.startswith("?"): parts.append("<t>"); break
        parts.append(p)
    return "::".join(reversed(parts))

def fname(sym):
    if sym.startswith("??_7"): return "`vftable'"
    m = re.match(r"^\?\?(_?[0-9A-Z])", sym)
    if m: return "op" + m.group(1)
    m = re.match(r"^\?([^@?]+)@", sym)
    return m.group(1) if m else sym

STL_TEMPLATES = set("vector list map set multimap multiset deque pair allocator basic_string bitset auto_ptr hash_map hash_set hashtable priority_queue queue stack _Rb_tree _Rb_tree_base _Rb_tree_iterator _Rb_tree_base_iterator _List_base _List_iterator _List_iterator_base _Vector_base _Deque_base _Deque_iterator _Deque_iterator_base _STLP_alloc_proxy _Slist_base slist reverse_iterator _Rb_global _Bit_iterator less equal_to _Select1st _Identity __node_alloc _String_base char_traits".split())
def std_owner(sym):
    """'std' when the name itself lives in std (a std template's member, or a function template / function in std); 'lionhead_over_std' when
    only a template ARGUMENT mentions std (GOTCHAS 630); 'vftable' for ??_7 (GOTCHAS 586); '' otherwise."""
    if sym.startswith("??_7"): return "vftable"
    if "@std@@" not in sym and "@_STL@@" not in sym: return ""
    sc = scope(sym)
    base = sc[:-4] if sc.endswith("<>()") else sc[:-2] if sc.endswith("<>") else sc
    if sc.endswith("<>()"):
        return "std" if re.search(r"@std@@Y", sym) else "lionhead_over_std"
    if base in STL_TEMPLATES or sc == "std" or sc.endswith("::std") or sc.startswith("std"): return "std"
    return "lionhead_over_std"
