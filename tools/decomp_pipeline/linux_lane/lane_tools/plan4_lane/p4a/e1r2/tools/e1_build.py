#!/usr/bin/env python3
"""e1_build.py PICK.tsv MEMBER.tsv SCREEN.json VTDIR KITDIR KIT : build a PLAN3 E1 thin-row kit (K02's route) from a screened pick list.
PICK.tsv: e1, ??_G, parent, head_leaf, n_map (e1m/plan.py + member.py + screen.py + selection). Run from the worktree root (FABLE_ROOT =
worktree). Writes KITDIR/stage/... and every kit table; the worktree itself is not changed. Objects come from the screen (OBJDIR = SCREEN.json's
dir/obj, compiled with catalog flags at the tip)."""
import collections, csv, hashlib, json, os, re, shutil, sys
S = os.environ['S']; LT = 'tools/decomp_pipeline/linux_lane/lane_tools'
sys.path.insert(0, LT + '/naming_batch'); sys.path.insert(0, LT + '/coordinator')
import census_pairs as CP
from objeq_rename import coff
PICK, MEM, SCR, VTD, KD, KIT = sys.argv[1:7]
ADV = 'rebuild/candidates/manual/pending/2026-12-15_plan3/' + KIT
OBJ = os.path.dirname(SCR) + '/obj'
sha = lambda b: hashlib.sha1(b).hexdigest()
ent = CP.catalog('.'); code = CP.retail_bytes('.')
P_, miss = CP.pairs('.', S + '/census/cache', ent=ent); B = CP.binders(P_)
scr = {r['e1']: r for r in json.load(open(SCR))}
mem = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(MEM) if not l.startswith('e1\t')}
rtti_vt = {}
for r in csv.reader(open('rebuild/manifest/rtti-vtables.tsv'), delimiter='\t'):
    if len(r) > 3 and r[2].isdigit(): rtti_vt.setdefault(r[3].lower(), (r[0], r[1], r[2]))
tab = collections.defaultdict(dict)
for l in open('rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) > 2: tab[(q[0], q[1])] = q[2]
orc = {l.split('\t')[0]: l.split('\t') for l in open('rebuild/oracles/auto-re-candidates.tsv', encoding='utf-8', errors='replace').read().splitlines()[1:]}
man = {}
for l in open('rebuild/manifest/functions.tsv', encoding='utf-8-sig', errors='replace').read().splitlines()[1:]:
    q = l.split('\t'); man[q[0].lower().replace('0x', '')] = q
ssd = {}
for l in open('rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 1: ssd[q[0].lower()] = q
files, cat_ed, own, opt, leq, ss, ren, tch, orac, mrel, vta, rep = [], [], [], [], [], [], [], [], [], [], [], []
vt_exp = {}
for l in open(PICK):
    a, g, v, hl, nm = l.rstrip('\n').split('\t')
    r = scr[a]; m = mem[a]; kv = ent[a]; kvp = ent[v]
    assert r['parent'] == v and r['head_leaf'] == hl and not r['why'] and r['map_ok'], a
    cls, vt, slot = rtti_vt[a]; assert '<' not in cls, cls
    mcls = '@'.join(reversed(cls.split('::')))   # (p4a) namespaced classes: N::C mangles as C@N
    assert re.fullmatch(r'\?\?_G%s@@[UME]AEPAXI@Z' % re.escape(mcls), g), (a, g, cls)   # public, protected or private virtual
    sp, tp = 'rebuild/src/compiled/' + kv['Source'], 'rebuild/tests/' + kv['TestSource']
    psrc = kvp['Source']; pfl = kvp.get('CompilerFlags', '')
    mp = [tuple(x) for x in r.get('map', [])]
    leq += [[a, hl, g] + list(p) for p in mp] or [[a, hl, g]]
    base = re.sub(r'[^A-Za-z0-9]', '', cls)
    nsp = os.path.dirname(kv['Source']) + '/%s_ScalarDeletingDestructor_%s.cpp' % (base, a)
    ntp = os.path.dirname(kv['TestSource']) + '/%s_ScalarDeletingDestructor_%s_test.cpp' % (base, a)
    objE, objF = m[6], m[7]; spG, spE = m[11], m[12]
    old = open(sp, encoding='utf-8', errors='replace').read()
    m_ = re.search(r'^// Leaf:\s*(\S+)', old, re.M); oldleaf = m_.group(1) if m_ else '(none)'
    spell = []
    if spG != '-': spG_ = spG.replace('Ego_d', 'Ego_d (egod_carved_names.tsv)'); spell.append('`%s` in %s' % (g, ' and '.join(spG_.split(','))))
    if spE != '-': spE_ = spE.replace('Ego_d', 'Ego_d (egod_carved_names.tsv)'); spell.append('`%s` (the vftable-slot alias) in %s' % (g.replace('??_G', '??_E', 1), ' and '.join(spE_.split(','))))
    body = [
        "// %s::`scalar deleting destructor'(unsigned int): the deleting destructor in slot %s of %s's vftable 0x%s" % (cls, slot, cls, vt.upper()),
        '// Leaf: %s' % g]
    if pfl: body.append('// Flags: %s' % pfl)
    body += [
        '// Retail: Fable.exe (TLC, VC7.1) function @ 0x%s, %d bytes.' % (a.upper(), len(code[a])),
        "// Identity: retail RTTI places 0x%s in slot %s of %s's vftable 0x%s (rebuild/manifest/rtti-vtables.tsv). The body is scalar" % (a.upper(), slot, cls, vt.upper()),
        "//   (`test byte ptr [esp+4],1`), so the kind is ??_G (GOTCHAS NF424). PDB spellings: %s." % '; '.join(spell),
        "// Unit: Ego_r and FableWin both list %s::`scalar deleting destructor' in one object, %s, the object that also holds 0x%s's own" % (cls, objE, v.upper()),
        "//   function %s." % mem[a][3],
        '// Option S thin row (owner ruling 2026-11-24; the rtti_conflict / RTTI deleting-destructor route, EXTRA_RULES 2026-12-15, K02): the landed',
        '//   unit 0x%s stores %s\'s vftable and emits this destructor as a pick-any COMDAT whose bytes and relocations equal retail\'s here;' % (v.upper(), cls),
        '//   it is included below with no code of its own, and compiled with that unit\'s catalog flags.',
        '// Naming kit %s (PLAN3 E1): was %s, a stand-in model of the deleting destructor' % (KIT, hl),
        '//   (its Leaf line read `%s`); the row-local model is gone with it.' % oldleaf,
        '#include "../src/compiled/%s"' % psrc, '']
    new_src = '\n'.join(body).encode()
    tb = open(tp, 'rb').read()
    # (names13) never rename a source (round 11 brief; the N1_E1C case-rename broke includers): the row's source is replaced in place
    # at its catalog path, the test stays as landed, and no Source / TestSource catalog edit is made
    files.append((sp, new_src, 'replace', sha(open(sp, 'rb').read())))
    if kv.get('Module') != cls: cat_ed.append((a, 'Module', kv.get('Module', '-') or '-', cls))
    if kv.get('CompilerFlags', '') != pfl: cat_ed.append((a, 'CompilerFlags', kv.get('CompilerFlags', '-') or '-', pfl or '-'))
    on = "%s::`scalar deleting destructor'" % cls
    if orc[a][1] != on: orac.append((a, 'name', orc[a][1], on))
    mm = man.get(a)
    if mm and (mm[1] != "`scalar deleting destructor'" or mm[2] != cls): mrel.append((a, cls, "`scalar deleting destructor'", mm[1], mm[2]))
    own.append((a, g)); opt.append((a, v)); ss.append((a, g, 'RELOCATION_MATCH', g)); ren.append((hl, a))
    # table: every line this HEAD row witnesses. The thin row binds what its parent binds (same text), so a pair the parent binds stays;
    # a pair others bind is rewitnessed to the lowest other binder; a pair nobody else binds is deleted.
    pp = set(P_.get(v, [])); hp = P_.get(a, [])
    for x, t in sorted(set(hp)):
        if tab.get((x, t)) != a: continue
        if (x, t) in pp: continue
        rest = sorted((B.get((x, t), set()) - {a}) | ({t} if t in ent and ((len(ssd.get(t, [])) > 1 and ssd[t][1] == x) or P_.get(t + '#self') == x) else set()))   # the target's own self binds it
        if rest: tch.append(('rewitness', x, t, rest[0], '%s: 0x%s becomes a thin row of 0x%s and no longer binds this; 0x%s still does' % (KIT, a.upper(), v.upper(), rest[0].upper())))
        else: tch.append(('delete', x, t, a, '%s: 0x%s becomes a thin row of 0x%s; no other landed row binds %s at 0x%s' % (KIT, a.upper(), v.upper(), x, t.upper())))
    if (g, a) not in tab: tch.append(('add', g, a, v, '%s: the RTTI deleting destructor, bound by the vftable store of 0x%s' % (KIT, v.upper())))
    vtf = '%s/vt_%s.txt' % (VTD, v)
    vtx = open(vtf).read()
    if vtx.rstrip().splitlines()[-1] != 'GATE2 OK':
        line = [x for x in vtx.splitlines() if re.search(r'\b%s\b' % a, x)]
        assert line and ' OK ' in line[0], (a, line)
        vta.append((a, 'GATE2 BAD (the parent unit 0x%s\'s own verdict: the thin row is that translation unit; its own slot %s reads OK, bytes EQ)' % (v, slot)))
        vt_exp[a] = re.sub(r'^%s\.parent\.obj ' % v, a + '.obj ', vtx, flags=re.M)
    rep.append((a, cls, v, hl, len(code[a]), len(mp), objE, spG, spE))
json.dump(dict(files=[(p, None if b is None else b.decode(), k, h) for p, b, k, h in files], cat=cat_ed, own=own, opt=opt, leq=leq, ss=ss,
               ren=ren, tch=tch, orac=orac, mrel=mrel, vta=vta, vt_exp=vt_exp, rep=rep), open(KD + '/_build.json', 'w'), indent=0)
for x in rep: print(*x, sep='\t')
