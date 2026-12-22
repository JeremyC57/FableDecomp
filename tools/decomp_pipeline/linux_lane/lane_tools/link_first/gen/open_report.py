#!/usr/bin/env python3
"""open_report.py --before <LINK_OPEN_NOW.tsv> --alias <alias folder> --cut <folder of gen_cut.py> --data <folder of gen_data.py>
                  --reach <folder of gen_reach.py> --libnames names.tsv --link <folder of check_link.py on the finished objects> --out <folder>
                  [--tables <list of tables whose copy was open: table, address, reason>]
Says for every name of the list `before` what became of it in the build copy, and lists what is still open. Names, addresses and objects only: both files can be committed.
LINK_CLOSED.tsv  name, reason_before, how (one or more of: bound by address / alias / library / data object / defined / function cut / trapped),
                 bound_to (`retail address=name`, for bound uses; the address for data), bound_uses, unreached_functions (`object:function` of every
                 use that nothing reaches)
LINK_STILL_OPEN.tsv  name, reason, retail_address, reached_uses, path (`object:function` from a landed row to the use), to_do
LINK_TABLES_NOW.tsv (--tables)  table, reason_before, result, stores: for a name with several addresses where the stores at each address go
A name that is closed without an explanation is an error, and so is a table of --tables that is reached and neither right nor written."""
import argparse
import collections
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
    "?ApplyFilterOrder2_quad@CReverbFnsSSE@@QAEXPAMPBMPAPAMPAPAVCFloatFilterParams@@I@Z": "ReverbFns_SSE of the CODA library: refused until its class tables are proven",
    "_IID_IPinFlowControl": "strmiids.lib of the DirectX SDK (Summer 2004) defines it; the library is not here",
}
DX = "dinput8.lib of the DirectX SDK defines it; the library is not here"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("before", "alias", "cut", "data", "reach", "libnames", "link", "out"):
        ap.add_argument("--" + x, required=True)
    ap.add_argument("--tables")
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
    os.makedirs(a.out, exist_ok=True)
    bad = [n for n in before if n not in now and not how[n]]
    with open(f"{a.out}/LINK_CLOSED.tsv", "w", encoding="utf-8") as f:
        f.write("name\treason_before\thow\tbound_to\tbound_uses\tunreached_functions\n")
        for n in sorted(set(before) - now):
            f.write("\t".join((n, before[n], " + ".join(sorted(how[n])), " ".join(sorted(to[n])), str(len(uses[n]) or ""), ", ".join(sorted(dead[n])))) + "\n")
    path, rows = {q[0]: q for q in tsv(f"{a.reach}/open.tsv")}, []
    for n in sorted(now):
        d = D.get(n)
        r = d[8] if d else "function or constant that nothing here supplies"
        end = re.search(r"too small: (\d+) bytes, used to offset (\d+)", r)
        if end and end.group(1) == end.group(2):
            r = r.replace("too small", "too small for the largest offset")
            OTHER[n] = "the code takes the address of the end: use the name of the variable that stands there (see the reason)"
        todo = OTHER.get(n) or (DX if "c_dfDI" in n else "") or next((t for k, t in TODO if k in r), "")
        rows.append((n, r, d[2] if d else "", path[n][1] if n in path else "", path[n][2] if n in path else "", todo))
    with open(f"{a.out}/LINK_STILL_OPEN.tsv", "w", encoding="utf-8") as f:
        f.write("name\treason\tretail_address\treached_uses\tpath\tto_do\n")
        f.writelines("\t".join(x) + "\n" for x in rows)
    c = collections.Counter((before[n], " + ".join(sorted(how[n]))) for n in before if n not in now)
    print(f"before {len(before)}, closed {len(set(before) - now)}, still open {len(now)}, new {len(now - set(before))}, closed without an explanation {len(bad)}")
    for r in sorted(set(before.values())):
        n = sum(v == r for v in before.values())
        print(f"  {r} {n}: " + ", ".join(f"{h} {k}" for (x, h), k in c.most_common() if x == r) + f", still open {sum(before[n] == r for n in now if n in before)}")
    print("  open: " + ", ".join(f"{k} {v}" for k, v in collections.Counter(re.sub(r"\d+", "N", re.sub(r" \(.*|: .*", "", x[1])) for x in rows).most_common()))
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
