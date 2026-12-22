#!/usr/bin/env python3
"""Retail's own virtual tables, read from the run-time type information in the exe.
tables(pe) -> ({'??_7<class>6B@' or '??_7<class>6B<base>@': address}, set of all table addresses that carry a locator).
A name is given only when it is certain: one class descriptor, one table of that class at the base's offset. The unnamed form
(`6B@`) is the table at offset 0 of a class that has just one."""
import collections
import re
import struct


def tables(pe):
    secs = [(lo, pe.b[rp:rp + rs]) for nm, lo, vs, rs, rp in pe.secs if nm in (".rdata", ".data")]
    td = collections.defaultdict(list)
    for lo, b in secs:
        for m in re.finditer(rb"\.\?A[VU]([^\x00]{1,2000}?@@)\x00", b):
            td[m.group(1).decode("latin-1")].append(lo + m.start() - 8)
    tds = {v: n for n, L in td.items() for v in L}
    col = {}                                        # locator address -> (class, offset, hierarchy)
    for lo, b in secs:
        n = len(b) // 4
        w = struct.unpack("<%dI" % n, b[:4 * n])
        for i in range(n - 4):
            if w[i] == 0 and w[i + 3] in tds and w[i + 1] < 0x10000 and pe.region(w[i + 4]):
                col[lo + 4 * i] = (tds[w[i + 3]], w[i + 1], w[i + 4])
    vft = collections.defaultdict(list)             # (class, offset) -> [table]
    starts = set()
    for lo, b in secs:
        n = len(b) // 4
        w = struct.unpack("<%dI" % n, b[:4 * n])
        for i in range(n - 1):
            c = col.get(w[i])
            if c and pe.region(w[i + 1]) == ".text":
                vft[c[:2]].append((lo + 4 * i + 4, c[2]))
                starts.add(lo + 4 * i + 4)
    byc = collections.defaultdict(dict)
    for (cls, off), L in vft.items():
        byc[cls][off] = L
    names = {}
    for cls, t in byc.items():
        if len(td[cls]) != 1 or any(len(L) != 1 for L in t.values()):
            continue
        if list(t) == [0]:
            names[f"??_7{cls}6B@"] = t[0][0][0]
            continue
        chd = t[min(t)][0][1]
        nb, arr = pe.u32(chd + 8), pe.u32(chd + 12)
        at = collections.defaultdict(set)
        for k in range(nb or 0):
            d = pe.u32(arr + 4 * k)
            tdp, md, pd = pe.u32(d), pe.u32(d + 8), pe.u32(d + 12)
            if tdp in tds and pd == 0xFFFFFFFF and k:
                at[tds[tdp]].add(md)
        for b, o in at.items():
            if len(o) == 1 and next(iter(o)) in t:
                names[f"??_7{cls}6B{b}@"] = t[next(iter(o))][0][0]
    return names, starts


def expand(name):
    """`??_7CSprite@NUISystem@@6BCActionParam@1@@` -> the same with the back-reference digit written out (`..CActionParam@NUISystem@@@`),
    the form tables() uses. Names with templates are left alone (their back-references need a full demangler)."""
    m = re.match(r"\?\?_7([^?$]+)@@6B([^?$]+)@$", name)
    if not m or not re.search(r"(^|@)\d(@|$)", m.group(2)):
        return name
    seen = []
    for x in m.group(1).split("@"):
        if x not in seen:
            seen.append(x)
    out = []
    for x in re.findall(r"\d|[^@]+@|@", m.group(2)):
        if x.isdigit():
            if int(x) >= len(seen):
                return name
            out.append(seen[int(x)] + "@")
        else:
            out.append(x)
            if x != "@" and x[:-1] not in seen:
                seen.append(x[:-1])
    return f"??_7{m.group(1)}@@6B{''.join(out)}@"
