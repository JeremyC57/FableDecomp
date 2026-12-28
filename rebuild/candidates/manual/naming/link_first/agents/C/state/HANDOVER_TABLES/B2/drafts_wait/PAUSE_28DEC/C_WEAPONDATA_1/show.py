import sys; sys.path.insert(0,'$S/lanes/CD2/lt/w'); import sys as _s
A=_s.argv[1:]; _s.argv=_s.argv[:1]
import cmp as Q
b=bytes(Q.fn.rd(0x5bf414,110)); print('\n'.join(f'{z.address:x} {z.mnemonic} {z.op_str}' for z in Q.c.disasm(b,0x5bf414)))
