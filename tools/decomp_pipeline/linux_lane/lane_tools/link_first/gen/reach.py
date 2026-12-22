"""What the landed rows can reach in the link: Graph(...).walk() follows every relocation from the functions of all landed rows and from the
start-up pointers. Used by gen_reach.py (which cuts what nothing reaches) and by check_link.py (which counts it).

A node is a section of an object (cl /Gy gives every function a section of its own; where several functions share one, all count as reached).
Its edges are its relocations, bound as the linker binds them: a name of the object's own (static) stays inside, an external name goes to
the first object that defines it, a weak name to its default if nobody defines it; and the sections associated with it (funclets, unwind tables).
Debug sections do not count. A copy that the link does not keep is no node of the kept link: no other object can get there by name.
Roots (KINDS): the section of every landed row in its home object; for a thin row (an exception funclet) all funclets of its object, for a row whose
symbol is not found all code of its object; the start-up pointers; every table that gen_cut.py wrote from the exe, with all its slots, whether or not
something refers to it; every section of the data object, so every function whose address it holds; every section of the vendor objects.
A table that an object brings itself counts only if reached code or data refers to it: the linker (/OPT:REF) keeps it only then. One that gen_cut.py
took out of the object is gone and reaches nothing."""
import collections
import os
import struct
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import lkcommon as L

ASSOC = 5
KINDS = ("row function", "funclet", "start-up pointer", "table from the exe", "data object", "vendor object")
G = {}


def secname(ob, k):
    return ob.secs[k - 1][0].rstrip(b"\0").decode("latin-1")


def node(p):
    """(object, {external name: section}, {section: ([external name | section], ...)}, {root section: its kind}, rows not found)"""
    o = os.path.basename(p)[:-4]
    b = open(p, "rb").read()
    ob = L.Obj(b)
    sp = struct.unpack_from("<I", b, 8)[0]
    d, e, root, lost = {}, collections.defaultdict(set), {}, []
    for i, s in ob.syms.items():
        if s[1] > 0 and s[3] == 2:
            d.setdefault(s[0], s[1])
        elif s[1] == 0 and s[3] == 2 and s[2]:
            d.setdefault(s[0], 0)                        # a common variable
        elif s[1] > 0 and s[3] == 3 and s[2] == 0 and b[sp + 18 * i + 17] and s[0] == secname(ob, s[1]):
            num, sel = struct.unpack_from("<HB", b, sp + 18 * (i + 1) + 12)
            if sel == ASSOC and not s[0].startswith((".debug", ".CRT")):
                e[num].add(s[1])
    for k in range(1, len(ob.secs) + 1):
        if secname(ob, k).startswith((".debug", ".drectve")):
            continue
        for ra, si, rt in ob.relocs(k):
            s = ob.syms[si]
            if s[1] > 0 and s[3] == 3:
                e[k].add(s[1])
            elif si in ob.weak:
                e[k].add((ob.weak[si], s[0]))
            else:
                e[k].add(s[0])
        if secname(ob, k).startswith(".CRT") and e[k]:
            root[k] = KINDS[2]
    if o in G["whole"]:
        root.update(dict.fromkeys(range(1, len(ob.secs) + 1), KINDS[4] if o == "data" else KINDS[5]))
    if o == "vft":                                       # one section, but each table is a thing of its own
        t = sorted((s[2], s[0]) for s in ob.syms.values() if s[1] > 0)
        rel, d, e = dict((x[0], ob.syms[x[1]][0]) for x in ob.relocs(1)), {}, {}
        for i, (v, n) in enumerate(t):
            d[n], end = i + 1, t[i + 1][0] if i + 1 < len(t) else len(ob.data(1))
            e[i + 1] = {rel[x] for x in range(v, end, 4) if x in rel}
            root[i + 1] = KINDS[3]
    blank = {}
    for s in ob.syms.values():
        if s[1] > 0 and s[3] in (2, 3) and o != "vft":
            blank.setdefault(L.own_row(s[0]) or L.blank(s[0]), set()).add(s[1])
    for r in G["covers"].get(o, ()):
        x = blank.get(r) or blank.get(L.blank(G["self"].get(r, "")))
        if r not in G["self"]:                           # a thin row: an exception funclet of the row it belongs to
            for k in range(1, len(ob.secs) + 1):
                if secname(ob, k) == ".text$x":
                    root.setdefault(k, KINDS[1])
        elif x:
            root.update(dict.fromkeys({k for k in x if ob.secs[k - 1][9] & 0x20} or x, KINDS[0]))
        else:
            lost.append(r)
            root.update({k: KINDS[0] for k in range(1, len(ob.secs) + 1) if ob.secs[k - 1][9] & 0x20})
    return o, d, {k: tuple(v) for k, v in e.items() if v}, root, lost


class Graph:
    def __init__(self, pool, paths, whole, covers, slf, alias, library):
        """paths: every object of the link in order; whole: objects that are roots; alias: {name: name}; library: names a library gives"""
        G.update(whole=set(whole), covers=covers, self=slf)
        self.all = collections.defaultdict(list)         # name -> every definition
        self.first, self.edges, self.roots, self.lost, self.library = {}, {}, {}, [], library
        self.alias = alias
        for o, d, e, root, lost in pool(node, paths):
            for n, k in d.items():
                self.first.setdefault(n, (o, k))
                self.all[n].append((o, k))
            for k, v in e.items():
                self.edges[(o, k)] = v
            self.roots.update({(o, k): w for k, w in root.items()})
            self.lost += lost

    def bind(self, n):
        """(object, section) that supplies the name, True for a library, None if nobody does"""
        for x in n if isinstance(n, tuple) else (n,):
            for y in (x, self.alias.get(x)):
                if y in self.first:
                    return self.first[y]
                if y and y in self.library:
                    return True
        return None

    def start(self):
        """the start set in numbers, by kind, and the uses of functions that only the data object holds"""
        n = collections.Counter(self.roots.values())
        n["relocations of the data object to a function or a table"] = sum(not isinstance(m, int) for (o, _), v in self.edges.items() if o == "data" for m in v)
        return n

    def path(self, seen, x):
        """the nodes from x back to its root"""
        out = [x]
        while seen[out[-1]] is not None:
            out.append(seen[out[-1]])
        return out

    def walk(self, roots=None):
        """{node: the node it was reached from (None for a root)}"""
        seen = dict.fromkeys(self.roots if roots is None else roots)
        todo = collections.deque(seen)
        while todo:
            x = todo.popleft()
            for n in self.edges.get(x, ()):
                y = (x[0], n) if isinstance(n, int) else self.bind(n)
                if y and y is not True and y not in seen:
                    seen[y] = x
                    todo.append(y)
        return seen
