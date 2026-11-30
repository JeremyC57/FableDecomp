#!/usr/bin/env python3
"""sit513.py <target> <ctor> <vftable> <caller>...: NF514 item 1, SitDown's second source. For each caller, every call / jmp to <target>
and to <ctor>, with the `ecx` operand the caller loaded last before it (lea ecx,[esp/ebp+N] / mov ecx,reg), and any direct store of
<vftable>; then whether a <target> call's object operand equals a <ctor> call's object operand (the same stack object). Mnemonics and
operand text only, no bytes."""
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
tgt, ctor, vt = (int(x, 16) for x in sys.argv[1:4])
for f in [int(x, 16) for x in sys.argv[4:]]:
    o = off(f - base); ecx = '?'; tcalls = []; ccalls = []; vst = []; regs = {}
    for ins in md.disasm(data[o:o + nxt[f] - f], f):
        ops = ins.op_str
        if ins.mnemonic in ('lea', 'mov') and ops.startswith('ecx,'):
            src = ops.split(',', 1)[1].strip(); ecx = regs.get(src, src)
        elif ins.mnemonic in ('lea', 'mov') and ops.split(',')[0] in ('esi', 'edi', 'ebx', 'eax', 'edx'):
            regs[ops.split(',')[0]] = ops.split(',', 1)[1].strip() if ins.mnemonic == 'lea' else regs.get(ops.split(',', 1)[1].strip(), ops.split(',', 1)[1].strip())
        if ins.mnemonic in ('call', 'jmp') and ins.operands and ins.operands[0].type == capstone.x86.X86_OP_IMM:
            t = ins.operands[0].imm & 0xFFFFFFFF
            if t == tgt: tcalls.append(f'+0x{ins.address - f:x} {ins.mnemonic} ecx={ecx}')
            if t == ctor: ccalls.append(f'+0x{ins.address - f:x} {ins.mnemonic} ecx={ecx}')
        if ins.mnemonic == 'mov' and len(ins.operands) == 2 and ins.operands[1].type == capstone.x86.X86_OP_IMM and (ins.operands[1].imm & 0xFFFFFFFF) == vt:
            vst.append(f'+0x{ins.address - f:x} {ops.split(",")[0]}')
    tobj = {c.split('ecx=')[1] for c in tcalls}; cobj = {c.split('ecx=')[1] for c in ccalls}
    print(f'{f:08x}\ttarget_calls={"; ".join(tcalls) or "-"}\tctor_calls={"; ".join(ccalls) or "-"}\tvftable_stores={"; ".join(vst) or "-"}\tsame_object={"y" if tobj & cobj else "n"}')
