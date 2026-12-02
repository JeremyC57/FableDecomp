"""Run against a native VC7.1 object and a staged repository with its paired oracles."""
import argparse
import csv
csv.field_size_limit(10**8)
import struct
import tempfile
from pathlib import Path
import compiler_locals as cl
import reloc_identity as ri

p = argparse.ArgumentParser()
p.add_argument("root", type=Path)
p.add_argument("object", type=Path)
p.add_argument("--initializer", required=True)
a = p.parse_args()
rec = cl.declaration(a.root, a.initializer, cl.INIT)
assert rec and cl.declaration(a.root, a.initializer, cl.DTOR) is None
assert cl.prove(a.root, a.object, rec) is None
print("PASS two exact local symbols, complete bodies and four resolved target identities")

original = a.object.read_bytes()
sections, symbols = ri.coff_read(a.object, relocation_types=True)
index = {s["name"]: k for k, s in symbols.items()}
symoff = struct.unpack_from("<I", original, 8)[0]
sectoff = 20 + struct.unpack_from("<H", original, 16)[0]
def symbol_field(sym, field):
    return symoff + index[sym]*18 + field
def section_field(sym, field):
    return sectoff + (symbols[index[sym]]["sec"]-1)*40 + field
def raw_body(sym):
    s = symbols[index[sym]]
    base = struct.unpack_from("<I", original, section_field(sym, 20))[0]
    end = min([t["value"] for t in symbols.values() if t["sec"] == s["sec"]
               and t["type"] == 0x20 and t["value"] > s["value"]] +
              [len(sections[s["sec"]-1]["data"])])
    return base+s["value"], original[base+s["value"]:base+end]
def first_reloc(sym, dest):
    sec = sections[symbols[index[sym]]["sec"]-1]
    loc = struct.unpack_from("<I", original, section_field(sym, 24))[0]
    for n in range(len(sec["relocs"])):
        if struct.unpack_from("<I",original,loc+10*n+4)[0] == index[dest]:
            return loc+10*n
    raise AssertionError(dest)

def full_check(obj, init, leaf, retail, built):
    return ri.check(a.root, "objdump", obj, leaf, init, retail, built=built)
_, code = raw_body(cl.INIT)
oracle = cl._oracles(a.root)[int(a.initializer, 16)][1]
hard, warn, pairs = full_check(a.object, a.initializer, cl.INIT, oracle, code)
assert not hard and not warn
at = next(p[0] for p in pairs if p[2] == cl.DTOR)
planted = bytearray(oracle)
struct.pack_into("<I", planted, at, int(rec["destructor"],16)+1)
hard, warn, _ = full_check(a.object, a.initializer, cl.INIT, planted, code)
assert any("RELOC_LOCAL" in e for e in hard)
print("PASS rejected substituted retail address with otherwise identical bytes")
assert ri.binding_spelling(a.root,a.initializer,cl.DTOR,int(rec["destructor"],16)) == cl.pdb_name(rec,cl.DTOR)
assert ri.binding_spelling(a.root,"01219f00",cl.DTOR,int(rec["destructor"],16)) == cl.DTOR
assert cl.declaration(a.root,rec["destructor"],cl.INIT) is None
print("PASS unrelated translation unit and wrong self leaf keep independent identities")

with tempfile.TemporaryDirectory() as tmp:
    def corrupt(label, offset, value):
        copy = bytearray(original)
        copy[offset:offset+len(value)] = value
        obj = Path(tmp)/"control.obj"
        obj.write_bytes(copy)
        reason = cl.prove(a.root,obj,rec)
        assert reason, label
        print("PASS rejected",label,"|",reason)
    corrupt("same spelling externalized",symbol_field(cl.DTOR,16),b"\x02")
    corrupt("renamed local leaf",symbol_field(cl.DTOR,0),b"_$E3")
    other_section = symbols[index[cl.INIT]]["sec"]
    corrupt("different code section",symbol_field(cl.DTOR,12),struct.pack("<h",other_section))
    corrupt("index changed to a different local",first_reloc(cl.INIT,cl.DTOR)+4,struct.pack("<I",index[cl.INIT]))
    corrupt("local DIR32 changed to REL32",first_reloc(cl.INIT,cl.DTOR)+8,struct.pack("<H",0x14))
    byte, body = raw_body(cl.DTOR)
    corrupt("changed callee operation",byte,bytes([body[0]^1]))
    corrupt("different bound callee",first_reloc(cl.DTOR,rec["release"])+4,struct.pack("<I",index["_atexit"]))
    corrupt("different registration target",first_reloc(cl.INIT,"_atexit")+4,struct.pack("<I",index[rec["release"]]))
    corrupt("storage merely external",symbol_field(rec["storage"],12),b"\x00\x00")
