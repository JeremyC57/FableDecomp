#!/usr/bin/env python3
"""gd_edit.py SURVEY.jsonl KITWORK ADDR... : the ??_G thin-row recipe (class A rows of gdtor_survey.py), applied to the worktree.
For each row: parent = a landed emitter whose ??_G COMDAT passes leafeq against the row's HEAD leaf, preferring one with no callee pair,
then the ??1 row the ??_G calls, then the lowest address. The row source becomes an Option S thin row (the 0x00741370 / 0x008D4720 form).
Every other landed emitter must then be comdat_cmp IDENTICAL to the parent's copy; a ctor row whose local CCombatActionBase model lacks the
virtual destructor (so its ??_G copy calls ~CCreatureActionBase) gets that one declaration (FIX) and must then be IDENTICAL, else the row
is skipped. Writes KITWORK/KIT.tsv, HAND.tsv, PLAN.json. Reserved addresses (reserved.py) are never touched."""
import os, sys, json, re, subprocess, struct
A = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, A)
import autoport as AP, reserved, gdtor_survey as G
W = AP.W; KT = AP.LT + '/coordinator/kit'; rb = AP.CP.retail_bytes(W)
vt = {}
for l in open(W + '/rebuild/manifest/rtti-vtables.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 3: vt.setdefault(q[3].lower(), []).append(q[:3])
NAMES = {}
for n in ('egod_carved_names', 'egor_pdb_names', 'fablewin_pdb_names', 'egod_pdb_names'):
    p = W + '/ghidra_out/%s.tsv' % n
    if os.path.exists(p):
        for l in open(p, errors='replace'):
            q = l.rstrip('\n').split('\t')
            if len(q) > 1: NAMES.setdefault(q[1], set()).add(n)
_B = {}
def BOUND():
    if not _B:
        for l in open(W + '/rebuild/oracles/reloc_bindings.tsv', errors='replace'):
            q = l.rstrip('\n').split('\t')
            if len(q) > 1: _B.setdefault(q[0], set()).add(q[1].lower())
        for l in open(W + '/rebuild/oracles/self_symbols.tsv', errors='replace'):
            q = l.rstrip('\n').split('\t')
            if len(q) > 1: _B.setdefault(q[1], set()).add(q[0].lower())
    return _B
def cmp_(sym, a, b): return subprocess.run([sys.executable, KT + '/comdat_cmp.py', sym, a, b], capture_output=True, text=True).stdout.strip().splitlines()[-1] == 'IDENTICAL'
FIXOLD = re.compile(r'(class CCombatActionBase\s*:\s*public CCreatureActionBase\s*\{\s*\n\s*public:[ \t]*\n)')
def plan(r, work):
    addr, sym = r['addr'], r['sym']; cls = r['cls']; b = rb[addr]; i = b.find(b'\xe8')
    callee = '%08x' % ((int(addr, 16) + i + 5 + struct.unpack_from('<i', b, i + 1)[0]) & 0xffffffff)
    avoid = os.environ.get('GD_AVOID', '').split()   # parents respell_batch refused (their TU carries a NEQ pick-any copy at HEAD)
    good = [e for e in r['emitters'] if e['leafeq'] == 'PASS' and len(e['pairs']) <= 1 and not e['reserved'] and e['row'] not in avoid]
    if not good: return None, 'no free emitter passes leafeq'
    key = cls.split('::')[-1].replace('_', ''); good.sort(key=lambda e: (len(e['pairs']), 0 if e['row'] == callee else 1, 0 if key in e['file'] else 1, e['row'])); par = good[0]
    if G.flags_of(addr) != G.flags_of(par['row']): return None, 'catalog flags differ from the parent %s' % par['row']
    for old, new in par['pairs'].items():
        if reserved.why(callee): return None, 'callee is claimed (%s)' % reserved.why(callee)[:60]
        far = BOUND().get(new, set()) - {callee}
        if far: return None, 'callee name is bound at another address (%s at %s)' % (new, ','.join(sorted(far)[:2]))
        cs = AP.self_of(callee)
        if not (cs == new or (cs is None and new in NAMES)): return None, 'callee pair %s -> %s: 0x%s is %s' % (old[:40], new, callee, cs)
    po = G.obj_of(par['row']); fixes = []
    for e in r['emitters']:
        if e['row'] == par['row']: continue
        if e['reserved']: return None, 'emitter %s is reserved' % e['row']
        if cmp_(sym, po, G.obj_of(e['row'])): continue
        f = W + '/' + G.src_of(e['row']); t = open(f).read()
        if e['callees'][:1] == ['??1CCreatureActionBase@@UAE@XZ'] and par['callees'][:1] == ['??1CCombatActionBase@@UAE@XZ'] and len(FIXOLD.findall(t)) == 1 and '~CCombatActionBase' not in t:
            nt = FIXOLD.sub(lambda m: m.group(1) + '    virtual ~CCombatActionBase();                            // 0x0062E900 (Ego_r / FableWin ??1CCombatActionBase@@UAE@XZ): declared, so this unit\'s ??_G calls it as retail\'s does\n', t)
            o = work + '/fix_%s.obj' % e['row']; open(f, 'w').write(nt); ok, out = AP.cc(f, o, G.flags_of(e['row']))
            if ok and cmp_(sym, po, o): fixes.append(e['row']); continue
            open(f, 'w').write(t)
        return None, 'emitter %s has a DIFFERENT copy and no known fix (%s)' % (e['row'], ' '.join(e['callees'])[:80])
    return dict(addr=addr, sym=sym, cls=cls, parent=par['row'], pairs=par['pairs'], callee=callee, fixes=fixes, slot=vt.get(addr), sets=sorted(NAMES.get(sym, []))), ''
def thin(p):
    a = p['addr']; par = p['parent']; cls = p['cls']; ps = AP.self_of(par) or ''; hs = AP.self_of(a); v = p['slot'][0]
    callee_name = (list(p['pairs'].values()) or [None])[0] or AP.self_of(p['callee']) or ''
    und = AP.undname(callee_name) or callee_name; und = re.sub(r'^(public|protected|private): (virtual )?__thiscall ', '', und).replace('(void)', '()')
    kind = 'the ??1 row' if par == p['callee'] else 'the constructor row' if ps.startswith('??0') else 'the landed row'
    ev = ('%s lists it (one PDB name set, used as proven, owner 2026-11-30).' % ', '.join(p['sets'])) if p['sets'] else 'No PDB name set lists a ??_G for this class; the name is the compiler\'s for that slot (basis: compiler, the 0x008D4720 form).'
    L = ['// %s::`scalar deleting destructor\'(unsigned int flags) -- the compiler-generated deleting destructor: %s 0x%s, then operator delete' % (cls, und, p['callee'].upper()),
         '//   when bit 0 of flags is set; returns this',
         '// Leaf: %s' % p['sym'],
         '// Retail: Fable.exe (TLC, VC7.1) @ 0x%s, %d bytes, thiscall, `ret 4`; vftable 0x%s slot %s (rebuild/manifest/rtti-vtables.tsv; RTTI .?AV%s@@).' % (a.upper(), len(rb[a]), v[1].upper(), v[2], cls),
         '// Identity: slot %s of the class\'s retail vftable; ??_G is VC7.1\'s scalar deleting destructor (no vector form in retail, GOTCHAS NF424).' % v[2],
         '//   ' + ev,
         '//   Was %s (a made-up stand-in).' % hs,
         '// TU: VC7.1 emits %s as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr or' % p['sym'],
         '//   destroys the class: %s 0x%s (%s), included below with no code of its own (the 0x008E3700 / 0x00741370' % (kind, par.upper(), os.path.basename(G.src_of(par))),
         '//   precedent). Option S: one retail compiland.',
         '#include "../src/compiled/%s"' % G.src_of(par)[len('rebuild/src/compiled/'):], '']
    return '\n'.join(L)
if __name__ == '__main__':
    sv, work = sys.argv[1:3]; want = [x.lower() for x in sys.argv[3:]]; os.makedirs(work, exist_ok=True)
    R = {json.loads(l)['addr']: json.loads(l) for l in open(sv)}
    kit = ['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']; hand = ['owner\told\tnew\ttarget']; plans = []; skipped = []
    for a in want:
        r = R.get(a)
        if not r or r['cls_'] != 'A' or reserved.why(a): skipped.append((a, 'not a class A row / reserved')); continue
        p, why = plan(r, work)
        if not p: skipped.append((a, why)); continue
        open(W + '/' + G.src_of(a), 'w').write(thin(p)); plans.append(p)
        kit.append('%s\tE1\trespell\tX_self\tself_other\t%s\t%s\t' % (a, p['sym'], a))
        for old, new in p['pairs'].items(): kit.append('%s\tB5\trespell\tP_self\tbinder_other\t%s\t%s\t' % (p['callee'], new, a))
        for f in p['fixes']: hand.append('%s\t??1CCreatureActionBase@@UAE@XZ\t??1CCombatActionBase@@UAE@XZ\t' % f)
    open(work + '/KIT.tsv', 'w').write('\n'.join(kit) + '\n'); open(work + '/HAND.tsv', 'w').write('\n'.join(hand) + '\n')
    json.dump(dict(plans=plans, skipped=skipped), open(work + '/PLAN.json', 'w'), indent=1)
    for p in plans: print('PLAN', p['addr'], 'parent', p['parent'], 'pairs', len(p['pairs']), 'fixes', p['fixes'], 'sets', p['sets'])
    for s in skipped: print('SKIP', *s)
