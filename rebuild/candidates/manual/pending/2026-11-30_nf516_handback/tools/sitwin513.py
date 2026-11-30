#!/usr/bin/env python3
"""sitwin513.py <ctor> <target> <caller>...: mnemonics between the last push before each <ctor> call and the next <target> call, with a
running esp delta (push/pop/sub/add esp; callee cleanup read from the callee's own `ret N`), and the object operand at both calls
normalised to the esp at the window start. No bytes."""
import struct, sys, csv, os, capstone
EXE = os.environ['FABLE_EXE']; ROOT = '/home/user/FableDecomp'; data = open(EXE, 'rb').read()
pe = struct.unpack_from('<I', data, 0x3C)[0]; nsec = struct.unpack_from('<H', data, pe + 6)[0]
optsz = struct.unpack_from('<H', data, pe + 20)[0]; opt = pe + 24; base = struct.unpack_from('<I', data, opt + 28)[0]
secs = [struct.unpack_from('<IIII', data, opt + optsz + i * 40 + 8) for i in range(nsec)]
def off(rva):
    for vsz, va, rsz, raw in secs:
        if va <= rva < va + max(vsz, rsz): return raw + rva - va
starts = sorted({int(r['address'], 16) for r in csv.DictReader(open(ROOT + '/rebuild/manifest/functions.tsv', encoding='utf-8-sig'), delimiter='\t') if r.get('address')})
nxt = {starts[i]: starts[i + 1] for i in range(len(starts) - 1)}
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); md.detail = True
def dis(f): o = off(f - base); return list(md.disasm(data[o:o + nxt[f] - f], f))
def cleanup(f):
    n = 0
    for i in dis(f):
        if i.mnemonic == 'ret' and i.operands: n = max(n, i.operands[0].imm)
    return n
ctor, tgt = int(sys.argv[1], 16), int(sys.argv[2], 16)
for f in [int(x, 16) for x in sys.argv[3:]]:
    ins = dis(f); ci = [k for k, i in enumerate(ins) if i.mnemonic == 'call' and i.operands[0].type == capstone.x86.X86_OP_IMM and (i.operands[0].imm & 0xFFFFFFFF) == ctor]
    for k in ci:
        # walk back to the first push of the ctor's argument block (cleanup bytes / 4 pushes)
        need = cleanup(ctor); j = k; pushed = 0
        while j > 0 and pushed < need:
            j -= 1
            if ins[j].mnemonic == 'push': pushed += 4
        esp = 0; objs = []; trace = []
        for i in ins[j:]:
            m, o = i.mnemonic, i.op_str
            if m == 'lea' and o.startswith('ecx, [esp'):
                d = int(o.split('+')[1].strip(' ]'), 16) if '+' in o else 0; ecxobj = d + esp
            if m == 'call' and i.operands[0].type == capstone.x86.X86_OP_IMM:
                t = i.operands[0].imm & 0xFFFFFFFF
                if t in (ctor, tgt): objs.append((f'{t:08x}', hex(ecxobj)))
                trace.append(f'call {t:08x}')
                if t == tgt: break
                esp += cleanup(t)
                continue
            trace.append(f'{m} {o}')
            if m == 'push': esp -= 4
            elif m == 'pop': esp += 4
            elif m == 'sub' and o.startswith('esp,'): esp -= int(o.split(',')[1], 16)
            elif m == 'add' and o.startswith('esp,'): esp += int(o.split(',')[1], 16)
        same = len({b for a, b in objs}) == 1 and len(objs) == 2
        print(f'{f:08x}\tctor_cleanup={need}\tobject_at_ctor={objs[0][1] if objs else "?"}\tobject_at_target={objs[1][1] if len(objs) > 1 else "?"}\tsame_object={"y" if same else "n"}\twindow={" ; ".join(trace)}')
