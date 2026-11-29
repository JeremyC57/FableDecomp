#!/usr/bin/env python3
"""einitev505.py <b> <wd_owner_objects> <vland_log_of_owners>: NF505 item 3 evidence that each (owner, thunk) einit_thunks line takes the
thunk's address from the owner's COMPILED `push offset _$E2` relocation, not from a body match. Per THIN.tsv line (owner, thunk):
  (1) the compiled owner object's `_$E1` section holds exactly one relocation to `_$E2`, a dir32 (type 6) whose opcode byte is 0x68
      (push imm32): its offset k inside `_$E1`;
  (2) the owner's RETAIL bytes (catalog) at the same offset k-1 are 0x68 and the imm32 at k equals the thunk address (read, never written);
  (3) vland's reloc identity for the owner names `_$E2 -> <thunk>` (RELOC_NAME / RELOC_CONFLICT line), when the log has one;
  (4) control: the body-match alternative. The 10-byte `mov ecx,imm32 ; jmp rel32` thunks of the same destructor are listed, with the
      count that a relocation-masked compare cannot tell apart (every CCharString thunk grades alike with relocations masked).
Writes batches/<b>/EINIT_EVIDENCE.tsv (no bytes, only verdicts and addresses)."""
import sys, os, re, struct, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); import nf
W = str(nf.A); b, wd, vlog = sys.argv[1:4]; B = W + '/batches/' + b
cat = nf.catalog(); vl = open(vlog, errors='replace').read() if os.path.exists(vlog) else ''
th = [l.rstrip('\n').split('\t') for l in open(B + '/THIN.tsv').read().splitlines()[1:]]
# (4) body-alike thunks: same length-10 shape, same jmp target; masked compare = opcode bytes only
def shape(a):
    x = cat.get(a); 
    if not x: return None
    d = bytes.fromhex(x['bytes'])
    if len(d) >= 10 and d[0] == 0xB9 and d[5] == 0xE9: return (d[0], d[5], (int(a, 16) + 10 + struct.unpack_from('<i', d, 6)[0]) & 0xffffffff)
    return None
alike = collections.defaultdict(list)
for a in cat:
    if a.startswith('0122') or a.startswith('0121'):
        s = shape(a)
        if s: alike[s[2]].append(a)
out = ['row\tthunk\tE1_push_E2_reloc\tretail_push_operand_is_thunk\tvland_reloc_identity\tmasked_body_alike_thunks\tverdict']
for own, t, X, lab, old in th:
    o = '%s/%s/%s/%s/%s.obj' % (wd, own[:2], own[2:4], own, own)
    if not os.path.exists(o): out.append('\t'.join([own, t, 'NO_OBJ', '-', '-', '-', 'HOLD'])); continue
    secs, sl = nf.coff(o)
    e1 = [(v, s_) for i, n, v, s_, ty, sc in sl if n == '_$E1' and s_ > 0]
    if len(e1) != 1: out.append('\t'.join([own, t, 'E1 x%d' % len(e1), '-', '-', '-', 'HOLD'])); continue
    v, s_ = e1[0]; sec = secs[s_ - 1]
    rr = [(off - v, ty) for off, sy, ty in sec['rel'] if sy == '_$E2']
    ok1 = len(rr) == 1 and rr[0][1] == 6 and sec['data'][v + rr[0][0] - 1] == 0x68
    k = rr[0][0] if rr else -1
    rb = bytes.fromhex(cat[own]['bytes'])
    ok2 = ok1 and k >= 1 and len(rb) >= k + 4 and rb[k - 1] == 0x68 and struct.unpack_from('<I', rb, k)[0] == int(t, 16)
    m = re.search(r'^' + own + r'\s+WARN RELOC_(NAME|CONFLICT): _\$E2 -> (?:0x)?([0-9a-fA-F]{8})', vl, re.M)
    v3 = ('names 0x%s' % m.group(2).upper()) + (' = thunk' if m.group(2).lower() == t else ' != thunk') if m else 'no line (the thin row grades _$E2 at the thunk)'
    s4 = shape(t); n4 = len(alike.get(s4[2], [])) if s4 else 0
    ok3 = (not m) or m.group(2).lower() == t
    out.append('\t'.join([own, t, 'one dir32 _$E2 at E1+%d after a push opcode' % k if ok1 else 'NO', 'yes' if ok2 else 'NO', v3,
                          '%d thunks share this destructor and shape' % n4, 'OK' if (ok1 and ok2 and ok3) else 'HOLD']))
open(B + '/EINIT_EVIDENCE.tsv', 'w').write('\n'.join(out) + '\n'); print('\n'.join(out))
