#!/usr/bin/env python3
"""open_report.py --before <LINK_OPEN_NOW.tsv> --alias <alias folder> --cut <folder of gen_cut.py> --data <folder of gen_data.py>
                  --reach <folder of gen_reach.py> --libnames names.tsv --link <folder of check_link.py on the finished objects> --out <folder>
                  [--tables <list of tables whose copy was open: table, address, reason>]
                  [--coff coff.tsv] [--uses uses.tsv] [--kits <folder of kits> ...] [--inflight <list of addresses> ...] [--claims COORDINATION_CLAIMS.tsv] [--known <list>]
Says for every name of the list `before` what became of it in the build copy, and lists what is still open. Names, addresses and objects only: both files can be committed.
LINK_CLOSED.tsv  name, reason_before, how (one or more of: bound by address / alias / library / data object / defined / function cut / trapped / no object has the name any more: a kit respelled it, proven by --coff),
                 bound_to (`retail address=name`, for bound uses; the address for data), bound_uses, unreached_functions (`object:function` of every
                 use that nothing reaches)
LINK_STILL_OPEN.tsv  name, reason, retail_address, reached_uses, path (`object:function` from a landed row to the use), to_do,
                 rows (`def`: the objects that the reason names, `use`: the rows that use the name, from --uses),
                 kit (what is under way for the name; `none` is work that nobody has):
                   `<kit> respells n of m`     the kit's RENAME.tsv takes the name out of n of the m rows that use it
                   `<kit> edits the definition`  the kit holds another text than --root for an object that the reason names
                   the note of --known         lines `name or address or first-last address <tab> note`: what a lane has announced
                 claimed_by (who has one of the rows, by the --inflight lists, whose file name is the lane, and by --claims: the last line of an account for
                 the row decides by its status)
LINK_TABLES_NOW.tsv (--tables)  table, reason_before, result, stores: for a name with several addresses where the stores at each address go
A name that is closed without an explanation is an error, and so is a table of --tables that is reached and neither right nor written."""
import argparse
import collections
import glob
import os
import re
import sys

TODO = (
    ("too small", "the object named in the reason declares the variable too small: declare it with its real type there"),
    ("another first value", "the object named in the reason gives the variable a wrong first value: correct it there, or make it `extern`"),
    ("inside a variable", "as the variable around it: see the name at its start"),
    ("different names", "the objects named in the reason define one variable under several names or sizes: agree on one"),
    ("file-private", "the object named in the reason holds the variable as `static`: rows need one spelling of it"),
    ("neither proven", "say what the word is: size of the table, or the type of the element"),
    ("no name in the link", "name what the word points at"),
    ("next known variable", "find the size: another name of the rows stands inside the variable"),
    ("end of its type", "the type is too small for the offsets the code uses"),
    ("runs over", "the variable at the end is another one: correct one of the two sizes"),
    ("_PDATA", "the section _PDATA of the exe is not made by gen_data.py"),
)
OTHER = {
    "??1CMediaPosition@@UAE@XZ": "row 00caefb0 is this function: give the row the name",
}
VENDOR = "a library defines it: gen_layouts.py must prove the member (see <layouts>.refused) or gen_vendor_objs.py must take it"


def suffix(p):
    """the address at the end of a source file's name, else None"""
    m = re.search(r"_([0-9a-fA-F]{8})\.(?:cpp|c)$", p)
    return m and m.group(1).lower()


def pending(folders, root):
    """({name: {kit: rows in which the kit replaces the name}}, {row: kits with another text than the tree's for it})"""
    names, rows = collections.defaultdict(lambda: collections.defaultdict(set)), collections.defaultdict(set)
    for d in sorted(k for f in folders for k in glob.glob(f"{f}/*/")):
        kit = os.path.basename(d.rstrip("/"))
        if os.path.exists(d + "RENAME.tsv"):
            for q in (l.split("\t") for l in open(d + "RENAME.tsv", encoding="utf-8", errors="replace").read().splitlines()):
                if len(q) > 2 and re.fullmatch(r"[0-9a-fA-F]{8}", q[2]) and q[0] != q[1]:
                    names[q[0]][kit].add(q[2].lower())
        for at, _, fs in os.walk(d + "stage/rebuild/src"):
            for x in fs:
                new, old = f"{at}/{x}", root + "/" + os.path.relpath(f"{at}/{x}", d + "stage")
                if suffix(x) and not (os.path.exists(old) and open(old, "rb").read() == open(new, "rb").read()):
                    rows[suffix(x)].add(kit)
    return names, rows


def lanes(inflight, claims):
    """{row: who has it}"""
    out = collections.defaultdict(set)
    for p in inflight:
        for l in open(p, encoding="utf-8", errors="replace"):
            q = l.split()
            if q and re.fullmatch(r"[0-9a-fA-F]{8}", q[0]):
                out[q[0].lower()].add(q[1] if len(q) == 2 else os.path.basename(p).rsplit(".", 1)[0])
    last = {}
    for l in open(claims, encoding="utf-8", errors="replace").read().splitlines()[1:] if claims else ():
        q = l.split("\t")
        for r in re.findall(r"\b[0-9a-f]{8}\b", q[2].lower()) if len(q) > 4 else ():
            last[(r, q[1])] = q
    for (r, who), q in last.items():
        if q[4] in ("claimed", "active", "granted", "reserved"):
            out[r].add(f"account {who}: " + (q[5].split(":")[0][:40] if len(q) > 5 else ""))
    return out


def announced(p):
    """a function (name, address) -> note"""
    exact, spans = {}, []
    for l in open(p, encoding="utf-8").read().splitlines() if p else ():
        k, _, note = l.partition("\t")
        m = re.fullmatch(r"([0-9a-f]{8})(?:-([0-9a-f]{8}))?", k)
        if m:
            spans.append((int(m.group(1), 16), int(m.group(2) or m.group(1), 16), note))
        elif note:
            exact[k] = note
    return lambda n, t: exact.get(n) or next((x for lo, hi, x in spans if t and lo <= int(t, 16) <= hi), None)


def respelled(coff, names):
    """those of names that no object of the snapshot defines or uses (coff.tsv lists every external and static symbol); without the list none"""
    if not coff or not names:
        return set()
    seen = {q[2] for q in (l.rstrip("\n").split("\t", 3) for l in open(coff, encoding="utf-8", errors="replace")) if len(q) > 2}
    return names - seen


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("before", "alias", "cut", "data", "reach", "libnames", "link", "out"):
        ap.add_argument("--" + x, required=True)
    ap.add_argument("--tables")
    ap.add_argument("--coff")
    ap.add_argument("--uses")
    ap.add_argument("--root", default=".")
    ap.add_argument("--kits", action="append", default=[])
    ap.add_argument("--inflight", action="append", default=[])
    ap.add_argument("--claims")
    ap.add_argument("--known")
    a = ap.parse_args()
    tsv = lambda p: [l.split("\t") for l in open(p, encoding="utf-8").read().splitlines()[1:]]
    before = {q[0]: q[2] for q in tsv(a.before)}
    now = {q[0] for q in tsv(f"{a.link}/open.tsv")}
    how, to, uses, dead = (collections.defaultdict(set) for _ in range(4))
    for q in tsv(f"{a.cut}/moved.tsv"):
        if q[4] in before and q[3] and q[3] != q[4]:
            how[q[4]].add("bound by address")
            to[q[4]].add(f"{q[5]}={q[3]}")
            uses[q[4]].add(tuple(q[:3]))
    for q in tsv(f"{a.alias}/names_alias.tsv"):
        if q[2] == "alias":
            how[q[0]].add("alias")
            to[q[0]].add(f"{q[3]}={q[4]}")
    how_ = {q[0] for q in tsv(a.libnames) if q[2] == "resolved"}
    D = {q[0]: q for q in tsv(f"{a.data}/names.tsv")}
    for n in before:
        if n in how_:
            how[n].add("library")
        if n in D and D[n][1] != "open":
            how[n].add("data object" if D[n][1] == "made" else "alias")
            to[n].add(D[n][2] + ("=" + D[n][7] if D[n][7] else ""))
    for q in tsv(f"{a.reach}/closed.tsv"):
        for x in q[2].split(", "):
            f, k = x.rsplit(" ", 1)
            how[q[0]].add("function cut" if k == "cut" else k)
            dead[q[0]].add(f)
    for q in tsv(f"{a.data}/discounted.tsv"):
        dead[q[0]].add(q[1] + ":" + q[2])
    made = set()
    left = [n for n in before if n not in now and not how[n]]
    for p in open(f"{a.reach}/objs.txt").read().split() if left else ():
        b = open(p, "rb").read()
        made |= {n for n in left if n.encode("latin-1") in b}
    for n in left:
        if n in made:
            how[n].add("defined")
    gone = respelled(a.coff, {n for n in left if not how[n]})
    for n in gone:
        how[n].add("no object has the name any more")
    os.makedirs(a.out, exist_ok=True)
    bad = [n for n in before if n not in now and not how[n]]
    with open(f"{a.out}/LINK_CLOSED.tsv", "w", encoding="utf-8") as f:
        f.write("name\treason_before\thow\tbound_to\tbound_uses\tunreached_functions\n")
        for n in sorted(set(before) - now):
            f.write("\t".join((n, before[n], " + ".join(sorted(how[n])), " ".join(sorted(to[n])), str(len(uses[n]) or ""), ", ".join(sorted(dead[n])))) + "\n")
    by = collections.defaultdict(set)
    for q in tsv(a.uses) if a.uses else ():
        by[q[0]].add(q[2] or q[1])
    (respelt, edited), who, known = pending(a.kits, a.root), lanes(a.inflight, a.claims), announced(a.known)

    def work(n, r, t, way):
        """(rows, kit, claimed_by) of an open name"""
        d, u = sorted(set(re.findall(r" in ([0-9a-f]{8})\b", r))), sorted(by[n])
        kits = [f"{k} respells {len(s & set(u)) if u else len(s)} of {len(u) or '?'}" for k, s in sorted(respelt[n].items()) if not u or s & set(u)]
        kits += [f"{k} edits the definition" for k in sorted({k for x in d for k in edited[x]})]
        note = known(n, t)
        some = " ".join(u[:12]) + (f" and {len(u) - 12} more" if len(u) > 12 else "")
        return "; ".join(x + y for x, y in (("def ", " ".join(d)), ("use ", some)) if y), "; ".join(([note] if note else []) + kits) or "none", \
            "; ".join(sorted({f"{x} {w}" for x in d + u for w in who.get(x, ())})[:8])
    path, rows = {q[0]: q for q in tsv(f"{a.reach}/open.tsv")}, []
    for n in sorted(now):
        d = D.get(n)
        r = d[8] if d else "function or constant that nothing here supplies"
        end = re.search(r"too small: (\d+) bytes, used to offset (\d+)", r)
        if end and end.group(1) == end.group(2):
            r = r.replace("too small", "too small for the largest offset")
            OTHER[n] = "the code takes the address of the end: use the name of the variable that stands there (see the reason)"
        todo = OTHER.get(n) or (VENDOR if "c_dfDI" in n or n.startswith(("_IID_", "_CLSID_", "_GUID_")) else "") or next((t for k, t in TODO if k in r), "")
        rows.append((n, r, d[2] if d else "", path[n][1] if n in path else "", path[n][2] if n in path else "", todo) + work(n, r, d[2] if d else "", path.get(n)))
    with open(f"{a.out}/LINK_STILL_OPEN.tsv", "w", encoding="utf-8") as f:
        f.write("name\treason\tretail_address\treached_uses\tpath\tto_do\trows\tkit\tclaimed_by\n")
        f.writelines("\t".join(x) + "\n" for x in rows)
    c = collections.Counter((before[n], " + ".join(sorted(how[n]))) for n in before if n not in now)
    print(f"before {len(before)}, closed {len(set(before) - now)}, still open {len(now)}, new {len(now - set(before))}, closed without an explanation {len(bad)}")
    for r in sorted(set(before.values())):
        n = sum(v == r for v in before.values())
        print(f"  {r} {n}: " + ", ".join(f"{h} {k}" for (x, h), k in c.most_common() if x == r) + f", still open {sum(before[n] == r for n in now if n in before)}")
    print("  open: " + ", ".join(f"{k} {v}" for k, v in collections.Counter(re.sub(r"\d+", "N", re.sub(r" \(.*|: .*", "", x[1])) for x in rows).most_common()))
    if a.kits or a.known:
        print(f"  open names that no kit and no announcement covers: {sum(x[7] == 'none' for x in rows)} of {len(rows)}, of them with a claimed row {sum(x[7] == 'none' and bool(x[8]) for x in rows)}")
    if a.tables:
        T, goes, made = {q[0]: q for q in tsv(f"{a.link}/tables.tsv")}, collections.defaultdict(collections.Counter), {q[0] for q in tsv(f"{a.cut}/tables_written.tsv")}
        for q in tsv(f"{a.cut}/moved.tsv"):
            if q[6] == "table of several addresses" and q[5]:
                goes[q[4]][(q[5], q[3])] += 1
        out = []
        for q in sorted(tsv(a.tables)):
            n, g = q[0], goes.get(q[0])
            t = T.get(n)
            if g:
                lost = [x for x in g if x[1] not in made and T.get(x[1], [""] * 5)[4] != "right"]
                res = "each store goes to the table at its own address" if not lost else "a store without a table: " + lost[0][0]
                res += "; the name itself is reached" if t and t[3] == "yes" else "; nothing reaches the name itself" if t else "; the name itself is gone"
            elif n in made:
                res, lost = "written from the exe", []
            elif not t:
                res, lost = "no object of the link has it any more", []
            elif t[4] == "right":
                res, lost = "right in its object", []
            else:
                res, lost = ("reached, not checked", [n]) if t[3] == "yes" else ("no landed row stores it, nothing reaches it", [])
            if lost or g and t and t[3] == "yes":
                bad.append(n)
            out.append((n, q[2], res, " ".join(f"{x[0]}={x[1]}({k})" for x, k in sorted((g or {}).items()))))
        with open(f"{a.out}/LINK_TABLES_NOW.tsv", "w", encoding="utf-8") as f:
            f.write("table\treason_before\tresult\tstores\n")
            f.writelines("\t".join(x) + "\n" for x in out)
        for (x, y), k in sorted(collections.Counter((re.sub(r" \d.*|;.*", "", o[1]), o[2]) for o in out).items()):
            print(f"  tables, {x} {k}: {y}")
    for n in bad[:20] + sorted(now - set(before))[:20]:
        print("  look at:", n)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
