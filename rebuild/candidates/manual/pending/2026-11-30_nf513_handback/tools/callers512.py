#!/usr/bin/env python3
"""callers512.py <target hex>: NF513 item 3. Every E8 / E9 rel32 site in the retail .text whose target is <target>, mapped to its containing
function (functions.tsv starts); each caller function classified by rtti-vtables-full.tsv (is it a vftable slot, of which class) and
rtti_bases.tsv (does that class derive from CCreatureActionBase / CPhysicsMeshInfo). Counts only, plus the caller lists (addresses)."""
import struct, sys, csv, os, bisect, collections
EXE = os.environ["FABLE_EXE"]; ROOT = "/home/user/FableDecomp"; data = open(EXE, "rb").read()
pe = struct.unpack_from("<I", data, 0x3C)[0]; nsec = struct.unpack_from("<H", data, pe + 6)[0]
optsz = struct.unpack_from("<H", data, pe + 20)[0]; opt = pe + 24; base = struct.unpack_from("<I", data, opt + 28)[0]
tgt = int(sys.argv[1], 16)
starts = sorted({int(r["address"], 16) for r in csv.DictReader(open(ROOT + "/rebuild/manifest/functions.tsv", encoding="utf-8-sig"), delimiter="\t") if r.get("address")})
sites = []
for i in range(nsec):
    o = opt + optsz + i * 40; name = data[o:o + 8].rstrip(b"\0"); vsz, va, rsz, raw = struct.unpack_from("<IIII", data, o + 8)
    if name != b".text": continue
    for k in range(rsz - 5):
        if data[raw + k] in (0xE8, 0xE9):
            src = base + va + k
            if src + 5 + struct.unpack_from("<i", data, raw + k + 1)[0] == tgt: sites.append((src, data[raw + k]))
slot = collections.defaultdict(set)
for r in csv.DictReader(open(ROOT + "/rebuild/manifest/rtti-vtables-full.tsv"), delimiter="\t"): slot[int(r["func_va"], 16)].add((r["class"], r["slot"]))
bases = {}
for r in csv.DictReader(open(ROOT + "/ghidra_out/rtti_bases.tsv"), delimiter="\t"): bases[r["class"]] = r["all"]
funcs = collections.OrderedDict()
for s, op in sites:
    f = starts[bisect.bisect_right(starts, s) - 1]; funcs.setdefault(f, []).append("call" if op == 0xE8 else "jmp")
kinds = collections.Counter(); lists = collections.defaultdict(list)
for f in funcs:
    cl = slot.get(f)
    if not cl: k = "not_a_vftable_slot"
    else:
        c = sorted(cl)[0][0]; al = bases.get(c, "")
        k = ("slot_of_CCreatureActionBase_descendant" if "CCreatureActionBase@" in al else
             "slot_of_CCreatureActionBase_itself" if c == "CCreatureActionBase" else
             "slot_of_CPhysicsMeshInfo_family" if ("CPhysicsMeshInfo" in c or "CPhysicsMeshInfo@" in al) else "slot_of_other:" + c)
    kinds[k] += 1; lists[k].append("%08x" % f)
print(f"# target {tgt:08x}: {len(sites)} rel32 sites (E8 call / E9 jmp) in {len(funcs)} functions")
for k, n in kinds.most_common(): print(f"{k}\t{n}\t{','.join(lists[k][:60])}{' ...' if len(lists[k]) > 60 else ''}")
