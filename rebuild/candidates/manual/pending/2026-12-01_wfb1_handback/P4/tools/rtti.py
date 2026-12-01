import sys, os, struct
d = open(os.environ["FABLE_EXE"], "rb").read()
pe = struct.unpack_from("<I", d, 0x3c)[0]
n = struct.unpack_from("<H", d, pe+6)[0]; opt = struct.unpack_from("<H", d, pe+20)[0]
base = struct.unpack_from("<I", d, pe+24+28)[0]
secs = []
for i in range(n):
    o = pe+24+opt+40*i
    vs, va, rs, ro = struct.unpack_from("<IIII", d, o+8)
    secs.append((base+va, max(vs, rs), ro, rs))
def off(va):
    for a, s, ro, rs in secs:
        if a <= va < a+s and va-a < rs: return ro+va-a
    return None
def u32(va):
    o = off(va); return struct.unpack_from("<I", d, o)[0] if o is not None else None
def cstr(va):
    o = off(va); e = d.index(b"\0", o); return d[o:e].decode()
def classes(vft):
    col = u32(vft-4); td = u32(col+12); chd = u32(col+16)
    nb = u32(chd+8); arr = u32(chd+12)
    return [cstr(u32(u32(arr+4*i))+8) for i in range(nb)]
for a in sys.argv[1:]:
    v = int(a, 16)
    # find vftable start: walk back until slot-4 points to a COL whose td name is sane
    for back in range(0, 0x100, 4):
        try:
            c = classes(v-back)
            if c and c[0].startswith(".?A"):
                print(a, "vft=0x%08X slot=%d" % (v-back, back//4), " : ".join(c)); break
        except Exception: pass
    else: print(a, "no rtti")
