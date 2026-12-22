#!/usr/bin/env python3
"""Retail's own virtual tables, read from the run-time type information in the exe.
tables(pe) -> ({'??_7<class>6B@' or '??_7<class>6B<base>@': address}, set of all table addresses that carry a locator).
A name is given only when it is certain: one class descriptor, one table of that class at the base's offset. The unnamed form
(`6B@`) is the table at offset 0 of a class that has just one."""
import collections
import re
import struct


def stored(pe):
    """Data addresses that an instruction `mov dword ptr [reg+d], imm32` (C7 /0) writes into an object. Every table with type information
    is stored that way and no word inside one is (store_check), so a stored address is where a table starts."""
    out = set()
    for nm, lo, vs, rs, rp in pe.secs:
        if nm != ".text":
            continue
        b = pe.b[rp:rp + rs]
        i = b.find(b"\xc7")
        while i >= 0:
            m = b[i + 1] if i + 12 < len(b) else 0xFF
            md, rm = m >> 6, m & 7
            if not m & 0x38 and md != 3:
                k = 2 + (rm == 4) + (4 if md == 0 and (rm == 5 or rm == 4 and b[i + 2] & 7 == 5) else (0, 1, 4)[md])
                v = struct.unpack_from("<I", b, i + k)[0]
                if pe.region(v) in (".rdata", ".data"):
                    out.add(v)
            i = b.find(b"\xc7", i + 1)
    return out


def store_check(pe, starts, st):
    """(tables with type information, how many are stored, code words behind their first slot, how many of those words are stored)"""
    n = bad = 0
    for t in starts:
        k = 1
        while pe.region(pe.u32(t + 4 * k) or 0) == ".text" and t + 4 * k not in starts:
            n += 1
            bad += t + 4 * k in st
            k += 1
    return len(starts), len(set(starts) & st), n, bad


def length(pe, t, starts, known):
    """Slots of retail's table at t: it ends before the next known table or at the first word that is not the address of a landed row
    (known: set of addresses; every call target in the objects is one)."""
    k = 0
    while (pe.u32(t + 4 * k) or 0) in known and (k == 0 or t + 4 * k not in starts):
        k += 1
    return k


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


def descriptors(pe):
    """addresses of the type descriptors (`type_info` objects that the compiler makes: table, 0, name). No variable reaches over one"""
    out = collections.Counter()
    for nm, lo, vs, rs, rp in pe.secs:
        if nm in (".rdata", ".data"):
            for m in re.finditer(rb"\.\?A[VUWTP][^\x00]{1,2000}?@@\x00", pe.b[rp:rp + rs]):
                t = lo + m.start() - 8
                if t % 4 == 0 and pe.u32(t + 4) == 0:
                    out[t] = pe.u32(t)
    head = collections.Counter(out.values()).most_common(1)
    return {t for t, v in out.items() if v == head[0][0]} if head else set()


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
