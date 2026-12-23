#!/usr/bin/env python3
"""test_cut.py --objdir <original objects> --cut <folder of gen_cut.py> --link link.exe --work <folder> [--pick <objects.txt>] [--lib <library> ...]
            -- <the common arguments of check_link.py>
The real linker on a few objects, before and after gen_cut.py. The picked objects must be closed: the home of every name cut in one of
them is in the list. The script picks about 40 itself (pick.txt in the work folder); --pick gives a list of your own. Expected afterwards: no LNK2005 (/FORCE:MULTIPLE is not given), no name unresolved in an object that was not
unresolved before, and in the map every function and table comes from the object check_link.py expects (its home). Then two deliberate
mistakes: the home loses its definition too, and a foreign copy stays: both must be noticed."""
import argparse
import os
import re
import struct
import subprocess
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import coffedit
import lkcommon as L
import uses as U

HERE = os.path.dirname(os.path.abspath(__file__))


def choose(objdir, cut, rest, n=40):
    """about n objects, closed under `the home of a cut name`, by address; first those with exception funclets of their own"""
    opt = dict(zip(rest[::2], rest[1::2]))
    U.setup(objdir, opt["--rows"], opt["--self"], opt["--exe"], None)
    at = {r: o for o, rs in U.G["covers"].items() for r in rs}
    tsv = lambda f: [l.split("\t") for l in open(f"{cut}/{f}", encoding="utf-8").read().splitlines()[1:]]
    # not wanted here: objects in which a use stays open on purpose (shared names, private functions)
    skip = {q[0] for q in tsv("moved.tsv") if not q[3]} | {o for q in tsv("private.tsv") for o in q[3].split()}
    need = {}
    for o, name, kind, home in tsv("cut.tsv"):
        v = need.setdefault(o, set())
        if kind == "alias":
            rows = U.G["addrs"].get(L.blank(home), ())
            v.add("" if L.own_row(home) else at.get(next(iter(rows)), "?") if len(rows) == 1 else "?")
        else:
            v.add("" if home == "vft.obj" else "?" if " " in home else home)
        v.discard("")

    def closure(o):
        got, todo = set(), [o]
        while todo and len(got) <= 8:
            x = todo.pop()
            if x == "?" or x in skip:
                return None
            if x not in got:
                got.add(x)
                todo += need.get(x, ())
        return got if len(got) <= 8 else None
    pick, data = [], set()
    for funclets in (True, False):
        for o in sorted(need)[::7]:
            if len(pick) >= (n * 2 // 3 if funclets else n):
                break
            c = closure(o)
            if not c or o in pick or funclets and b".text$x" not in open(f"{objdir}/{o}.obj", "rb").read():
                continue
            new, v = sorted(c - set(pick)), []
            for x in new:                                # two rows can define one variable: such a pair is not for this test
                ob = L.Obj(open(f"{objdir}/{x}.obj", "rb").read())
                v += [s[0] for s in ob.syms.values() if s[1] > 0 and s[3] == 2 and not ob.secs[s[1] - 1][9] & (coffedit.COMDAT | 0x20)]
            if len(set(v)) == len(v) and not data & set(v):
                pick += new
                data |= set(v)
    return pick


def main():
    argv, rest = sys.argv[1:], []
    if "--" in argv:
        rest = argv[argv.index("--") + 1:]
        argv = argv[:argv.index("--")]
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    for x in ("objdir", "cut", "link", "work"):
        ap.add_argument("--" + x, required=True)
    ap.add_argument("--pick")
    ap.add_argument("--lib", action="append", default=[])
    a = ap.parse_args(argv)
    os.makedirs(a.work, exist_ok=True)
    wine = [os.environ.get("FABLE_WINE", "wine")] if os.name != "nt" else []
    win = lambda p: "Z:" + os.path.abspath(p).replace("/", "\\") if wine else os.path.abspath(p)
    env = {k: v for k, v in os.environ.items() if k != "LINK"}

    def link(tag, objs, alias, force, more=()):
        """({object: unresolved names}, {code: count}, path of the map)"""
        open(f"{a.work}/{tag}.rsp", "w").write("".join(f'"{win(o)}"\n' for o in objs))
        m = f"{a.work}/{tag}.map"
        if os.path.exists(m):
            os.remove(m)
        cmd = [a.link, "/nologo", "/DLL", "/NOENTRY", "/NODEFAULTLIB", f"/FORCE:{force}", "/OPT:NOREF", "/OPT:NOICF", "/SAFESEH:NO", "/MAP:" + win(m),
               "/out:" + win(f"{a.work}/{tag}.dll"), "@" + win(f"{a.work}/{tag}.rsp"), "@" + win(alias)] + [win(x) for x in a.lib] + list(more)
        r = subprocess.run(wine + cmd, capture_output=True, text=True, errors="replace", env=env)
        un, codes = {}, {}
        for l in r.stdout.splitlines():
            c = re.search(r"LNK\d{4}", l)
            if c:
                codes[c.group(0)] = codes.get(c.group(0), 0) + 1
            x = re.match(r'(\S+?)\.obj : \w+ LNK20(?:01|19): unresolved external symbol (?:"[^"]*" \((\S+)\)|(\S+))', l)
            if x:
                un.setdefault(re.split(r"[\\/]", x.group(1))[-1], set()).add(x.group(2) or x.group(3))
        print(f"  {tag}: rc {r.returncode}, messages {codes}, names unresolved outside vft.obj {len(set().union(*[v for k, v in un.items() if k != 'vft']))}")
        for x in (".dll", ".lib", ".exp"):
            if os.path.exists(f"{a.work}/{tag}{x}"):
                os.remove(f"{a.work}/{tag}{x}")
        return un, codes, m

    pick = open(a.pick).read().split() if a.pick else choose(a.objdir, a.cut, rest)
    open(f"{a.work}/pick.txt", "w").write("\n".join(pick) + "\n")
    alias0 = f"{a.work}/alias0.rsp"                      # for the original objects: without the names that only the copies define
    with open(alias0, "w", encoding="utf-8") as f:
        f.writelines(l for l in open(f"{a.cut}/alias.rsp", encoding="utf-8") if not L.own_row(l.strip().split("=", 1)[-1]))
    path = {os.path.basename(p)[:-4]: p for p in open(f"{a.cut}/objs.txt").read().split()}
    new = [path[o] for o in pick] + [path["vft"]]
    cuts, homes = {}, {}
    for l in open(f"{a.cut}/cut.tsv", encoding="utf-8").read().splitlines()[1:]:
        o, n, k, h = l.split("\t")
        if o in pick:
            cuts.setdefault(o, []).append((n, k, h))
            if k == "function" and " " not in h:
                homes[n] = h
    ob = {o: L.Obj(open(f"{a.objdir}/{o}.obj", "rb").read()) for o in pick}
    linked = 0                                           # cut names whose section has associated ones (funclets, exception tables)
    for o, v in cuts.items():
        x = ob[o]
        sp = struct.unpack_from("<I", x.b, 8)[0]
        to = {struct.unpack_from("<H", x.b, sp + 18 * (i + 1) + 12)[0] for i, s in x.syms.items()
              if s[1] > 0 and s[3] == 3 and s[2] == 0 and s[0] in (".text$x", ".xdata$x")}
        linked += sum(s[0] in {n for n, _, _ in v} and s[1] in to for s in x.syms.values())
    print(f"objects {len(pick)}, changed {len(cuts)}, names cut {sum(map(len, cuts.values()))} ({linked} with their own exception funclets); with funclets {sum(any(s[0].startswith(b'.text$x') for s in x.secs) for x in ob.values())}, "
          f"exception tables {sum(any(s[0].startswith(b'.xdata$x') for s in x.secs) for x in ob.values())}, frame data {sum(any(s[0].startswith(b'.debug$F') for s in x.secs) for x in ob.values())}")
    b0, _, _ = link("before", [f"{a.objdir}/{o}.obj" for o in pick], alias0, "MULTIPLE,UNRESOLVED")
    old = set().union(*b0.values())
    fails = []
    here = {s[0] for p in new for s in L.Obj(open(p, "rb").read()).syms.values() if s[1] > 0 and s[3] == 2}
    al = dict(l.strip()[15:].split("=", 1) for l in open(f"{a.cut}/alias.rsp", encoding="utf-8") if l.startswith("/ALTERNATENAME:"))
    away = {n for n, t in al.items() if L.own_row(t) and t not in here}                   # an alias to a row whose object is not one of the picked
    for p in new:                                        # and a weak name whose default is such a name
        x = L.Obj(open(p, "rb").read())
        away |= {n for i, n in x.weak.items() if x.syms[i][0] in away}
    old |= away
    # a use that gen_cut.py bound to the row at its own address, when that row is not one of the picked
    old |= {q[3] for q in (l.split("\t") for l in open(f"{a.cut}/moved.tsv", encoding="utf-8").read().splitlines()[1:]) if q[0] in pick and q[3] != q[4] and q[3] not in here}
    # a use of a copy that was taken out names its home row, when that row is not one of the picked (choose() leaves only rows of a generated name out)
    old |= {h for o, v in cuts.items() for _, k, h in v if k == "alias" and L.own_row(h) and h not in here}
    print(f"  names that go to a row outside the picked objects, by an alias to its generated name: {len(away & set().union(*({n for n, _, _ in v} for v in cuts.values())))} of the cut ones")

    def judge(tag, objs):
        un, codes, m = link(tag, objs, f"{a.cut}/alias.rsp", "UNRESOLVED")
        more = set().union(*[v for k, v in un.items() if k != "vft"]) - old
        p = ["LNK2005"] if "LNK2005" in codes else []
        p += [f"newly unresolved: {' '.join(sorted(more)[:2])[:150]}"] if more else []
        p += [] if os.path.exists(m) else ["no map"]
        if os.path.exists(m) and rest:
            lst = f"{a.work}/{tag}.txt"
            open(lst, "w").write("".join(p + "\n" for p in new))
            r = subprocess.run([sys.executable, f"{HERE}/check_link.py", *rest, "--objdir", a.objdir, "--objs", lst, "--alias", f"{a.cut}/alias.rsp", "--map", m,
                                "--out", f"{a.work}/{tag}_check"], capture_output=True, text=True)
            t = r.stdout.splitlines()
            print("    " + "\n    ".join(t[next((i for i, x in enumerate(t) if x.startswith("map:")), 0):] or [r.stderr[-400:]]))
            if r.returncode:
                p.append("the map disagrees")
        return p
    p = judge("after", new)
    print(("FAIL  " if p else "pass  ") + "the cut objects link as expected" + "".join("; " + x for x in p))
    fails += p
    used = {s[0] for o in cuts for s in L.Obj(open(path[o], "rb").read()).syms.values() if s[1] == 0 and s[3] == 2}
    n, h = next((n, h) for n, h in sorted(homes.items()) if h in pick and n in used and ob[h].secs[next(s[1] for s in ob[h].syms.values() if s[0] == n and s[1] > 0) - 1][9] & 0x1000)
    b = open(path[h], "rb").read()
    open(f"{a.work}/{h}.obj", "wb").write(coffedit.cut(b, {n}))
    p = judge("mistake1", [f"{a.work}/{h}.obj" if x == path[h] else x for x in new])
    print(("pass  " if p else "FAIL  ") + f"the home {h} loses {n[:60]}: " + "; ".join(p))
    fails += [] if p else ["mistake 1 not noticed"]
    o, n = min(((o, n) for o, v in cuts.items() for n, k, h in v if k == "function" and h in pick), key=lambda x: (x[0] > homes.get(x[1], ""), x))
    p = judge("mistake2", [f"{a.objdir}/{o}.obj" if x == path[o] else x for x in new])
    print(("pass  " if p else "FAIL  ") + f"{o} keeps its copy of {n[:60]}: " + "; ".join(p))
    fails += [] if p else ["mistake 2 not noticed"]
    print("TEST " + ("FAILED" if fails else "OK"))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
