#!/usr/bin/env python3
"""vt_slot.py: retail vftable slots read from Fable.exe RTTI (FABLE_EXE; read-only, nothing is written or copied).
  slots_of(addr)            [(class type name, vftable va, slot index)] for every RTTI vftable that holds code address `addr`
  vftables_of(type_name)    [vftable va] of the class whose type descriptor name is `.?AV<name>@@` (primary, COL offset 0, first)
  slot_addr(vft, i)         the code address in slot i
Used by autoport's virtual-override proof: a new virtual declaration is accepted only when the row's slot equals the base slot."""
import os, struct
_c = {}
def _img():
    if _c: return _c
    d = open(os.environ['FABLE_EXE'], 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]
    n = struct.unpack_from('<H', d, pe + 6)[0]; opt = struct.unpack_from('<H', d, pe + 20)[0]; base = struct.unpack_from('<I', d, pe + 52)[0]
    secs = []
    for i in range(n):
        o = pe + 24 + opt + 40 * i; nm = d[o:o + 8].rstrip(b'\0').decode(); vs, va, rs, rp = struct.unpack_from('<IIII', d, o + 8)
        secs.append((nm, base + va, max(vs, rs), rp, rs))
    _c.update(d=d, secs=secs)
    return _c
def _off(va):
    for nm, a, sz, rp, rs in _img()['secs']:
        if a <= va < a + rs: return rp + va - a
    return None
def _sec(va):
    for nm, a, sz, rp, rs in _img()['secs']:
        if a <= va < a + sz: return nm
    return None
def _u32(va):
    o = _off(va); return struct.unpack_from('<I', _img()['d'], o)[0] if o is not None else None
def _typename(vft):
    col = _u32(vft - 4)
    if col is None or _sec(col) != '.rdata' or _u32(col) != 0: return None, None
    td = _u32(col + 12); o = _off(td + 8) if td else None
    if o is None: return None, None
    d = _img()['d']; e = d.index(b'\0', o); return d[o:e].decode('latin1'), _u32(col + 4)
def _tables():
    if 'vt' in _c: return _c['vt']
    vt = []; I = _img()
    for nm, a, sz, rp, rs in I['secs']:
        if nm != '.rdata': continue
        for k in range(0, rs - 8, 4):
            va = a + k + 4; col = struct.unpack_from('<I', I['d'], rp + k)[0]; f0 = struct.unpack_from('<I', I['d'], rp + k + 4)[0]
            if _sec(f0) == '.text' and _sec(col) == '.rdata' and _u32(col) == 0:
                tn, off = _typename(va)
                if tn and tn.startswith('.?A'):
                    fs = []; p = va
                    while _sec(_u32(p) or 0) == '.text' and (p == va or _typename(p)[0] is None): fs.append(_u32(p)); p += 4
                    vt.append((tn, off, va, fs))
    _c['vt'] = vt; return vt
def slots_of(addr): return [(tn, va, fs.index(addr)) for tn, off, va, fs in _tables() if addr in fs]
def vftables_of(name):
    r = [(off, va) for tn, off, va, fs in _tables() if tn in ('.?AV%s@@' % name, '.?AU%s@@' % name)]
    return [va for off, va in sorted(r)]
def slot_addr(vft, i):
    for tn, off, va, fs in _tables():
        if va == vft: return fs[i] if i < len(fs) else None
if __name__ == '__main__':
    import sys
    print(slots_of(int(sys.argv[1], 16)))
