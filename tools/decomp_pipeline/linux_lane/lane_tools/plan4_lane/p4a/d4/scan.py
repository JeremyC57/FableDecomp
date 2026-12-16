import sys, os, struct, re, collections, capstone
S = "/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad"
EXE = open(os.environ["FABLE_EXE"], "rb").read()
pe = struct.unpack_from("<I", EXE, 0x3c)[0]; ns = struct.unpack_from("<H", EXE, pe+6)[0]; so = pe+24+struct.unpack_from("<H", EXE, pe+20)[0]
SEC = []
for i in range(ns):
    q = so+40*i; vsz, va, rs, rp = struct.unpack_from("<IIII", EXE, q+8); SEC.append((va+0x400000, rs, rp))
def rd(va, k):
    for v, rs, rp in SEC:
        if v <= va < v+rs: return EXE[rp+va-v:rp+va-v+k]
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
def shape(a):
    code = rd(a, 0x100); flag2 = flag1 = False; calls = []; n = 0
    for ins in md.disasm(code, a):
        n += 1
        if ins.mnemonic == "test" and ins.op_str.endswith(", 2"): flag2 = True
        if ins.mnemonic == "test" and ins.op_str.endswith(", 1"): flag1 = True
        if ins.mnemonic == "and" and ins.op_str.endswith(", 2"): flag2 = True
        if ins.mnemonic == "call": calls.append(ins.op_str)
        if ins.mnemonic in ("ret", "jmp") and ins.mnemonic == "ret": break
        if n > 80: break
    return ("vector" if flag2 else "scalar" if flag1 else "unknown"), ins.address + ins.size - a, len(calls)
W = S + "/wt_p4a"; T = S + "/p4a/tv"
rt = collections.defaultdict(list)
for l in open(T + "/rtti.tsv"):
    q = l.rstrip("\n").split("\t")
    if q[0] == "class": continue
    rt[q[3]].append(q)          # func_va -> rows (class vtable slot func col td n)
emit = collections.defaultdict(list)   # vtable -> (symbol, witness)
for l in open(T + "/rb.tsv"):
    q = l.rstrip("\n").split("\t")
    if len(q) > 2 and q[0].startswith("??_7"): emit[q[1]].append((q[0], q[2]))
slot0 = collections.Counter()
inv = [l.rstrip("\n").split("\t") for l in open(S + "/p4a/d4/d4_inv.tsv")][1:]
out = open(S + "/p4a/d4/SLOT_OWNERS.tsv", "w"); multi = open(S + "/p4a/d4/MULTI_OWNER.tsv", "w"); other = open(S + "/p4a/d4/NO_OWNER.tsv", "w")
out.write("address\tstandin\tvftable\tslot\trtti_class\ttype_descriptor\tcol_offset\tshape\tbody_len\temitter_row\temitter_vft_symbol\n")
multi.write("address\tstandin\tshape\tn_classes\towners(class@vftable:slot)\n"); other.write("address\tstandin\tshape\treason\n")
cnt = collections.Counter()
for x in inv:
    a, st = x[0], x[4]
    sh, ln, nc = shape(int(a, 16))
    rows = rt.get(a, [])
    tds = sorted({r[5] for r in rows})
    if sh == "vector": other.write(f"{a}\t{st}\t{sh}\tvector deleting body (R4: stays out)\n"); cnt["vector"] += 1; continue
    if not rows: other.write(f"{a}\t{st}\t{sh}\tin no RTTI vftable slot\n"); cnt["noslot"] += 1; continue
    if len(tds) > 1:
        multi.write(f"{a}\t{st}\t{sh}\t{len(tds)}\t" + " ".join(f"{r[0]}@{r[1]}:{r[2]}" for r in rows) + "\n"); cnt["multi"] += 1; continue
    r = rows[0]; slots = sorted({(q[1], q[2]) for q in rows})
    if len(slots) > 1:   # one class, several vftables (MI secondary tables)
        prim = [q for q in rows if q[4] == "0"]
        if len(prim) != 1: multi.write(f"{a}\t{st}\t{sh}\t1\t" + " ".join(f"{q[0]}@{q[1]}:{q[2]}(col{q[4]})" for q in rows) + "\n"); cnt["one_class_several_tables"] += 1; continue
        r = prim[0]
    em = emit.get(r[1], [])
    out.write(f"{a}\t{st}\t{r[1]}\t{r[2]}\t{r[0]}\t{r[5]}\t{r[4]}\t{sh}\t{ln}\t{','.join(w for s,w in em) or '-'}\t{','.join(s for s,w in em) or '-'}\n")
    cnt["unique"] += 1; cnt["unique_emitter" if em else "unique_no_emitter"] += 1; slot0[r[2]] += 1
print(dict(cnt)); print("slot index of unique owners", dict(slot0))
