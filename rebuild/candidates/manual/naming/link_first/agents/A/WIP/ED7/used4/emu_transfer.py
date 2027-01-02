#!/usr/bin/env python3
"""emu_transfer.py FABLE_EXE OBJ ROW [long|float|bool|category] : (the last argument runs only that function)
 CPersistContext::Transfer<T>(T&) of Fable.exe (long 0x00431102, float 0x00431061, bool 0x0043314A, ETutorialCategory 0x00452045) beside the copies in the object of ROW that differ from it.
Both run in the unicorn emulator on the same memory. The readers 0x0040FE60, 0x0040EFB0, 0x00403EB0 and 0x0040FEF0 run as they stand in Fable.exe; CheckCRC, the three writers and the overflow
reader 0x00993CA0 are stand-ins that write down what they get. Compared: the calls with their arguments, the value and its neighbours, the context, the stream, the stack
pointer and the registers a caller keeps. Every read of the home's traits value (the zero that the copy does not store) is counted; a planted reader that loads it shows that the count works.
Not counted: the instruction that stores the zero, `and dword ptr [ebp - 4], 0` in long and ETutorialCategory; it reads the place too, but its result is 0 whatever stood there.
Then one mistake per instruction of the copy: how many of them the same runs find.
Needs unicorn and capstone (PYTHONPATH)."""
import sys, struct, random, collections
import unicorn as U, unicorn.x86_const as X, capstone as C, capstone.x86 as CX
exe = open(sys.argv[1], 'rb').read(); obj = open(sys.argv[2], 'rb').read()
ROW = sys.argv[3].upper(); CRC, WSL, WFL, WBO, OVER = 0x404500, 0x993EB0, 0x993EE0, 0x993E30, 0x993CA0; EN = 'W4ETutorialCategory@@'; RD = {'J': 0x40FE60, 'M': 0x40EFB0, '_N': 0x403EB0, EN: 0x40FEF0}; EMPTY = 0x122D70E
HOME = {'J': (0x431102, 65), 'M': (0x431061, 70), '_N': (0x43314A, 67), EN: (0x452045, 65)}; TEXT = {'J': 'long', 'M': 'float', '_N': 'bool', EN: 'category'}
COPY, DATA, STACK, END = 0x3000000, 0x4000000, 0x5000000, 0x6000000; CTX, VAL, STR, BUF, OUT = DATA + 0x100, DATA + 0x200, DATA + 0x300, DATA + 0x1000, DATA + 0x400
md = C.Cs(C.CS_ARCH_X86, C.CS_MODE_32); md.detail = True
def image():
    pe = struct.unpack_from('<I', exe, 0x3c)[0]; n = struct.unpack_from('<H', exe, pe + 6)[0]; o = struct.unpack_from('<H', exe, pe + 20)[0]; out = []
    for k in range(n): vs, va, rs, rp = struct.unpack_from('<IIII', exe, pe + 24 + o + 40 * k + 8); out.append((0x400000 + va, max(vs, rs), exe[rp:rp + rs]))
    return out
IM = image()
def rd(a, n): return next(d[a - b:a - b + n] for b, s, d in IM if b <= a < b + s)
def coff():
    _, ns, _, sp, n, op, _ = struct.unpack_from('<HHIIIHH', obj, 0); st = sp + 18 * n; nm = {}; where = {}; i = 0
    while i < n:
        o = sp + 18 * i; r = obj[o:o + 8]; s = (obj[st + struct.unpack_from('<I', r, 4)[0]:].split(b'\0', 1)[0] if r[:4] == b'\0\0\0\0' else r.rstrip(b'\0')).decode('latin1'); v, sc, ty, cl, na = struct.unpack_from('<IhHBB', obj, o + 8)
        nm[i] = s
        if sc > 0 and cl == 2: where[s] = sc
        i += 1 + na
    def sec(k): h = struct.unpack_from('<8sIIIIIIHHI', obj, 20 + op + 40 * (k - 1)); return obj[h[4]:h[4] + h[3]], [struct.unpack_from('<IIH', obj, h[5] + 10 * j) for j in range(h[7])]
    return nm, where, sec
NM, WHERE, SEC = coff()
AT = {'?CheckCRC@CPersistContext@@IAEXPBD@Z': CRC, '?WriteSLONG@CDataOutputStream@@QAEXJ@Z': WSL, '?WriteFloat@CDataOutputStream@@QAEXM@Z': WFL, '?WriteEBOOL@CDataOutputStream@@QAEX_N@Z': WBO, '??_C@_00CNPNBAHC@?$AA@': EMPTY,
      **{'?TransferBinaryIn@?$CPersistTraits@%s@@QAEXAAVCMemoryDataInputStream@@AA%s@Z' % (t, t): a for t, a in RD.items()}}
def copy(t):
    """the copy at COPY, its address fields filled with the addresses of Fable.exe"""
    b, rel = SEC(WHERE['??$Transfer@%s@CPersistContext@@QAEXAA%s@Z' % (t, t)]); b = bytearray(b)
    for o, s, ty in rel: a = struct.unpack_from('<I', b, o)[0] + AT[NM[s]]; struct.pack_into('<I', b, o, a if ty == 6 else (a - COPY - o - 4) & 0xffffffff)
    return bytes(b), {o for o, _, _ in rel}
def blocks(code, base):
    I = list(md.disasm(code, base)); L = {base}
    for k, i in enumerate(I):
        if i.group(C.CS_GRP_JUMP): L.add(i.operands[0].imm); L.add(i.address + i.size)
    return I, {a for a in L if base <= a < base + len(code)}
class Run:
    def __init__(s):
        s.u = u = U.Uc(U.UC_ARCH_X86, U.UC_MODE_32); u.mem_map(0x400000, 0x1800000)
        for b, z, d in IM: u.mem_write(b, d)
        for b in (COPY, DATA, STACK, END): u.mem_map(b, 0x10000)
        u.hook_add(U.UC_HOOK_CODE, s.code)
        u.hook_add(U.UC_HOOK_MEM_READ, s.read, begin=STACK + 0xFF8, end=STACK + 0xFFB); s.reads = 0
        for a in (CRC, WSL, WFL, WBO, OVER): u.hook_add(U.UC_HOOK_BLOCK, s.stub, begin=a, end=a)
    def g(s, a): return struct.unpack('<I', s.u.mem_read(a, 4))[0]
    def code(s, u, a, n, _): s.seen.add(a)
    def read(s, u, kind, a, n, v, _): s.reads += u.reg_read(X.UC_X86_REG_EIP) not in (0x431113, 0x452056)      # the home's traits value lies at its frame pointer - 4
    def stub(s, u, a, n, _):
        sp = u.reg_read(X.UC_X86_REG_ESP); cx = u.reg_read(X.UC_X86_REG_ECX); x = s.g(sp + 4)
        if a == CRC: s.log.append(('CheckCRC', cx, x, bytes(u.mem_read(x, 8)).split(b'\0')[0])); k = 1
        elif a in (WSL, WFL, WBO): s.log.append(({WSL: 'WriteSLONG', WFL: 'WriteFloat', WBO: 'WriteEBOOL'}[a], cx, x & 255 if a == WBO else x)); k = 1
        else:
            z = s.g(sp + 8); s.log.append(('Overflow', cx, z)); p = s.g(STR + 4); u.mem_write(x, bytes(u.mem_read(BUF + p, z))); u.mem_write(STR + 4, struct.pack('<I', p + z)); u.mem_write(STR + 12, struct.pack('<I', BUF + p + z)); u.mem_write(STR + 20, struct.pack('<I', 7)); k = 2
        for r in (X.UC_X86_REG_EAX, X.UC_X86_REG_ECX, X.UC_X86_REG_EDX): u.reg_write(r, 0xA5A5A5A5)      # what a call may change
        u.reg_write(X.UC_X86_REG_EIP, s.g(sp)); u.reg_write(X.UC_X86_REG_ESP, sp + 4 + 4 * k)
    def go(s, at, c):
        u = s.u; s.log = []; s.seen = set(); mode, val, bits, left, noise = c; R = random.Random(noise); F = lambda n: bytes(R.randrange(256) for _ in range(n))
        u.mem_write(DATA, F(0x500)); u.mem_write(BUF, F(64)); u.mem_write(STACK, F(0x2000)); u.mem_write(VAL, struct.pack('<I', val)); u.mem_write(BUF, struct.pack('<I', bits))
        u.mem_write(CTX + 0x18, struct.pack('<I', mode & 0xffffffff)); u.mem_write(CTX + 0x24, struct.pack('<II', STR, OUT)); u.mem_write(STR + 4, struct.pack('<I', 0)); u.mem_write(STR + 12, struct.pack('<III', BUF, 64, left))
        u.mem_write(STACK + 0x1000, struct.pack('<II', END, VAL)); keep = dict(zip((X.UC_X86_REG_EBX, X.UC_X86_REG_ESI, X.UC_X86_REG_EDI, X.UC_X86_REG_EBP), (0x11111111, 0x22222222, 0x33333333, 0x44444444)))
        for r, v in keep.items(): u.reg_write(r, v)
        u.reg_write(X.UC_X86_REG_ESP, STACK + 0x1000); u.reg_write(X.UC_X86_REG_ECX, CTX); u.reg_write(X.UC_X86_REG_EAX, 0x55555555); u.reg_write(X.UC_X86_REG_EDX, 0x66666666)
        u.reg_write(X.UC_X86_REG_FPCW, 0x27F); u.reg_write(X.UC_X86_REG_FPTAG, 0xffff); u.reg_write(X.UC_X86_REG_FPSW, 0)
        try: u.emu_start(at, END, count=400); err = '' if u.reg_read(X.UC_X86_REG_EIP) == END else 'does not return'
        except U.UcError as e: err = str(e)
        return (s.log, bytes(u.mem_read(DATA, 0x500)), bytes(u.mem_read(BUF, 64)), [u.reg_read(r) for r in keep], u.reg_read(X.UC_X86_REG_ESP), u.reg_read(X.UC_X86_REG_FPSW) & 0x3800, bytes(u.mem_read(STACK + 0x1008, 64)), err), set(s.seen)
VALUES = [0, 1, 0x80000000, 0xFFFFFFFF, 0x7FFFFFFF, 0x3F800000, 0xBF000000, 0x00000001, 0x807FFFFF, 0x7F800000, 0xFF800000, 0x7FC00000, 0x7F800001, 0x42F6E979, 0x12345678]      # with infinities, not-a-numbers and denormals
CASES = [(m, v, VALUES[(k * 7 + m) % len(VALUES)], left, 1000 * m + 10 * k + left) for m in (0, 1, 2, 3, 4, 5, -1) for k, v in enumerate(VALUES) for left in (0, 1, 3, 4, 5, 8, 64)]
def mistake(i, rel):
    """one mistake in one instruction: (new bytes, what it is)"""
    b = bytearray(i.bytes); o = i.address - COPY; fld = [x - o for x in rel if o <= x < o + i.size]; op = i.operands
    if i.group(C.CS_GRP_CALL): a = (struct.unpack_from('<I', b, 1)[0] + i.address + 5) & 0xffffffff; n = {CRC: WSL, WSL: CRC, WFL: CRC, WBO: CRC}.get(a, CRC); struct.pack_into('<I', b, 1, (n - i.address - 5) & 0xffffffff); return bytes(b), 'another function is called'
    if fld: struct.pack_into('<I', b, fld[0], struct.unpack_from('<I', b, fld[0])[0] + 1); return bytes(b), 'the address one byte further'
    if i.mnemonic in ('je', 'jne'): b[0] ^= 1; return bytes(b), 'the opposite test'
    if i.disp_size: b[i.disp_offset] = (b[i.disp_offset] + 4) & 255; return bytes(b), 'the word 4 bytes further'
    if i.mnemonic == 'ret': b[1] += 4; return bytes(b), 'one argument too many'
    return b'\x90' * i.size, 'left out'
run = Run(); print('%d runs for each function: modes 0 to 4, 5 and -1; %d values; 0, 1, 3, 4, 5, 8 or 64 bytes left in the chunk of the stream' % (len(CASES), len(VALUES)))
ONLY = {v: k for k, v in TEXT.items()}.get(sys.argv[4]) if len(sys.argv) > 4 else None; DONE = []
for t, (h, n) in HOME.items():
    if ONLY and t != ONLY or '??$Transfer@%s@CPersistContext@@QAEXAA%s@Z' % (t, t) not in WHERE or len(copy(t)[0]) >= n: continue      # not in the object, or equal to the home
    c, rel = copy(t); hc = rd(h, n); run.u.mem_write(COPY, c); HI, HB = blocks(hc, h); CI, CB = blocks(c, COPY); sh = set(); sc = set(); bad = 0; kinds = collections.Counter(); base = {}
    print('\n== Transfer<%s> : home 0x%08X, %d bytes; copy in 0x%s, %d bytes' % (TEXT[t], h, n, ROW, len(c)))
    for k in range(max(len(HI), len(CI))): f = lambda I, b: '%-3x %-5s %-26s' % (I[k].address - b, I[k].mnemonic, I[k].op_str) if k < len(I) else ' ' * 36; print('   ' + f(HI, h) + ' | ' + f(CI, COPY))
    reads = 0
    for x in CASES:
        run.reads = 0; a, s = run.go(h, x); reads += run.reads; b, s2 = run.go(COPY, x); sh |= s; sc |= s2; base[x] = a; bad += a != b or a[7] != ''; kinds['%d: %s' % (x[0], ' '.join(l[0] for l in a[0]))] += 1
    print('   calls by mode: ' + '; '.join('%s (%d)' % q for q in sorted(kinds.items()))); print('   different results: %d of %d; blocks run: home %d/%d, copy %d/%d' % (bad, len(CASES), len(HB & sh), len(HB), len(CB & sc), len(CB)))
    plant = rd(RD[t], 2); run.u.mem_write(RD[t], b'\x8b\x01'); run.u.ctl_remove_cache(RD[t], RD[t] + 16); run.reads = 0; run.go(h, (2, 1, 1, 64, 1)); seen = run.reads; run.u.mem_write(RD[t], plant); run.u.ctl_remove_cache(RD[t], RD[t] + 16)
    print('   reads of the home\'s traits value in all runs: %d; with a planted reader that loads it: %d' % (reads, seen)); DONE.append(t)
    found = 0
    for i in CI:
        nb, what = mistake(i, rel); o = i.address - COPY; run.u.mem_write(COPY, c[:o] + nb + c[o + i.size:]); run.u.ctl_remove_cache(COPY, COPY + 0x1000); q = sum(run.go(COPY, x)[0] != base[x] for x in CASES); found += q > 0
        print('   mistake at +%02x %-5s %-26s %-28s %s' % (o, i.mnemonic, i.op_str, what, 'found in %d runs' % q if q else 'NOT FOUND'))
    run.u.mem_write(COPY, c); run.u.ctl_remove_cache(COPY, COPY + 0x1000); print('   mistakes found %d / %d' % (found, len(CI)))
print('\ncompared in 0x%s: %s' % (ROW, ' '.join(TEXT[t] for t in DONE)))
