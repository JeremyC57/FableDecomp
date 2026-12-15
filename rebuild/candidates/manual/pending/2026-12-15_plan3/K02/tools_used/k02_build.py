#!/usr/bin/env python3
"""k02_build.py EQ.tsv KITDIR : build PLAN3 kit K02 (rtti_conflict deleting destructors as Option S thin rows) in the worktree (cwd), stage it
in KITDIR and restore the worktree. EQ.tsv: address, parent (a landed vptr-storing unit whose object emits ??_G<C> with retail's bytes, from
k02_screen.py). The parent chosen per address is the lowest-address one (retail's linker keeps the first definer in link order)."""
import collections, csv, hashlib, json, os, re, shutil, subprocess, sys
S = os.environ['S']; ROOT = os.getcwd()
LT = 'tools/decomp_pipeline/linux_lane/lane_tools'; CO = LT + '/coordinator'; NB = LT + '/naming_batch'
T2 = S + '/names3/tools02/new'
sys.path.insert(0, CO); sys.path.insert(0, T2 + '/' + NB)
from objeq_rename import coff
import census_pairs as CP
EQ, KD = sys.argv[1:3]
ADV = 'rebuild/candidates/manual/pending/2026-12-15_plan3/K02'
sh = lambda c: subprocess.run(c, capture_output=True, text=True)
sha = lambda b: hashlib.sha1(b).hexdigest()
ent = CP.catalog(ROOT); code = CP.retail_bytes(ROOT)
par = {}
for l in open(EQ):
    a, v = l.split()
    if a not in par or int(v, 16) < int(par[a], 16): par[a] = v
rtti_vt = {}
for r in csv.reader(open('rebuild/manifest/rtti-vtables.tsv'), delimiter='\t'):
    if len(r) > 3 and r[2].isdigit(): rtti_vt.setdefault(r[3].lower(), (r[0], r[1], r[2]))
psets = collections.defaultdict(set)
for fn, lab in (('egor_pdb_names.tsv', 'Ego_r'), ('fablewin_pdb_names.tsv', 'FableWin')):
    for l in open('ghidra_out/' + fn, encoding='utf-8', errors='replace'):
        q = l.rstrip('\n').split('\t')
        if len(q) > 1: psets[q[1]].add(lab)
O = S + '/names3/k02/bobj'; os.makedirs(O, exist_ok=True)
def flags(kv): return [f for f in kv.get('CompilerFlags', '').split() if f not in ('/O2', '/Oy', '/W3')]
def cc(src, obj, fl):
    r = sh(['python3', '-I', LT + '/c32x/fx/cc.py', src, obj] + fl); return r.returncode == 0 and os.path.exists(obj)
def deldtor(path):
    secs, syms = coff(path)
    return secs, syms, [s for s in syms.values() if re.match(r'^\?\?_[GE]', s['name']) and s['sec'] > 0]
P_, miss = CP.pairs(ROOT, S + '/census/cache', ent=ent); B = CP.binders(P_)
tab = [l.split('\t') for l in open('rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]]
tabd = {(q[0], q[1]): q[2] for q in tab if len(q) > 2}
orc = {l.split('\t')[0]: l.split('\t') for l in open('rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]}
man = {}
for l in open('rebuild/manifest/functions.tsv', encoding='utf-8-sig', errors='replace').read().splitlines()[1:]:
    q = l.split('\t'); man[q[0].lower().replace('0x', '')] = q
files, cat_ed, own, opt, leq, ss, ren, tch, orac, mrel, pkd, rep = [], [], [], [], [], [], [], [], [], [], [], []
for a in sorted(par):
    v = par[a]; kv = ent[a]; kvp = ent[v]
    sp, tp = 'rebuild/src/compiled/' + kv['Source'], 'rebuild/tests/' + kv['TestSource']
    psrc = kvp['Source']
    # the HEAD row: its defined deleting destructor
    ho = f'{O}/{a}.head.obj'; po = f'{O}/{v}.parent.obj'
    assert cc(sp, ho, flags(kv)), ('head compile', a); assert cc('rebuild/src/compiled/' + psrc, po, flags(kvp)), ('parent compile', v)
    _, hsy, hd = deldtor(ho); cs = P_.get(a + '#self', '')
    if len(hd) > 1: hd = [s for s in hd if s['name'] == cs]
    assert len(hd) == 1, (a, cs, [s['name'] for s in hd]); hl = hd[0]['name']
    cls, vt, slot = rtti_vt[a]; assert '::' not in cls and '<' not in cls, cls
    nl = '??_G%s@@UAEPAXI@Z' % cls
    psecs, psy, pdd = deldtor(po); pd = [s for s in pdd if s['name'] == nl]; assert pd, (a, 'parent does not emit', nl)
    # relocation names, HEAD leaf v parent COMDAT: positional pairs that differ go in the LEAFEQ map (at most one)
    hsecs, hsyms, _ = deldtor(ho)
    hrel = [hsyms[i]['name'] for o_, i, t_ in hsecs[hd[0]['sec'] - 1]['rel']]; prel = [psy[i]['name'] for o_, i, t_ in psecs[pd[0]['sec'] - 1]['rel']]
    mp = [(x, y) for x, y in zip(hrel, prel) if x != y]; assert len(hrel) == len(prel) and len(mp) <= 1, (a, hrel, prel)
    leq.append([a, hl, nl] + (list(mp[0]) if mp else []))
    base = re.sub(r'[^A-Za-z0-9]', '', cls)
    nsp = os.path.dirname(kv['Source']) + '/%s_ScalarDeletingDestructor_%s.cpp' % (base, a)
    ntp = os.path.dirname(kv['TestSource']) + '/%s_ScalarDeletingDestructor_%s_test.cpp' % (base, a)
    sets = sorted(set(psets.get(nl, ())) | set(psets.get(nl.replace('??_G', '??_E'), ())))
    old = open(sp, encoding='utf-8', errors='replace').read()
    m_ = re.search(r'^// Leaf:\s*(\S+)', old, re.M); oldleaf = m_.group(1) if m_ else '(none)'
    pfl = kvp.get('CompilerFlags', '')
    body = [
        "// %s::`scalar deleting destructor'(unsigned int): the deleting destructor in slot %s of %s's vftable 0x%s" % (cls, slot, cls, vt.upper()),
        '// Leaf: %s' % nl]
    if pfl: body.append('// Flags: %s' % pfl)
    body += [
        '// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s, %d bytes.' % (a.upper(), len(code[a])),
        "// Identity: retail RTTI places 0x%s in slot %s of %s's vftable 0x%s (rebuild/manifest/rtti-vtables.tsv; ghidra_out/labels_rtti_port_dtors.tsv)," % (a.upper(), slot, cls, vt.upper()),
        '//   and %s names the class (the tracker reads this spelling as agree_pdb). The body is scalar (`test byte ptr [esp+4],1`), so the' % (' and '.join(sets) if sets else 'the PDB name sets'),
        "//   kind is ??_G; retail has no ICF (GOTCHAS 458), so this address is %s's own copy, not %s's." % (cls, hl),
        '// Option S thin row (owner ruling 2026-11-24; the rtti_conflict route, EXTRA_RULES 2026-12-15): the landed unit 0x%s constructs %s,' % (v.upper(), cls),
        '//   stores its vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail\'s here; it is included',
        '//   below with no code of its own, and compiled with that unit\'s catalog flags.',
        '// Naming kit K02 (PLAN3): was %s, a generated copy of another class\'s deleting destructor' % hl,
        '//   (its Leaf line read `%s`); its row-local class model is gone with it.' % oldleaf,
        '#include "../src/compiled/%s"' % psrc, '']
    new_src = '\n'.join(body).encode()
    os.makedirs(os.path.dirname('rebuild/src/compiled/' + nsp), exist_ok=True)
    tb = open(tp, 'rb').read()
    files.append(('rebuild/src/compiled/' + nsp, new_src, 'add', '')); files.append(('rebuild/tests/' + ntp, tb, 'add', ''))
    files.append((sp, None, 'delete', sha(open(sp, 'rb').read()))); files.append((tp, None, 'delete', sha(tb)))
    cat_ed += [(a, 'Source', kv['Source'], nsp), (a, 'TestSource', kv['TestSource'], ntp)]
    if kv.get('Module') != cls: cat_ed.append((a, 'Module', kv['Module'], cls))
    if kv.get('CompilerFlags', '') != pfl: cat_ed.append((a, 'CompilerFlags', kv.get('CompilerFlags', '-') or '-', pfl))
    on = "%s::`scalar deleting destructor'" % cls
    if orc[a][1] != on: orac.append((a, 'name', orc[a][1], on))
    m = man.get(a)
    if m and (m[1] != "`scalar deleting destructor'" or m[2] != cls): mrel.append((a, cls, "`scalar deleting destructor'", m[1], m[2]))
    own.append((a, nl)); opt.append((a, v)); ss.append((a, nl, 'RELOCATION_MATCH', nl)); ren.append((hl, a))
    # table: the old self at a, and the new name
    rest = sorted(B.get((hl, a), set()) - {a})
    if (hl, a) in tabd and not rest: tch.append(('delete', hl, a, tabd[(hl, a)], 'naming kit K02: 0x%s is %s (RTTI slot %s of 0x%s); the thin row no longer defines %s and no other landed row binds it here' % (a.upper(), nl, slot, vt.upper(), hl)))
    if (nl, a) not in tabd: tch.append(('add', nl, a, v, 'naming kit K02: the RTTI deleting destructor, bound by the vftable store of 0x%s' % v.upper()))
    rep.append((a, cls, v, hl, len(code[a]), 'map ' + ' -> '.join(mp[0]) if mp else 'no map', ','.join(rest) or '-'))
json.dump(dict(files=[(p, None if b is None else b.decode(), k, h) for p, b, k, h in files], cat=cat_ed, own=own, opt=opt, leq=leq, ss=ss, ren=ren, tch=tch, orac=orac, mrel=mrel, rep=rep),
          open(KD + '/_build.json', 'w'), indent=0)
for r in rep: print(*r, sep='\t')
