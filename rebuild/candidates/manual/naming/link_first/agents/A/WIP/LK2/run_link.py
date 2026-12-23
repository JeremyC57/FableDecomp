#!/usr/bin/env python3
"""run_link.py <link.exe> <response file> <log> [link options ...]
Runs link.exe on a response file and says where the time goes: the linker's own phase messages (/VERBOSE:LIB) with the seconds since the start, its CPU time and its
largest memory. The whole output goes to the log. Returns the linker's code.
link.exe compares the name of each object with the names of all earlier ones, so 55,000 full paths with one long common start take it more than two hours to read. The
objects therefore get names of four letters that differ from the first one on: links to the same files, in the same order, in a folder `o` beside the response file, which is
taken away at the end; short_names.tsv beside it keeps the short name and the path of each object. In the log and in the map every object has its own name again."""
import collections
import os
import re
import resource
import shutil
import subprocess
import sys
import time

LETTERS = "0123456789bcdfghjkmnpqrstvwxz"                # no vowel and no l: no name of a DOS device can come out (com1, lpt1)


def short(rsp, folder):
    """writes <folder>/link.rsp and the links; {short name: name of the object}"""
    shutil.rmtree(folder, ignore_errors=True)
    os.makedirs(folder)
    back, out, real = {}, [], []
    for l in open(rsp, encoding="latin-1").read().splitlines():
        m = re.fullmatch(r'"(?:Z:)?([^"]+\.obj)"', l, re.I)
        if m:
            p, i, n = m[1].replace("\\", "/") if os.name != "nt" else m[1], len(back), ""
            for _ in range(4):
                i, r = divmod(i, len(LETTERS))
                n += LETTERS[r]
            assert not i and n not in back
            back[n] = os.path.basename(p)[:-4]
            real.append(f"{n}\t{p}\n")
            try:
                os.link(p, f"{folder}/{n}.obj")
            except OSError:                              # another disk
                os.symlink(os.path.abspath(p), f"{folder}/{n}.obj")
            l = n + ".obj"
        out.append(l)
    if len(set(x.lower() for x in back.values())) != len(back):
        sys.exit("two objects of the link have one name")
    open(os.path.dirname(folder) + "/short_names.tsv", "w", encoding="utf-8").write("short_name\tobject\n" + "".join(real))
    open(folder + "/link.rsp", "w", encoding="latin-1").write("\n".join(out) + "\n")
    return back


def main():
    link, rsp, log, more = os.path.abspath(sys.argv[1]), sys.argv[2], os.path.abspath(sys.argv[3]), sys.argv[4:]
    wine = [os.environ.get("FABLE_WINE", "wine")] if os.name != "nt" else []
    env = {k: v for k, v in os.environ.items() if k not in ("LINK", "CL")}
    folder = os.path.dirname(os.path.abspath(rsp)) + "/o"
    back = short(rsp, folder)
    own = lambda s: re.sub(r"(?<![\w@$?.:\\/])([0-9b-z]{4})\.obj\b", lambda m: back.get(m[1], m[1]) + ".obj", s)
    t0, last, codes = time.time(), None, collections.Counter()
    p = subprocess.Popen(wine + [link, "@link.rsp", "/VERBOSE:LIB"] + more, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, env=env, cwd=folder)
    with open(log, "w", encoding="latin-1") as f:
        for l in p.stdout:
            s = own(l.decode("latin-1").rstrip("\r\n"))
            f.write(s + "\n")
            s = s.strip()
            for c in re.findall(r"\bLNK\d{4}\b", s[:4000])[:1]:
                codes[c] += 1
            kind = "Searching" if s.startswith("Searching") else s if re.match(r"(Starting|Finished|Done|Invoking|Pass|Generat|Creating)", s) else None
            if kind and kind != last:
                print(f"{time.time() - t0:8.0f} s  {s[:120]}", flush=True)
                last = kind
    rc = p.wait()
    u = resource.getrusage(resource.RUSAGE_CHILDREN)
    print(f"{time.time() - t0:8.0f} s  end, rc {rc}; CPU {u.ru_utime:.0f} s in the program, {u.ru_stime:.0f} s in the system; largest process {u.ru_maxrss >> 10} MB; messages " +
          (", ".join(f"{k} {v}" for k, v in sorted(codes.items())) or "none"))
    m = next((x for x in open(rsp, encoding="latin-1").read().splitlines() if x.upper().startswith("/MAP:")), None)
    m = m and re.sub(r"^Z:", "", m[5:].strip('"')).replace("\\", "/") if os.name != "nt" else m and m[5:].strip('"')
    if m and os.path.exists(m):                          # the last word of a line of the map is the object
        t = [re.sub(r"(?<= )([0-9b-z]{4})(?=\.obj$)", lambda x: back.get(x[1], x[1]), l) for l in open(m, encoding="latin-1").read().split("\n")]
        open(m, "w", encoding="latin-1").write("\n".join(t))
    shutil.rmtree(folder)
    return rc


if __name__ == "__main__":
    sys.exit(main())
