"""coff.py: minimal i386 COFF object reader shared by deflink.py, work/comdat.py and gates.py (no objdump needed).
read(path) -> list of dicts {name, sec, cls, value, sel, size, sha1, comdat} for every symbol; sel = the COMDAT selection of the
symbol's section (0 = not COMDAT), size/sha1 = that section's raw data (sha1 of the bytes, 12 hex digits)."""
import struct, hashlib

def read(path):
    d = open(path, "rb").read()
    nsec = struct.unpack_from("<H", d, 2)[0]; symp, nsym = struct.unpack_from("<II", d, 8); oh = struct.unpack_from("<H", d, 16)[0]
    secs = []
    for i in range(nsec):
        h = 20 + oh + 40 * i
        name = d[h:h + 8].rstrip(b"\0").decode("latin1"); rsz, rptr = struct.unpack_from("<II", d, h + 16); ch = struct.unpack_from("<I", d, h + 36)[0]
        raw = d[rptr:rptr + rsz] if rptr else b""
        secs.append(dict(name=name, size=rsz, comdat=bool(ch & 0x1000), sha1=hashlib.sha1(raw).hexdigest()[:12], raw=raw))
    strt = symp + nsym * 18; sel = {}; out = []; i = 0
    while i < nsym:
        e = d[symp + i * 18:symp + i * 18 + 18]; nm = e[:8]
        name = d[strt + struct.unpack_from("<I", nm, 4)[0]:].split(b"\0")[0].decode("latin1") if nm[:4] == b"\0\0\0\0" else nm.rstrip(b"\0").decode("latin1")
        val, sec, typ, cls, naux = struct.unpack_from("<IhHBB", e, 8)
        if cls == 3 and naux and 0 < sec <= nsec and secs[sec - 1]["comdat"] and val == 0 and name == secs[sec - 1]["name"]:
            a = d[symp + (i + 1) * 18:symp + (i + 1) * 18 + 18]; sel[sec] = a[14]
        out.append(dict(name=name, sec=sec, cls=cls, value=val, typ=typ)); i += 1 + naux
    for s in out:
        k = s["sec"]
        if 0 < k <= nsec:
            sc = secs[k - 1]; s.update(sel=sel.get(k, 0) if sc["comdat"] else 0, size=sc["size"], sha1=sc["sha1"], comdat=sc["comdat"], section=sc["name"])
        else: s.update(sel=0, size=None, sha1=None, comdat=False, section="")
    return out

def defined_externals(path):
    """[(name, sel, size, sha1)] for every external (class 2) symbol the object defines"""
    return [(s["name"], s["sel"], s["size"], s["sha1"]) for s in read(path) if s["cls"] == 2 and s["sec"] > 0]

def undefined(path):
    return sorted({s["name"] for s in read(path) if s["cls"] == 2 and s["sec"] == 0})
