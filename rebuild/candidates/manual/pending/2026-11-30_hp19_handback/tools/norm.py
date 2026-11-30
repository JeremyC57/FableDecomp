#!/usr/bin/env python3
"""norm.py <lst> [base-hex]: mnemonic stream of a lst.py listing, offset column dropped, call targets -> CALL, jump targets
rebased to function offsets (base subtracted), relocated absolute operands -> [R]. Scratch only."""
import sys, re
base = int(sys.argv[2], 16) if len(sys.argv) > 2 else 0
for l in open(sys.argv[1]):
    if l.startswith('##'): continue
    m = re.match(r'\s*[0-9a-f]+\s+(\S+)\s*(.*)$', l.rstrip('\n'))
    if not m: continue
    mn, op = m.group(1), re.sub(r'\s+R:.*', '', m.group(2))
    if mn == 'call' and re.match(r'0x[0-9a-f]+$', op): op = 'CALL'
    elif mn.startswith('j') and re.match(r'0x[0-9a-f]+$', op): op = hex(int(op, 16) - base)
    op = re.sub(r'\[0x[0-9a-f]{5,}\]', '[R]', op); op = re.sub(r'\[0\]', '[R]', op)
    print(mn, op)
