#!/usr/bin/env python3
"""gen_data.py --exe Fable.exe --root <source root> --rows rows.tsv --self self.tsv --objdir <objects> --coff coff.tsv --uses uses_all.tsv
               --alias <alias folder> --vft <census folder> --cut <folder of gen_cut.py> --open <open.tsv of check_link.py> --libnames names.tsv
               --dropped dropped.txt [--vars <folder of gen_vars.py>] [--layouts <layouts.tsv of gen_layouts.py>] [--unreached functions.tsv] [--loose <vendor .obj> ...] --pdb <Ego_r.pdb> --pdb <FableWin.pdb> --pdb-exe <FableWin.exe> --out <dir> [--jobs N]
The global data that rows use and nobody defines: one object, data.obj, with retail's layout and first values. Build-only: values come
from the user's exe, types and sizes from the user's PDBs; neither ever goes into the repo.

Address     what retail holds at every readable use of the name, one address. A name with a use that cannot be read and stays in the
            link needs a second fact: read in two or more objects, the same distance to a neighbour as in a PDB, or the same first value (4 or
            more different bytes) as in the PDB's exe. Uses in functions that nothing reaches (--unreached, from gen_reach.py --list) do not count;
            discounted.tsv lists them, and the last gen_reach.py run looks at each of them again.
Not made    a name at the start of a virtual table becomes an alias of its `??_7` name; a name at the address of a variable that an
            object defines (one external name; several copies only if they are pick-any copies with the same bytes) becomes an alias of
            that variable, if its size and first value fit retail; the offset one past its end counts as fitting when the rows declare the name as an array of
            just that size and the code only takes that address. The variable must have one address in retail, unless it is a constant that
            the compiler makes and names after its value (__real@, __xmm@, __mask@): those are read only and one is as good as another.
            A name at the address of an import slot becomes an alias of the import that retail has there.
            A number that retail keeps in .rdata is made although objects define it under other names: nothing can write to it.
Taken out   with --vars also the variables that gen_vars.py took out of the objects: address and size come from there.
Layout      one section per retail section (.rdata, .data, .bss = the part of .data that is not stored in the exe), every name at retail's
            distance from the others: members, elements and shared addresses need no special care.
Size        a block of --layouts, a PDB variable (all PDBs agree; also of another name at the address), a class with its PDB size, a basic type in the name, a pointer
            that a landed row declares, the end marker of a table of D3DVERTEXELEMENT9 ({0xFF,0,17,0,0,0}), a class that a landed row declares
            as nothing but N bytes (if the next name stands N bytes on, or all bytes are 0 or 1), or `layout`: up to the next known variable or
            type descriptor, when that lies behind the largest offset the code uses. An offset at or behind the end does not count if the
            code only compares with that address (`cmp reg, imm32`, a loop's end). In the part of .data that is zero in the exe a name
            reaches as far as the code uses it: there is no first value to be wrong, and every name stands at retail's distance.
            Before `layout`: an array of a basic type or of pointers that the rows declare with a number of elements, and a class that they declare as nothing but
            pointers when no PDB has it.
Blocks      an address may lead to data without a name, which is copied with it when every word is known and each address in it leads somewhere again: a block of --layouts
            (data of a vendor's object; DirectInput's lie in .text, they get a section of their own), an object of a class, if the pointer's type names
            the class, the PDB has its members and it ends where the next known thing starts, and a virtual table without a name: slots up to the first word
            that is no code address or to the next table, each one a landed function.
Words       --layouts and the members of a class in the PDBs (all agree) say which words are addresses. Else: a word of a name whose value lies inside the image is an address or a number. The relocation table of the PDB's exe decides
            where every PDB has the variable with one size: a word it lists is an address; one it does not list is a number, if that exe
            holds the same value there. Else the type in the name decides; `T*` and `T[]` have one spelling, so there the declaration
            in a landed row, an offset the code uses or the PDB tells which. A layout size may reach past the end of the variable: behind the
            last offset the code uses the type does not make a word a number, and an address must be the start of something with a name or of a
            string, or of bytes without any such word up to the next known variable: those are copied with it. The words of the vertex tables and byte classes are numbers. A name with an undecided word, or with an address of something that has no name in the link, is not made.
Gaps        words between the names keep retail's value, unless it lies inside the image: those are zero and listed (gaps.tsv).

Writes data.obj, alias.rsp and objs.txt (those of --cut plus the new ones), names.tsv (name, result, address, section, size, size from, facts,
alias of / reason), discounted.tsv (name, object, function), words.tsv (every decided word, no values), gaps.tsv, gap_uses.tsv (uses that reach between the names)."""
import argparse
import bisect
import collections
import multiprocessing as mp
import os
import re
import struct
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import coffedit
import lkcommon as L
import pdbdata
import rtti
import uses as U

G = U.G
BASIC = {"_N": 1, "D": 1, "E": 1, "C": 1, "F": 2, "G": 2, "_W": 2, "H": 4, "I": 4, "J": 4, "K": 4, "M": 4, "N": 8, "_J": 8, "_K": 8, "W": 4}
PARTS = [(".rdata", 0x40000040 | 0x500000), (".data", 0xC0000040 | 0x500000), (".bss", 0xC0000080 | 0x500000),     # aligned to 16
         (".rdata", 0x40000040 | 0x500000),                                             # data that retail keeps in .text (gen_layouts.py)
         ("_PDATA", 0x40000040 | 0x500000)]                                             # a section of its own in retail: one table of filter records


class Layouts:
    """layouts.tsv of gen_layouts.py: blocks of data that a vendor's source describes. at: {address: (size, {offsets of address words}, name, kind)};
    word(w): (is the word at w an address, kind of the block), None outside the blocks"""

    def __init__(self, path=None):
        self.at, self.w = {}, {}
        for q in (l.split("\t") for l in open(path, encoding="utf-8").read().splitlines()[1:]) if path else ():
            x, s, p = int(q[0], 16), int(q[1]), {int(y, 16) for y in q[2].split(",") if y}
            self.at[x] = s, p, q[3], q[4]
            self.w.update({w: (w - x in p, KIND[q[4]]) for w in range(x & ~3, x + s, 4)})
        self.word = self.w.get
        self.starts = sorted(self.at)

    def holds(self, v):
        """start of the block that v lies in, else None"""
        i = bisect.bisect_right(self.starts, v) - 1
        return self.starts[i] if i >= 0 and v < self.starts[i] + self.at[self.starts[i]][0] else None


KIND = {"vendor": "vendor source", "guid": "interface id"}



def refs(o):
    """data that verified code of the object uses, in functions that stay: (retail address of the symbol, symbol, its section here or
    `extern`, storage class, addend, size here, object, section number, value, retail address of the use)"""
    ob = L.Obj(open(f'{G["objdir"]}/{o}.obj', "rb").read())
    got, rel = U.places(o, ob)
    lead = {s[1]: s[0] for s in ob.syms.values() if s[1] > 0 and s[3] == 2 and s[2] == 0}
    out = set()
    for (sec, off), ps in got.items():
        if not ob.secs[sec - 1][9] & 0x20 or (o, lead.get(sec)) in G["cut"]:
            continue
        d = ob.data(sec)
        for end, va, kind, nm, bad in ps:
            for ra, si, rt in rel[sec] if bad is None else ():
                if not off <= ra < end or rt != 6:
                    continue
                t = U.target(G["pe"], d, ra, rt, va + ra - off)
                if t is None or G["pe"].region(t) in (None, ".text"):
                    continue
                s = ob.syms[si]
                where = ob.secs[s[1] - 1][0].rstrip(b"\0").decode() if s[1] > 0 else "common" if s[2] else "extern"
                out.add((t, s[0], where, s[3], struct.unpack_from("<i", d, ra)[0], width(ob, s), o, s[1], s[2], va + ra - off, va))
    return sorted(out)


def plain(n):
    """the name as a PDB writes a variable: `A::B::x`"""
    if not n.startswith("?"):
        return n.lstrip("_")
    m = re.match(r"\?([^@]+)@((?:\?A0x[0-9a-f]+@|[^@]+@)*)@[0-9]", n)
    return "::".join([x for x in m.group(2).split("@") if x and not x.startswith("?A0x")][::-1] + [m.group(1)]) if m else None


def width(ob, s):
    """bytes of the variable s (a symbol) of an object: up to the next symbol of its section, at most the size of a basic type in its name"""
    if s[1] <= 0:
        return s[2]
    k, z = named_type(s[0])
    w = min([x[2] for x in ob.syms.values() if x[1] == s[1] and x[2] > s[2]] + [ob.secs[s[1] - 1][3]]) - s[2]
    return min(w, z) if k == "number" else w


def named_type(n):
    """(`number`, size) | (`class`, class name) | (`pointer`, None): every word is an address | (`numbers or pointer`, None): `T*` and
    `T[]` have one spelling | (None, None), from the type in a mangled name"""
    m = re.search(r"@@[0-4](_[A-Z]|[A-Z])(.*)$", n)
    if not m:
        return None, None
    k, r = m.groups()
    if k in BASIC:
        return "number", BASIC[k]
    if k in "VU":
        u = re.match(r"((?:[A-Za-z_]\w*@)+)@", r)
        return "class", "::".join(u.group(1).split("@")[:-1][::-1]) if u else None
    if k in "PQRS" and r:
        if r[0] == "6" or len(r) > 1 and r[1] in "PQRS":
            return "pointer", None
        u = re.match(r".Y[0-9](?:[0-9]|[A-P]+@)([A-Z_]+)", r)               # an array of arrays: the last element type
        r = "." + u.group(1) if u else r
        e = r[1:3] if r[1:2] == "_" else r[1:2]
        return ("numbers or pointer", None) if e in BASIC else (None, None)
    return None, None


CONSTANT = re.compile(r"__(real|xmm|ymm|mask)@")


def vertex_table(pe, n, x, end):
    """bytes of a D3DVERTEXELEMENT9 table up to and with its end marker, which must come before `end`; None if there is none. An entry
    before it has a stream below 16 and a type below 17 (D3DDECLTYPE_UNUSED)"""
    if not n.endswith("@@3QBU_D3DVERTEXELEMENT9@@B"):
        return None
    for k in range(0, min(end - x, 65 * 8) - 7, 8):
        stream, off, ty, method, use, i = struct.unpack("<HHBBBB", pe.read(x + k, 8))
        if (stream, off, ty, method, use, i) == (0xFF, 0, 17, 0, 0, 0):
            return k + 8
        if stream > 15 or ty > 16:
            return None
    return None


def plain_bytes(pe, b, x, gap):
    """b, the declared size of a class of plain bytes at x, if the next name stands exactly b bytes on or every byte is 0 or 1; else 0"""
    return b if b and (gap == b or gap > b and len(pe.read(x, b)) == b and set(pe.read(x, b)) <= {0, 1}) else 0


def compares(pe, start, use):
    """is the address at `use` the number of a `cmp reg, imm32`? Read from the start of the function; False if it cannot be read"""
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    for i in md.disasm(pe.read(start, use - start + 16), start):
        if i.address + i.size > use:
            return i.address < use and i.mnemonic == "cmp" and i.imm_offset == use - i.address and i.imm_size == 4 and i.operands[0].type == capstone.x86.X86_OP_REG
    return False


def taken(pe, start, use):
    """is the address at `use` an immediate operand, so that the code takes the address and does not read or write there? False if it cannot be read"""
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    md.detail = True
    for i in md.disasm(pe.read(start, use - start + 16), start):
        if i.address + i.size > use:
            return i.address < use and i.imm_offset == use - i.address and i.imm_size == 4
    return False


class Facts:
    """what the PDBs say about the open names"""

    def __init__(self, pdbs, exe, root):
        self.src, self.base = {}, f"{root}/rebuild/src/compiled/"
        for m in re.finditer(r"\[pscustomobject\]@\{(.*?)\n    \}", open(f"{root}/rebuild/build_candidates.ps1", encoding="utf-8-sig").read(), re.S):
            kv = dict(re.findall(r"(\w+) = '([^']*)'", m.group(1)))
            if "Address" in kv:
                self.src[kv["Address"].lower()] = kv["Source"]
        self.pdbs = [pdbdata.Pdb(p) for p in pdbs]
        self.exe, self.of, self.shapes, self.said, self.numbers, self.tables, self.include = (pdbdata.Exe(exe, self.pdbs[-1]) if exe else None), {}, {}, {}, set(), set(), f"{root}/rebuild/include"

    def bytes_class(self, n, read):
        """N, if every landed row that uses the name and declares its class says `struct T { unsigned char x[N]; };`"""
        k, c = named_type(n)
        got = set()
        for o in sorted(set(read) & set(self.src)) if k == "class" and c and "::" not in c else ():
            t = re.sub(r"//.*|/\*.*?\*/", "", open(self.base + self.src[o], encoding="utf-8", errors="replace").read())
            for m in re.finditer(r"\b(?:struct|class)\s+" + re.escape(c) + r"\b\s*(?::[^{;]*)?\{([^}]*)\}", t):
                y = re.fullmatch(r"\s*(?:public\s*:)?\s*(?:unsigned\s+|signed\s+)?char\s+\w+\s*\[\s*(\d+|0x[0-9a-fA-F]+)\s*\]\s*;\s*", m.group(1))
                got.add(int(y.group(1), 0) if y else None)
        return next(iter(got)) if len(got) == 1 else None

    def var(self, n):
        """[per PDB {(section, offset): (sizes, kinds)}] by the exact public name and the plain name"""
        if n not in self.of:
            r = []
            for p in self.pdbs:
                d = {}
                for x in {n, plain(n)} - {None}:
                    for at, v in (p.vars[x] if x in p.vars else {}).items():
                        s = d.setdefault(at, (set(), set()))
                        s[0].update(y[0] for y in v if y[0])
                        s[1].update(y[1] for y in v if y[1] != "public")
                r.append(d)
            self.of[n] = r
        return self.of[n]

    def size(self, n):
        s = set().union(*[v[0] for d in self.var(n) for v in d.values()])
        return next(iter(s)) if len(s) == 1 else None

    def debug(self, n):
        """(section, offset) in the PDB's exe, when every PDB has the variable, with one place there and one size everywhere"""
        d = self.var(n)
        return next(iter(d[-1])) if self.exe and self.size(n) and len(d[-1]) == 1 and all(any(v[0] for v in x.values()) for x in d) else None

    def shape(self, n):
        """{offset: True / False / None}: which words of the class of a variable (`T x`, `T x[]`: of one element) are addresses, where all PDBs that have
        the class say the same; else what the rows declare (`struct T { void* p; };`); None if nobody knows. And the size of the class"""
        if n not in self.shapes:
            k, c = named_type(n)
            u = re.search(r"@@[0-4][PQ][AB][UV]((?:[A-Za-z_]\w*@)+)@", n)
            c = c if k == "class" else "::".join(u.group(1).split("@")[:-1][::-1]) if u else None
            self.shapes[n] = self.of_class(c)
        return self.shapes[n]

    def of_class(self, c):
        got = [(p.classes[c], p.words(p.full[c])) for p in self.pdbs if c in p.classes]
        return got[0] if got and all(g == got[0] for g in got) and got[0][1] is not None else None

    def pointers_only(self, n, read):
        """bytes of a class without a PDB type that every landed row which uses the name and declares the class says to hold nothing but pointers"""
        k, c = named_type(n)
        got = set()
        for o in sorted(set(read) & set(self.src)) if k == "class" and c and "::" not in c and not any(c in p.classes for p in self.pdbs) else ():
            t = re.sub(r"//.*|/\*.*?\*/", "", open(self.base + self.src[o], encoding="utf-8", errors="replace").read())
            for m in re.finditer(r"\b(?:struct|class)\s+" + re.escape(c) + r"\b\s*(?::[^{;]*)?\{([^}]*)\}", t):
                y = re.fullmatch(r"\s*(?:public\s*:)?((?:\s*(?:const\s+)?\w+\s*\*+\s*(?:const\s+)?\w+\s*;)+)\s*", m.group(1))
                got.add(4 * y.group(1).count(";") if y else None)
        return (next(iter(got)) or 0) if len(got) == 1 else 0

    def sources(self, read):
        """the text of the rows and of the headers of the repo that they include, without comments"""
        seen, text = set(), []
        todo = [self.base + self.src[o] for o in set(read) & set(self.src)]
        while todo:
            f = os.path.normpath(todo.pop())
            if f in seen or not os.path.isfile(f):
                continue
            seen.add(f)
            t = open(f, encoding="utf-8", errors="replace").read()
            todo += [d + "/" + i for i in re.findall(r'^\s*#\s*include\s*"([^"]+)"', t, re.M) for d in (os.path.dirname(f), self.include)]
            text.append(re.sub(r"//.*|/\*.*?\*/", "", t))
        return "\n".join(text)

    def count(self, dims):
        """the number of elements of `[a][b * c]`; 0 without brackets, None if a bracket holds no number"""
        k = [x.strip() for x in re.findall(r"\[([^\]]*)\]", dims)]
        if not all(re.fullmatch(r"(?:\d+|0x[0-9a-fA-F]+)(?:\s*\*\s*(?:\d+|0x[0-9a-fA-F]+))*", x) for x in k):
            return None
        r = 1
        for x in "*".join(k).split("*") if k else ():
            r *= int(x, 0)
        return r if k else 0

    def declared_c(self, n, x, text):
        """declared() for a C variable: a declaration with `extern` in an extern "C" of its own or inside such a block"""
        got = set()
        for d in re.finditer(r"\bextern\s+(?:\"C\"\s+)?(?:extern\s+)?([^;(){}=\"]*?)\b" + re.escape(x) + r"\s*((?:\[[^\]]*\]\s*)*);", text):
            t = " ".join(re.sub(r"\b(?:const|struct|class)\b", " ", d.group(1)).split())
            if re.match(r"\[\s*\]", d.group(2)):
                continue                                 # `T x[];` does not say how far it goes
            c, z = self.count(d.group(2)), value_type(t, text)
            got.add((z[0] * (c or 1), bool(c)) if z and c is not None else None)
        if len(got) != 1 or None in got:
            return 0
        self.said[n], table = next(iter(got))
        self.numbers.add(n)
        if table:
            self.tables.add(n)
        return self.said[n]

    def declared(self, n, read):
        """bytes of a variable that the landed rows using it (or a header they include) declare: an array with a number of elements, or one object of a class of
        numbers (flat()). The element is a basic type, a pointer, or a class whose size a PDB or the declaring file (flat(), or `unsigned char x[N];` and functions) gives.
        The name of a C variable (`_x`) has no type in it: there the element type comes from the declaration too, and only numbers count. Several declarations must agree"""
        if n in self.said:
            return self.said[n]
        self.said[n] = 0
        m, plain_c = re.match(r"\?([^@]+)@", n), re.fullmatch(r"_([A-Za-z_]\w*)", n)
        if plain_c:
            return self.declared_c(n, plain_c.group(1), self.sources(read))
        e = re.search(r"@@[0-4](?:([PQ])([AB])((?:Y[0-9](?:[0-9]|[A-P]+@))?))?(_[A-Z]|[A-Z])((?:\w+@)*)", n)
        if not m or not e or e.group(4) not in BASIC and e.group(4) not in "PQUV" or not e.group(1) and e.group(4) not in "UV":
            return 0
        c = "::".join(e.group(5).split("@")[:-1][::-1]) if e.group(4) in "UV" else None
        if c == "":                                      # a template
            return 0
        z = {p.classes[c] for p in self.pdbs if c in p.classes} if c else {4 if e.group(4) in "PQ" else BASIC[e.group(4)]}
        got, z, text = set(), next(iter(z)) if len(z) == 1 else 0, self.sources(read)
        if c and not z:
            y = re.search(r"\b(?:struct|class)\s+" + re.escape(c) + r"\s*\{\s*(?:unsigned\s+)?char\s+\w+\s*\[\s*(\d+)\s*\]\s*;(?:[^{};=]*\([^{};]*\)[^{};]*;)*\s*\}", text)
            z = int(y.group(1)) if y else (flat(c, text) or (0, 0))[0]
            if z and not y:
                self.numbers.add(n)
        for d in re.finditer(r"(?:^|(?<=[;{}]))[^\n;(){}=]*?\b(?:extern|static)\b[^;(){}=]*?\b" + re.escape(m.group(1)) + r"\s*((?:\[[^\]]*\]\s*)*);", text, re.M):
            k = self.count(d.group(1))
            if k == 0 and not e.group(1):
                got.add(z)
            elif k:
                got.add(k * z)
            elif k is None and not re.match(r"\[\s*\]", d.group(1)):        # `T x[];` says nothing, `T x[N];` something that is not known here
                got.add(None)
        self.said[n] = (next(iter(got)) or 0) if len(got) == 1 else 0
        if self.said[n] and e.group(1):
            self.tables.add(n)
        return self.said[n]

    def form(self, n, most, read):
        """`array` or `pointer` for a name whose type can be both; most: the largest offset the code uses, read: the objects that use it"""
        k, x = named_type(n)[0], re.match(r"\?([^@]+)@", n)
        if not x or k not in (None, "numbers or pointer") or not re.search(r"@@[0-4][PQRS]", n):
            return None
        kinds = {y for d in self.var(n) for v in d.values() for y in v[1]}
        if most or "array" in kinds:
            return "array"
        if "pointer" in kinds:
            return "pointer"
        if self.declared(n, read):
            return "array"
        got = set()
        for o in sorted(set(read) & set(self.src))[:5]:
            t = re.sub(r"//.*|/\*.*?\*/", "", open(self.base + self.src[o], encoding="utf-8", errors="replace").read())
            for m in re.finditer(r"\b(?:extern|static)\b[^;(){}=]*?(\*?)\s*(?:const\s*)?\b" + re.escape(x.group(1)) + r"\s*(\[)?[^;(){}=,]*;", t):
                got.add("array" if m.group(2) else "pointer" if m.group(1) else "?")
        return next(iter(got)) if len(got) == 1 and "?" not in got else None


CTYPES = {"char": 1, "signed char": 1, "unsigned char": 1, "bool": 1, "short": 2, "unsigned short": 2, "wchar_t": 2, "int": 4, "unsigned int": 4, "unsigned": 4, "long": 4,
          "unsigned long": 4, "float": 4, "double": 8, "__int64": 8, "unsigned __int64": 8, "long long": 8}


def value_type(t, text, deep=0):
    """(size, alignment) of a type of numbers by its spelling: a basic type, a typedef of one in the text, or a class (flat()); None for any other"""
    if t not in CTYPES:
        u = {" ".join(x.split()) for x in re.findall(r"\btypedef\s+((?:\w+\s+)*?\w+)\s+" + re.escape(t) + r"\s*;", text)} if t else ()
        t = min(u) if len({CTYPES.get(x) for x in u}) == 1 else t
    return (CTYPES[t],) * 2 if t in CTYPES else flat(t, text, deep) if re.fullmatch(r"[A-Za-z_]\w*", t) else None


def flat(c, text, deep=0):
    """(size, alignment) of a class that the text declares, once or always the same, with nothing but numbers: basic types, arrays with a number of elements,
    typedefs of basic types, other such classes. None if a function, a pointer, a base class, a bit field or a type that the text does not give is in it"""
    got = set()
    for m in re.finditer(r"\b(?:struct|class)\s+" + re.escape(c) + r"\s*(:[^{;]*)?\{([^{}]*)\}\s*;", text) if deep < 8 else ():
        at = most = 0
        for d in [" ".join(x.split()) for x in re.sub(r"\bpublic\s*:", "", m.group(2)).split(";")[:-1]]:
            y = re.fullmatch(r"(?:const )?((?:unsigned |signed )?\w+) (\w+(?: ?\[ ?\w+ ?\])*(?: ?, ?\w+(?: ?\[ ?\w+ ?\])*)*)", d)
            z = value_type(y.group(1), text, deep + 1) if y else None
            n = [re.findall(r"\[ ?(\w+) ?\]", x) for x in y.group(2).split(",")] if z else [["?"]]
            if any(not re.fullmatch(r"\d+|0x[0-9a-fA-F]+", k) for x in n for k in x):
                at = None
                break
            for x in n:
                at = (at + z[1] - 1) // z[1] * z[1] + z[0] * int(eval("*".join(["1"] + [str(int(k, 0)) for k in x])))
            most = max(most, z[1])
        got.add(((at + most - 1) // most * most, most) if at and not m.group(1) else None)
    return next(iter(got)) if len(got) == 1 else None


def decide(n, k, facts, form, sure, value):
    """is the word at offset k (may start before the variable) of the name an address: (True / False / None, why). form: `array`,
    `pointer` or None for a name whose type can be both; sure: the word surely belongs to the variable; value: retail's four bytes"""
    at = facts.debug(n)
    if at and k >= 0:
        if facts.exe.is_address(at[0], at[1] + k):
            return True, "relocation table"
        if facts.exe.read(at[0], at[1] + k, 4) == value:
            return False, "relocation table, same value"
    t, c = named_type(n)[0], facts.shape(n)
    if c and k >= 0 and sure and (t == "class" and k < c[0] or form == "array") and c[1].get(k % c[0]) is not None:
        return c[1][k % c[0]], "PDB class"
    if n in facts.numbers and sure and 0 <= k < facts.said[n]:
        return False, "declared numbers"
    if form == "pointer":
        return True, "declared a pointer"
    if t == "pointer":
        return True, "type"
    if sure and (t == "number" or t == "numbers or pointer" and form == "array"):
        return False, "type"
    return None, ""


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("exe", "root", "rows", "self", "objdir", "coff", "uses", "alias", "vft", "cut", "open", "libnames", "dropped", "out"):
        ap.add_argument("--" + x, required=True)
    ap.add_argument("--loose", action="append", default=[])
    ap.add_argument("--pdb", action="append", default=[])
    ap.add_argument("--pdb-exe")
    ap.add_argument("--vars")
    ap.add_argument("--unreached")
    ap.add_argument("--layouts")
    ap.add_argument("--jobs", type=int, default=2)
    a = ap.parse_args()
    tsv = lambda p: [l.split("\t") for l in open(p, encoding="utf-8").read().splitlines()[1:]]
    drop = set(open(a.dropped).read().split())
    objs = [o for o in U.setup(a.objdir, a.rows, a.self, a.exe, None) if o not in drop]
    pe, slf = G["pe"], G["self"]
    G["cut"] = {(q[0], q[1]) for q in tsv(f"{a.cut}/cut.tsv")}
    opn = {q[0] for q in tsv(a.open)}
    N = {q[0]: int(q[3], 16) for q in tsv(f"{a.alias}/names_alias.tsv") if q[2] == "data" and q[0] in opn}
    V = {q[0]: (int(q[1], 16), int(q[2])) for q in tsv(f"{a.vars}/vars.tsv")} if a.vars else {}
    here = {(q[2], int(q[4]), int(q[5])): q[0] for q in tsv(f"{a.vars}/local.tsv")} if a.vars else {}
    N.update({n: x for n, (x, _) in V.items()})
    lay = Layouts(a.layouts)
    ids = {n: x for x, (_, _, n, k) in lay.at.items() if k == "guid" and n in opn and n not in N}
    N.update(ids)
    R = []
    with mp.get_context("fork").Pool(a.jobs) as p:
        for r in p.imap(refs, objs, chunksize=200):
            for x in r:                                  # a use of a variable that was taken out: it is a reference now
                n = x[1] if x[3] == 2 and x[1] in V else here.get((x[6], x[7], x[8]))
                R.append((x[0], n, "extern", 2, x[4], 0, x[6], 0, 0, x[9], x[10]) if n else x)
    data = next(s for s in pe.secs if s[0] == ".data")
    ZERO, END = data[1] + data[3], max(s[1] + max(s[2], s[3]) for s in pe.secs)
    inimage = lambda w: w is not None and pe.base <= w < END
    part = lambda x: 2 if pe.region(x) == ".data" and x >= ZERO else 3 if pe.region(x) == ".text" and lay.holds(x) else {".rdata": 0, ".data": 1, "_PDATA": 4}.get(pe.region(x))
    facts = Facts(a.pdb, a.pdb_exe, a.root)
    # facts about the address
    read, unread, dark, discounted = collections.defaultdict(set), collections.Counter(), set(), set()
    if a.unreached:
        dark = {(q[0], q[1]) for q in tsv(a.unreached)}
    for l in open(a.uses, encoding="utf-8"):
        q = l.rstrip("\n").split("\t")
        if q[0] in N and q[1] not in drop and (q[1], q[8]) not in G["cut"]:
            if q[3] == "none" or q[6].startswith("?"):
                if (q[1], q[8]) in dark:
                    discounted.add((q[0], q[1], q[8]))
                    continue
                unread[q[0]] += int(q[7]) if q[3] == "none" else 1
            else:
                read[q[0]].add(q[1])
    fact, pos = collections.defaultdict(list), collections.defaultdict(list)
    for n in N:
        if len(read[n]) > 1:
            fact[n].append("%d objects" % len(read[n]))
        for i, d in enumerate(facts.var(n)):
            for seg, off in d:
                pos[(i, seg)].append((off, N[n], n))
    for v in pos.values():
        v.sort()
        for i, (o, x, n) in enumerate(v):
            if any(m != n and p != o and abs(p - o) < 0x400 and y - x == p - o for p, y, m in v[max(0, i - 6):i + 7]) and "neighbour" not in fact[n]:
                fact[n].append("neighbour")
    for n in N:
        at = facts.debug(n)
        x = facts.exe.read(*at, facts.size(n)) if at else None
        if x and x == pe.read(N[n], len(x)) and len(set(x)) >= 4:
            fact[n].append("first value")
    for n in ids:
        fact[n].append("vendor object")
    # what else has an address: variables of objects, tables, everything the code uses
    ext, sel, first = collections.defaultdict(dict), {}, {}
    home = {r: o for o, rs in G["covers"].items() for r in rs if o not in drop}
    homes = set(home.values())
    for l in open(a.coff, encoding="latin-1"):
        q = l.split("\t", 6)
        if q[1] == "D" and q[0] in homes and q[3].startswith(".text"):
            ext[q[0]][L.blank(q[2])] = q[2]
        elif q[1] == "D" and q[3].startswith((".data", ".bss", ".rdata")) and not q[2].startswith("??_") and q[2] not in V:
            sel[(q[0], q[2])] = q[4]
            if q[0] in homes:
                first.setdefault(q[2], q[0])
    places = collections.defaultdict(set)                # name of an object's variable -> the retail addresses of its uses
    own, most, objof = collections.defaultdict(set), collections.defaultdict(int), {}
    far = collections.defaultdict(set)
    for t, s, where, scl, add, size, o, sec, val, use, start in R:
        if where in (".data", ".bss", "common") and pe.region(t) == ".data" or where.startswith(".rdata") and (o, s) in sel:
            own[t].add((o, s, scl, size, sec, val, where))
            if scl == 2:
                places[s].add(t)
        if where == "extern" and s in first and s not in N:                                 # the variable of another object
            places[s].add(t)
            o = first[s]
            b = objof[o] = objof.get(o) or L.Obj(open(f"{a.objdir}/{o}.obj", "rb").read())
            y = next(y for y in b.syms.values() if y[0] == s and y[1] > 0)
            own[t].add((o, s, 2, width(b, y), y[1], y[2], b.secs[y[1] - 1][0].rstrip(b"\0").decode()))
        if where == "extern" and s in N and 0 <= add < 0x20000:
            most[s] = max(most[s], add)
            far[s].add((add, start, use))
    stored, locs = rtti.stored(pe), rtti.tables(pe)[1]
    base = sorted({r[0] for r in R} | stored | {t - 4 for t in locs} | rtti.descriptors(pe) | set(N.values()) | set(lay.at))

    def after(x):
        i = bisect.bisect_right(base, x)
        return base[i] if i < len(base) else x + 4
    owned = sorted((t, t + max(v[3] for v in x)) for t, x in own.items())
    forms = {n: facts.form(n, most[n], read[n]) for n in N}
    size = collections.defaultdict(int)                  # address -> size of a variable that was taken out
    for x, z in V.values():
        size[x] = max(size[x], z)
    pdbsize = collections.defaultdict(set)
    for n in N:
        if facts.size(n):
            pdbsize[N[n]].add(facts.size(n))
    bad_tables = {q[0] for q in tsv(f"{a.cut}/tables_open.tsv")}
    table = {}
    for q in tsv(f"{a.vft}/vft_names.tsv"):
        if " " not in q[1] and q[1] and q[0] not in bad_tables:
            table.setdefault(int(q[1], 16), q[0])
    for q in tsv(f"{a.cut}/tables_written.tsv"):
        if q[0].startswith("__lkvft_"):
            table.setdefault(int(q[1], 16), q[0])
    slots = {int(q[-1].split(" slot ")[1][:8], 16): q[0] for q in tsv(a.libnames) if q[2] == "resolved" and q[0].startswith("__imp_") and " slot " in q[-1]}
    claims = {"%08x" % t: c["symbol"] for t, c in L.library_claims(a.root).items()}
    libs = {q[0] for q in tsv(a.libnames) if q[2] == "resolved"} | {s[0] for p in a.loose for s in L.Obj(open(p, "rb").read()).syms.values() if s[1] > 0 and s[3] == 2}
    unique = collections.Counter(ext[o].get(L.blank(slf[r])) for r, o in home.items() if r in slf)

    def function(w):
        r = "%08x" % w
        if r in home and r in slf:
            n = ext[home[r]].get(L.blank(slf[r]))
            return n if n and unique[n] == 1 else None
        return claims[r] if claims.get(r) in libs else None

    def text(w, sure=True):
        """length with the end of a printable string at w in .rdata; not sure: a zero must stand before it, so that it is a start"""
        if pe.region(w) != ".rdata" or not sure and pe.read(w - 1, 1) != b"\0":
            return 0
        s = pe.read(w, 4096)
        for step in (1, 2):
            k = 0
            while k + step <= len(s) and s[k] and (32 <= s[k] < 127 or s[k] in (9, 10, 13)) and not any(s[k + 1:k + step]):
                k += step
            if k >= 2 * step and k + step <= len(s) and not any(s[k:k + step]):
                return k + step
        return 0

    def variable(o, sec, val, size, where, at):
        """the variable of an object has retail's first value at that address"""
        if size == 0 or at < ZERO < at + size:
            return False
        r = pe.read(at, size) if at < ZERO else b"\0" * size
        if where in (".bss", "common"):
            return not any(r)
        ob = objof[o] = objof.get(o) or L.Obj(open(f"{a.objdir}/{o}.obj", "rb").read())
        d, m = ob.data(sec)[val:val + size], set()
        for ra, si, rt in ob.relocs(sec):
            if val <= ra < val + size:
                s, w = ob.syms[si], struct.unpack("<I", r[ra - val:ra - val + 4])[0]
                add = struct.unpack_from("<I", d, ra - val)[0]
                k = G["addrs"].get(L.blank(s[0]), ())
                if s[0].startswith("??_C@"):
                    x = ob.data(s[1])
                    if pe.read(w, len(x)) != x:
                        return False
                elif not (len(k) == 1 and int(next(iter(k)), 16) + add == w):
                    return False
                m.update(range(ra - val, ra - val + 4))
        return all(i in m or d[i] == r[i] for i in range(size))

    # one decision per name
    rowset, plainwords = set(L.read_rows(a.rows)), set()  # plainwords: names whose words are all numbers
    res, why, to, span = {}, {}, {}, {}

    def whose(v):
        """the variables of objects, for a reason"""
        return " (" + ", ".join(sorted({f"{y[1]} in {y[0]}" for y in v})[:3]) + (", .." if len({y[:2] for y in v}) > 3 else "") + ")"

    def reaches(n, s):
        """the largest offset of a use for which s bytes are not enough: comparisons with the end do not count"""
        return max([add for add, start, use in far[n] if add >= s and not compares(pe, start, use)] or [min(most[n], s - 1)])

    def put(n, r, w=""):
        res[n], why[n] = r, w
    for n, x in N.items():
        i = bisect.bisect_right(owned, (x, 1 << 40)) - 1
        if n in V:
            span[n] = (x, V[n][1], "variable of an object")
            put(n, "made")
            if x in own or i >= 0 and x < owned[i][1]:
                put(n, "open", "an object still defines a variable there")
        elif x in slots:
            to[n] = slots[x]
            put(n, "alias", "import")
        elif part(x) is None:
            put(n, "open", f"address in {pe.region(x)}")
        elif unread[n] and not fact[n]:
            put(n, "open", f"{unread[n]} unreadable uses stay and no second fact")
        elif x in stored and "%08x" % (pe.u32(x) or 0) in rowset:
            to[n] = table.get(x)
            put(n, "alias" if to[n] else "open", "table" if to[n] else "start of a virtual table that has no usable name in the link")
        elif x in own:
            v = sorted(own[x])
            if part(x) == 0 and named_type(n)[0] == "number" and all(y[6].startswith(".rdata") for y in v) and len({y[1] for y in v}) > 1 and \
                    not any(inimage(pe.u32(w)) for w in range(x & ~3, x + named_type(n)[1], 4)):
                span[n] = (x, named_type(n)[1], "basic type")
                put(n, "made")
            elif any(y[2] != 2 for y in v):
                put(n, "open", "file-private variable of an object" + (", several copies" if len(v) > 1 else "") + whose(v))
            elif len({y[1] for y in v}) > 1:
                put(n, "open", "variables with different names in objects" + whose(v))
            elif len(v) > 1 and (any(sel.get((y[0], y[1])) != "2" for y in v) or len({(y[3], y[6]) for y in v}) > 1):
                put(n, "open", "several copies that are not pick-any copies of one size")
            elif len(places[v[0][1]]) > 1 and not CONSTANT.match(v[0][1]):
                put(n, "open", "retail has the variable of the object at several addresses")
            elif v[0][3] <= most[n] and not (v[0][3] == most[n] == facts.declared(n, read[n]) and all(taken(pe, start, use) for add, start, use in far[n] if add == most[n])) or (facts.size(n) or 0) > v[0][3]:
                put(n, "open", f"the variable of the object is too small: {v[0][3]} bytes, used to offset {most[n]}" + whose(v))
            elif not all(variable(y[0], y[4], y[5], y[3], y[6], x) for y in v):
                put(n, "open", "the variable of the object has another first value" + whose(v))
            else:
                to[n] = v[0][1]
                put(n, "alias", "constant that the compiler makes" if CONSTANT.match(to[n]) else "variable of an object" if len(v) == 1 else "pick-any variable of %d objects" % len(v))
        elif i >= 0 and x < owned[i][1]:
            put(n, "open", "inside a variable that an object defines" + whose(own[owned[i][0]]))
        else:
            k, t = named_type(n)
            s, src = (lay.at[x][0], KIND[lay.at[x][3]]) if x in lay.at else (facts.size(n), "PDB variable")
            if not s and k == "class":
                z = {p.classes[t] for p in facts.pdbs if t in p.classes}
                s, src = (next(iter(z)) if len(z) == 1 else None), "PDB class"
            if not s and k == "number":
                s, src = t, "basic type"
            if not s and len(pdbsize[x]) == 1:
                s, src = next(iter(pdbsize[x])), "PDB variable, other name"
            if not s and size[x] > most[n]:
                s, src = size[x], "variable of an object"
            if not s and (forms[n] == "pointer" or k == "pointer" and forms[n] != "array" and n[n.index("@@") + 3:n.index("@@") + 5] == "P6"):
                s, src = 4, "pointer"
            if not s and vertex_table(pe, n, x, after(x)):
                s, src = vertex_table(pe, n, x, after(x)), "end marker"
                plainwords.add(n)
            if not s:
                b = plain_bytes(pe, facts.bytes_class(n, read[n]), x, after(x) - x)
                if b:
                    s, src = b, "declared bytes"
                    plainwords.add(n)
            if not s and facts.pointers_only(n, read[n]):
                s, src = facts.pointers_only(n, read[n]), "declared pointers"
            if not s and facts.declared(n, read[n]) > most[n]:
                s, src = facts.declared(n, read[n]), "declared type" if n in facts.numbers else "declared array"
            if not s:
                s, src = after(x) - x, "layout"
            j, need = bisect.bisect_right(owned, (x, 1 << 40)), reaches(n, s) if s <= most[n] else 0
            if need >= s and part(x) == 2 and part(x + need) == 2:
                s, src, need = (need & ~3) + 4, "uses, zero part", 0
            if need >= s:
                put(n, "open", ("the next known variable" if src == "layout" else "the end of its type") + f" lies before an offset the code uses: {s} bytes, used to offset {need}")
            elif j < len(owned) and owned[j][0] < x + s:
                put(n, "open", "runs over a variable that an object defines")
            elif part(x + s - 1) != part(x):
                put(n, "open", "runs over the end of the section")
            elif part(x) == 4 and not (n in facts.tables and s == facts.said[n]):
                put(n, "open", f"one object at the start of the table in {pe.region(x)}: the rows have to declare the table with its number of records")
            else:
                span[n] = (x, s, src)
                put(n, "made")
    # the words inside the image; what is refused can take others with it
    word, cover, texts = {}, collections.defaultdict(list), {}
    for n, (x, s, _) in span.items():
        for w in range(x & ~3, x + s, 4) if part(x) != 2 else ():
            if inimage(pe.u32(w)):
                cover[w].append(n)
    for w, ns in cover.items():
        if len(ns) > 1:                                  # a type from a PDB counts before one from a name alone
            ns = [n for n in ns if span[n][2] == "PDB variable"] or ns
        d = [lay.word(w)] if lay.word(w) else \
            [(False, span[n][2]) if n in plainwords and w >= N[n] else (True, span[n][2]) if span[n][2] == "declared pointers" and w >= N[n] else
             decide(n, w - N[n], facts, forms[n], span[n][2] != "layout" or w - N[n] <= most[n], pe.read(w, 4)) for n in ns]
        yes = {v for v, _ in d if v is not None}
        word[w] = (next(iter(yes)) if len(yes) == 1 else None, next((y for v, y in d if v is not None), "") if len(yes) < 2 else "names disagree")
    loose = lambda w: w in cover and all(span[n][2] == "layout" and w - N[n] > most[n] for n in cover[w])
    near = {}                                            # word -> the address words of the same variables
    for n in span:
        ws = [w for w in range(N[n] & ~3, N[n] + span[n][1], 4) if w in word and word[w][0]]
        for w in ws:
            near.setdefault(w, set()).update(ws)
    aliased = {N[n]: to[n] for n in sorted(N) if res[n] == "alias"}

    blockof, whole, tables = {}, {}, stored | locs       # address in a block -> (start, size, its address words); block start -> does each of them lead somewhere

    def object_at(w, v):
        """the object of a class that a pointer of a named variable leads to: the type is in the variable's name, the PDB has the class, and it ends
        exactly where the next known thing starts"""
        for n in cover.get(w, ()):
            u = re.search(r"@@[0-4]([PQ][AB])?[PQ][AB][UV]((?:[A-Za-z_]\w*@)+)@", n)
            row = u and u.group(1) and (most[n] or any("array" in y[1] for d in facts.var(n) for y in d.values()) or facts.declared(n, read[n]))
            c = facts.of_class("::".join(u.group(2).split("@")[:-1][::-1])) if row or u and not u.group(1) and forms[n] == "pointer" else None
            e = min([after(v)] + [x for x in map(pe.u32, near.get(w, ())) if x > v]) - v
            if c and c[0] == e and all(c[1].get(k) is not None for k in range(0, e, 4)):
                return v, e, [v + k for k in sorted(c[1]) if c[1][k]]

    def class_table(w, v):
        """a virtual table that has no name in the link: from its start (type information, or a constructor stores it, or the object's declared first word)
        to the first word that is no code address, or to the next table"""
        k = 0
        if part(v) in (0, 1) and (v in tables or word.get(w, (0, 0))[1] == "declared pointers"):
            while pe.region(pe.u32(v + 4 * k) or 0) == ".text" and (not k or v + 4 * k not in tables):
                k += 1
        return (v, 4 * k, [v + 4 * i for i in range(k)]) if k else None

    def block(w, v):
        """is there data without a name at v whose words are all known, and does each address in it lead somewhere"""
        x = lay.holds(v)
        b = (x, lay.at[x][0], [x + p for p in sorted(lay.at[x][1])]) if x is not None else object_at(w, v) or class_table(w, v)
        if not b or part(b[0]) is None or any(e > b[0] and s < b[0] + b[1] for s, e in owned[max(0, bisect.bisect_left(owned, (b[0],)) - 1):][:3]):
            return False
        if b[0] not in whole:
            whole[b[0]] = True
            whole[b[0]] = all(target(p) for p in b[2])
        blockof[v] = b
        return whole[b[0]]

    def target(w):
        """(name, addend), or (`text`, `bytes` or `block`, address) for data without a name, for the address stored at w"""
        v = pe.u32(w)
        f = function(v) if pe.region(v) == ".text" else table.get(v) or aliased.get(v)
        if f:
            return f, 0
        i = bisect.bisect_right(starts, (v, "\x7f")) - 1
        for x, n in starts[max(0, i - 8):i + 1][::-1]:
            if x == v or x < v < x + span[n][1] and not loose(w):
                return n, v - x
        if text(v, not loose(w)):
            return "text", v
        if not loose(w) and block(w, v):
            return "block", v
        # an empty string: a zero byte, and every other address in the variable is one of a string
        others = [x for x in near.get(w, ()) if pe.read(pe.u32(x), 1) != b"\0"]
        if pe.region(v) == ".rdata" and pe.read(v, 1) == b"\0" and others and all(text(pe.u32(x)) for x in others):
            return "text", v
        return ("bytes", v) if not loose(w) and plain_to(v) else None

    def plain_to(v):
        """length of the bytes at v up to the next known thing, if no word of them can be an address and no object has a variable there"""
        e, i = after(v), bisect.bisect_right(owned, (v, 1 << 40)) - 1
        if part(v) not in (0, 1) or part(e - 1) != part(v) or not 4 <= e - v <= 0x1000 or i >= 0 and v < owned[i][1] or i + 1 < len(owned) and owned[i + 1][0] < e:
            return 0
        return 0 if any(inimage(pe.u32(w)) for w in range(v & ~3, e, 4)) else e - v
    where = lambda w, n: f" (word at {w:08x}, offset {w - N[n]:x}, behind the last offset used {most[n]:x})" if w - N[n] > most[n] else f" (word at {w:08x}, offset {w - N[n]:x})"
    while True:
        whole.clear()
        starts = sorted((span[n][0], n) for n in span if res[n] == "made")
        out = {}
        for w, ns in cover.items():
            r = None
            if word[w][0] is None:
                r = "a word inside the image that is neither proven an address nor a number"
            elif word[w][0]:
                r = None if target(w) else "points at something that has no name in the link"
            for n in ns if r else ():
                if res[n] == "made":
                    out.setdefault(n, r + where(w, n))
        if not out:
            break
        for n, r in out.items():
            put(n, "open", r)
    lost = [n for n in V if res[n] != "made"]
    if lost:                                             # the objects have no definition any more
        sys.exit("taken out of the objects and not made: " + "; ".join(f"{n}: {why[n]}" for n in lost[:10]))
    made = [n for n in span if res[n] == "made"]
    use = {w for n in made if part(N[n]) != 2 for w in range(N[n] & ~3, N[n] + span[n][1], 4)}
    rel = {w: target(w) for w in cover if w in use and word[w][0]}
    blocks, todo = set(), list(rel.values())
    while todo:
        t = todo.pop()
        if t and t[0] in ("text", "bytes"):
            texts[t[1]] = text(t[1]) or 2 if t[0] == "text" else plain_to(t[1])
        elif t and t[0] == "block" and blockof[t[1]][0] not in blocks:
            x, s, ps = blockof[t[1]]
            blocks.add(x)
            texts[x] = s
            for q in ps:
                rel[q] = rel.get(q) or target(q)
                todo.append(rel[q])
    if not all(rel.values()):
        sys.exit("an address of a block leads nowhere: " + " ".join("%08x" % w for w in rel if not rel[w]))
    filled = use | {w for x, k in texts.items() for w in range(x & ~3, x + k, 4)}
    # the sections
    lo, hi, parts, gaps = {}, {}, [], []
    for x, e in [(N[n], N[n] + span[n][1]) for n in made] + [(x, x + k) for x, k in texts.items()]:
        k = part(x)
        lo[k], hi[k] = min(lo.get(k, x), x), max(hi.get(k, 0), e)
    lo = {k: x & ~15 for k, x in lo.items()}
    ks = sorted(lo)
    num = {k: i for i, k in enumerate(ks)}
    for k in ks:
        size = (hi[k] - lo[k] + 3) & ~3
        if k == 2:
            parts.append(PARTS[k] + (size, []))
            continue
        d, rs, run = bytearray(pe.read(lo[k], size)), [], None
        for w in range(lo[k], lo[k] + size, 4):
            if w in rel:
                t = rel[w]
                rs.append((w - lo[k], num[part(t[1])], t[1] - lo[part(t[1])]) if t[0] in ("text", "bytes", "block") else (w - lo[k], t[0], t[1]))
            elif w not in filled and inimage(pe.u32(w)):
                d[w - lo[k]:w - lo[k] + 4] = b"\0\0\0\0"
                if run and run[0] + 4 * run[1] == w:
                    run[1] += 1
                else:
                    run = [w, 1]
                    gaps.append(run)
        parts.append(PARTS[k] + (bytes(d), rs))
    os.makedirs(a.out, exist_ok=True)
    made.sort(key=lambda n: (N[n], n))
    open(f"{a.out}/data.obj", "wb").write(coffedit.image(parts, [(n, num[part(N[n])], N[n] - lo[part(N[n])]) for n in made]))
    zeroed = {w + 4 * i for w, c in gaps for i in range(c)}
    begin, reach, between = [N[n] for n in made], [], []
    for n in made:
        reach.append(max(reach[-1] if reach else 0, N[n] + span[n][1]))
    for t, s, sort, scl, add, size, o, sec, val, u, _ in R:
        if sort == "extern" and res.get(s) == "made":
            i = bisect.bisect_right(begin, t + add) - 1
            if i < 0 or t + add >= reach[i]:
                between.append((o, "%08x" % u, s, "%x" % add, "zero in the build, not in retail" if (t + add) & ~3 in zeroed else "retail's value"))
    with open(f"{a.out}/discounted.tsv", "w", encoding="utf-8") as f:
        f.write("name\tobject\tfunction\n")
        f.writelines("\t".join(x) + "\n" for x in sorted(discounted) if res.get(x[0]) in ("made", "alias"))
    with open(f"{a.out}/gaps.tsv", "w", encoding="utf-8") as f:
        f.write("address\twords\tname_before\tname_after\n")
        for w, c in gaps:
            i = bisect.bisect_right(begin, w)
            f.write("%08x\t%d\t%s\t%s\n" % (w, c, made[i - 1] if i else "", made[i] if i < len(made) else ""))
    with open(f"{a.out}/gap_uses.tsv", "w", encoding="utf-8") as f:
        f.write("object\tuse\tname\toffset\tword\n")
        f.writelines("\t".join(x) + "\n" for x in between)
    with open(f"{a.out}/words.tsv", "w", encoding="utf-8") as f:
        f.write("address\tword\twhy\tto\toffset\tnames\n")
        for w in sorted(cover):
            t = rel.get(w)
            f.write("\t".join(("%08x" % w, {True: "address", False: "number", None: "undecided"}[word[w][0]], word[w][1], t[0] if t else "", "%x" % t[1] if t else "",
                               " ".join(cover[w]))) + "\n")
        for w in sorted(set(rel) - set(cover)):
            f.write("%08x\taddress\tblock\t%s\t%x\t\n" % (w, rel[w][0], rel[w][1]))
    with open(f"{a.out}/names.tsv", "w", encoding="utf-8") as f:
        f.write("name\tresult\taddress\tsection\tsize\tsize_from\tfacts\talias_of\treason\n")
        for n in sorted(N, key=lambda n: (N[n], n)):
            k, s = part(N[n]), span.get(n)
            f.write("\t".join((n, res[n], "%08x" % N[n], PARTS[k][0] if k is not None else "", str(s[1]) if s else "", s[2] if s else "", ", ".join(fact[n]),
                               to.get(n) or "", why[n])) + "\n")
    al = open(f"{a.cut}/alias.rsp", encoding="utf-8").read()
    # link.exe does not search the libraries for the default of a weak name, and says nothing: an import needs a use of its own (/INCLUDE)
    open(f"{a.out}/alias.rsp", "w", encoding="utf-8").write(al + "".join(f"/ALTERNATENAME:{n}={to[n]}\n" for n in sorted(N) if res[n] == "alias") +
                                                            "".join(f"/INCLUDE:{y}\n" for y in sorted({to[n] for n in N if res[n] == "alias" and to[n].startswith("__imp_")})))
    open(f"{a.out}/objs.txt", "w").write(open(f"{a.vars or a.cut}/objs.txt").read() + f"{a.out}/data.obj\n")
    count = lambda x: ", ".join(f"{k} {v}" for k, v in collections.Counter(x).most_common())
    print(f"open data names {len(set(N) - set(V))}: {count(r for n, r in res.items() if n not in V)}; with a second fact {sum(bool(fact[n]) for n in N if n not in V)}; variables taken out of objects {len(V)}")
    print(f"  made, size from: {count(span[n][2] for n in made)}")
    print("  sections: " + ", ".join(f"{PARTS[k][0]} {sum(part(N[n]) == k for n in made)} names in {hi[k] - lo[k]} bytes" for k in ks))
    print("  alias of: " + count(re.sub(r"\d+", "N", why[n]) for n in N if res[n] == "alias"))
    for k, v in collections.Counter(re.sub(r"\d+", "N", re.sub(r" \(.*|: .*", "", why[n])) for n in N if res[n] == "open").most_common():
        print(f"  open {v}: {k}")
    print(f"words inside the image, in all names looked at: address {sum(v[0] is True for v in word.values())}, number {sum(v[0] is False for v in word.values())}, "
          f"undecided {sum(v[0] is None for v in word.values())}; relocations in data.obj {len(rel)}, of them to text {sum(t[0] == 'text' for t in rel.values())}, to bytes without a name {sum(t[0] == 'bytes' for t in rel.values())}, "
          f"to blocks without a name {sum(t[0] == 'block' for t in rel.values())} ({len(blocks)} blocks)")
    inside, names7, starts7 = set(), rtti.tables(pe), rtti.stored(pe)
    for t in names7[1] | {t for t in starts7 if pe.region(pe.u32(t) or 0) == ".text"}:                      # class tables with their locator word
        inside.add(t - 4)
        while pe.region(pe.u32(t) or 0) == ".text":
            inside.add(t)
            t += 4
    toward = collections.Counter("class tables" if w in inside else "to " + pe.region(pe.u32(w)) if pe.region(pe.u32(w)) else "to the headers" for w in zeroed)
    print("gap words set to zero, by kind: " + count(toward.elements()))
    print(f"gap words set to zero {len(zeroed)}: " + ", ".join(f"{PARTS[k][0]} {sum(part(w) == k for w in zeroed)}" for k in ks if k < 2) +
          f"; uses that reach between the names {len(between)}, to a word that is zero in the build and not in retail {sum(x[4].startswith('zero') for x in between)}")


if __name__ == "__main__":
    main()
