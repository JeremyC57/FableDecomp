#!/usr/bin/env python3
"""evidence.py ADDRLIST.tsv OUT.tsv [--holdout N] : evidence table + recipe proposal per address (columns address, group, status_now in ADDRLIST).
Needs build_index.py's idx.pkl (env S, OUT as there). No compiles. --holdout N: score the PDB_ORDER rule on N agree_pdb addresses instead."""
import os, sys, pickle, re, collections, bisect, struct, glob, random
S = os.environ['S']; IDX = os.environ.get('OUT', S + '/research/rp1_work/idx') + '/idx.pkl'
I = pickle.load(open(IDX, 'rb'))
ss, size, twins, xcall, xabs, vslots, bases, rdslots = I['ss'], I['size'], I['twins'], I['xcall'], I['xabs'], I['vslots'], I['bases'], I['rdslots']
rdtab, vtstores = I['rdtab'], I['vtstores']
binders, pairs, srcform, pdb, procs, smap, trk, landed, desc, hdrs = I['binders'], I['pairs'], I['srcform'], I['pdb'], I['procs'], I['smap'], I['trk'], I['landed'], I['desc'], I['hdrs']
EXE = os.environ.get('FABLE_EXE') or glob.glob(S + '/dl/game/*/Fable.exe')[0]
d = open(EXE, 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]; oh = struct.unpack_from('<H', d, pe + 20)[0]
o = pe + 24 + oh; tva = struct.unpack_from('<I', d, o + 12)[0] + 0x400000; tro = struct.unpack_from('<I', d, o + 20)[0]
def body(a): return d[tro + a - tva: tro + a - tva + size.get(a, 0)]
h8 = lambda v: '%08x' % v
def nsets(sym): return [k for k in ('egor', 'fablewin', 'egod') if sym in pdb[k]]
OPEN_ST = ('standin', 'split_unknown', 'split_fixable', 'rtti_conflict', 'rtti_identified', 'split_pdb_multi', 'agree_unverified', 'catalog_standin', 'unmeasured')
# self spelling -> landed addresses defining it
selfaddrs = collections.defaultdict(list)
for a, r in landed.items():
    if r['self']: selfaddrs[r['self']].append(a)
# spelling -> set of targets bound under it (any binder)
bound_targets = collections.defaultdict(set)
for t, l in binders.items():
    for b, sp in l: bound_targets[sp].add(t)
# ---- PDB object order alignment
pdbaddr = {}
for a, r in trk.items():
    if r.get('status') == 'agree_pdb' and r.get('pdb_spelling'): pdbaddr.setdefault(r['pdb_spelling'], a)
addr_name = {a: r['pdb_spelling'] for a, r in trk.items() if r.get('status') == 'agree_pdb' and r.get('pdb_spelling')}
where = {}
for donor, om in procs.items():
    w = collections.defaultdict(list)
    for ob, pl in om.items():
        for i, p in enumerate(pl):
            if p[4]: w[p[4]].append((ob, i))
    where[donor] = w
def pdb_order(a, hide=None):
    """candidates for retail address a from donor object proc order between the nearest agree_pdb neighbours of the same object."""
    v = int(a, 16); i = bisect.bisect_left(ss, v); out = []
    for donor in ('egor', 'fablewin'):
        w = where[donor]; best = None
        for dp in range(1, 9):
            if i - dp < 0: break
            pa = h8(ss[i - dp]); pn = addr_name.get(pa)
            if not pn or pa == hide or pn not in w: continue
            for dn in range(1, 9):
                if i + dn >= len(ss): break
                na = h8(ss[i + dn]); nn = addr_name.get(na)
                if not nn or na == hide or nn not in w: continue
                for ob, ip in w[pn]:
                    for ob2, inn in w[nn]:
                        if ob2 != ob or inn <= ip: continue
                        gap = inn - ip - 1; rgap = dp + dn - 1
                        pl = procs[donor][ob]
                        if gap == rgap:
                            c = pl[ip + dp]; best = ('pos', c, ob, pa, na, gap); break
                        cs = [pl[k] for k in range(ip + 1, inn) if (not pl[k][4] or pl[k][4] not in pdbaddr) and pl[k][1] == size.get(v)]
                        if donor == 'egor' and len(cs) == 1 and best is None: best = ('size', cs[0], ob, pa, na, gap)
                    if best and best[0] == 'pos': break
                if best: break
            if best: break
        if best:
            m, c, ob, pa, na, gap = best
            out.append(dict(donor=donor, how=m, name=c[4] or ('static ' + c[3]), size_eq=(c[1] == size.get(v)) if donor == 'egor' else None, obj=ob.split('\\')[-1], prev=pa, next=na, gap=gap))
    return out
def prefix(s):
    m_ = re.match(r'(\?[A-Za-z_][A-Za-z_0-9]*@(?:[A-Za-z_][A-Za-z_0-9]*@)+@)', s or '')     # ?Name@Class@[NS@]@ : plain members only, no templates / operators
    return m_.group(1) if m_ else None
byprefix = collections.defaultdict(set)
for k_ in ('egor', 'fablewin', 'egod'):
    for s_ in pdb[k_]:
        p_ = prefix(s_)
        if p_: byprefix[p_].add(s_)
def prefix_cands(spellings):
    out = set()
    for s_ in spellings:
        p_ = prefix(s_)
        if p_ and not MADEUP.search(p_) and len(byprefix.get(p_, ())) == 1: out |= byprefix[p_]
    return out
def td_mangle(td): return td[4:] if td.startswith('.?A') else None      # .?AVCFoo@@ -> CFoo@@
def most_base(tds):
    tds = sorted(set(tds))
    if len(tds) == 1: return tds[0]
    for t in tds:
        if all(t in bases.get(u, ()) for u in tds if u != t): return t
    return None
def dtor_shape(a):
    b = body(a)
    if b.endswith(b'\xc2\x04\x00') and (b'\xf6\x44\x24\x08\x01' in b or b'\xf6\x44\x24\x0c\x01' in b or b'\xf6\x45\x08\x01' in b or b'\xf6\xc3\x01' in b):
        return '_E' if (b'\xf6\x44\x24\x08\x02' in b or b'\xf6\xc3\x02' in b or b'\xf6\x45\x08\x02' in b) else '_G'
    return None
def symkind(s):
    if not s or not s.startswith('?'): return 'c' if s else ''
    m = re.match(r'\?\?(_G|_E|0|1|4)', s)
    if m: return 'special' + m.group(1)
    if re.match(r'\?\??\$?[^@]*@@[YZ]', s) or re.match(r'\?[A-Za-z_0-9]+@@Y', s): return 'free'
    return 'tmember' if '?$' in s else 'member'
def symclass(s):
    m = re.match(r'\?\?(?:_G|_E|0|1|4)(.*?)@@[QUAIEM]', s) or re.match(r'\?[^@?]+@(.*?)@@[QUAIEMSC]', s)
    if not m: return ''
    c = m.group(1); return (re.match(r'\?\$(\w+)@', c).group(1) if c.startswith('?$') else c.split('@')[0])
import csv
PROBE = os.environ.get('PROBE', S + '/link_probe2/coffonly')
probe_wrong = collections.defaultdict(list); probe_dup = collections.defaultdict(set); probe_unres = collections.defaultdict(list)
try:
    for r_ in csv.DictReader(open(PROBE + '/wrong_bindings.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE): probe_wrong[r_['retail_target']].append((r_['kind'], r_['symbol']))
    for r_ in csv.DictReader(open(PROBE + '/duplicates.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE): probe_dup[r_['symbol']].add(r_['kind'] + '/' + r_['addr_relation'])
    for r_ in csv.DictReader(open(PROBE + '/unresolved.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE):
        for t_ in r_['targets'].split(','): probe_unres[t_].append((r_['class'], r_['symbol']))
except IOError: pass
def tail_shape(s):
    """signature skeleton with every named type replaced, to test 'differs only in identifier tokens'."""
    m_ = re.match(r'(\?\?(?:_G|_E|0|1|4|8|M|R|F|E)?|\?)(.*)$', s or '')
    if not m_: return s
    rest = m_.group(2); i_ = rest.find('@@')
    if i_ < 0: return s
    tl = rest[i_ + 2:]
    tl = re.sub(r'([UVW]4?)[A-Za-z_][A-Za-z_0-9]*(?:@[A-Za-z_][A-Za-z_0-9]*)*@@', r'\1T@@', tl)
    return m_.group(1) + ('S' if rest[:i_].count('@') else 'F') + '|' + tl
def same_form(x, p_): return symkind(x) == symkind(p_) and '?$' not in p_ and '?$' not in x and tail_shape(x) == tail_shape(p_)
GOOD = ('MATCH', 'RELOCATION_MATCH')
MADEUP = re.compile(r'_[0-9a-f]{8}|Retail|AutoTiny|Unproven|FableCopy|@N00[0-9a-f]{6}|Vtable_|_dtor@|Stub|Element\d+|^_Forward|ScalarDeletingDestructor|deleting_destructor|@T@@|@S@@|Pair@@|Alloc@@Y')
DINKUM = re.compile(r'_Vector_val|_List_val|_Uninit_def|_unchecked|_Vector_iterator|_Vector_const_iterator|_Tree_val|_Insert@|_Find@|_Tidy@|_Uninit_copy|_Uninit_fill|_Destroy_range|_Ufill|_Umove|_Ucopy')
def realistic(s): return bool(s) and s.startswith('?') and not MADEUP.search(s)
def is_local(rowaddr, sp):
    """True when the row's own text models the scope of spelling sp (local struct / local namespace std), i.e. the spelling is not header-made."""
    f = srcform.get(rowaddr)
    if not f: return None
    c = symclass(sp)
    if c: return c in f['structs'] or (('@std@@' in sp) and f.get('ns_std'))
    if '@std@@' in sp: return bool(f.get('ns_std'))
    return not f['inc']        # free function: local when the row includes nothing
def store_class(tab):
    """class of a table from the ctor/dtor rows that store its address: {class mangled: [(storer, status)]}"""
    out = collections.defaultdict(list)
    for c in vtstores.get(tab, []):
        ca = h8(c); s = landed.get(ca, {}).get('self', ''); m_ = re.match(r'\?\?[01](.+?@@)[QUAI]', s)
        if m_ and not MADEUP.search(s): out[m_.group(1)].append((ca, trk.get(ca, {}).get('status', '?')))
    return out
def one(a, group, st):
    v = int(a, 16); r = trk.get(a, {}); L = landed.get(a, {}); X = L.get('self') or r.get('self_leaf', ''); sf = srcform.get(a, {})
    row = collections.OrderedDict(address=a, group=group, status=st, self=X, grade=L.get('grade', ''), size=size.get(v, ''))
    cl = selfaddrs.get(X, []); row['cluster_all'] = len(cl); row['cluster_open'] = sum(1 for x in cl if trk.get(x, {}).get('status') in OPEN_ST)
    # vftable slots
    vs = vslots.get(v, []); row['vft_slots'] = ';'.join('%s@%08x[%d]' % (c, vt, s) for c, vt, s, td, off in vs[:6]) + ('(+%d)' % (len(vs) - 6) if len(vs) > 6 else '')
    rt = rdtab.get(v, []); sc = {}
    for tab, slot in rt:
        for c_, l_ in store_class(tab).items(): sc.setdefault(c_, []).extend(l_)
    row['tables_no_rtti'] = ';'.join('%08x[%d]' % ts for ts in rt[:4]) + ('(+%d)' % (len(rt) - 4) if len(rt) > 4 else '')
    row['table_class_by_store'] = ';'.join('%s<-%s' % (c_, ','.join('%s[%s]' % x for x in l_[:2])) for c_, l_ in sc.items())
    # callers
    xc = xcall.get(v, []); bl = binders.get(a, []); bmap = collections.defaultdict(set)
    for b, sp in bl: bmap[b].add(sp)
    callers = sorted(set(h8(c) for s_, k, c in xc if c)); nl = [c for c in callers if c not in pairs]
    row['n_call_sites'] = len(xc); row['callers'] = ';'.join('%s=%s' % (c, '|'.join(sorted(bmap.get(c, ['(no census pair)' if c in pairs else '(unlanded)'])))) for c in callers[:6]) + ('(+%d)' % (len(callers) - 6) if len(callers) > 6 else '')
    row['push_refs_text'] = len([1 for n, at, c in xabs.get(v, []) if n == '.text'])
    row['refs'] = '+'.join(k for k, on in (('call', xc), ('rtti_vt', vslots.get(v)), ('table', rt), ('imm', row['push_refs_text'])) if on) or 'UNREFERENCED'
    spc = collections.Counter(sp for b, sp in set(bl)); row['binder_spellings'] = ';'.join('%s x%d' % kv for kv in spc.most_common(5))
    exact = sorted(set(b for b, sp in bl if sp == X and b != a)); row['n_exact_binders'] = len(exact)
    multi = [b for b in exact if len(set(t for s2, t in pairs.get(b, []) if s2 == X)) > 1]; row['n_binders_multi_target'] = len(multi)
    row['callers_unlanded'] = len(nl)
    # PDB evidence
    po = pdb_order(a); row['pdb_order'] = ';'.join('%s:%s:%s:size_eq=%s:%s[%s..%s gap%d]' % (p['donor'], p['how'], p['name'], p['size_eq'], p['obj'], p['prev'], p['next'], p['gap']) for p in po)
    m = smap.get(a); row['map'] = '%s|%s|%s%s' % (m[0], m[1], m[2], '|CONFLICT:' + m[3] if m[3] else '') if m else ''
    row['trk_pdb'] = r.get('pdb_spelling', ''); row['trk_rtti'] = r.get('rtti', '')
    tw = twins.get(v, []); row['twins'] = ';'.join('%s=%s' % (h8(t), trk.get(h8(t), {}).get('status', '?')) for t in tw[:5]) + ('(+%d)' % (len(tw) - 5) if len(tw) > 5 else '')
    row['shape_family'] = I['sgroups'].get(I['shape'].get(v), 0)
    i = bisect.bisect_left(ss, v); nb = []
    for k in (i - 2, i - 1, i + 1, i + 2):
        if 0 <= k < len(ss):
            t = trk.get(h8(ss[k]), {}); nb.append('%s[%s]%s' % (h8(ss[k]), t.get('status', 'untracked'), (landed.get(h8(ss[k]), {}).get('self') or '')[:70]))
    row['neighbours'] = ' ; '.join(nb)
    row['src_form'] = ('free' if symkind(X) in ('free', 'c') else ('local:' + symclass(X) if symclass(X) in sf.get('structs', ()) else 'hdr')) + (',size_tu' if sf.get('pragma_s') else '') + (',tmpl_inst' if sf.get('tmpl_inst') else '')
    # ---- proposal
    P = ''; ev = ''; rec = ''; conf = ''; note = []
    shp = dtor_shape(v)
    tds = [td for c, vt, s, td, off in vs]
    if r.get('rtti') and r['rtti'] != X: P, rec, ev, conf = r['rtti'], 'R1_RTTI_DTOR', 'rtti slot (tracker)', 'high'
    elif vs and shp and symkind(X) not in ('special_G', 'special_E'):
        mb = most_base(tds)
        if mb and td_mangle(mb): P, rec, ev, conf = '??%s%sUAEPAXI@Z' % (shp, td_mangle(mb)), 'R1_RTTI_DTOR', 'rtti slot + deleting-dtor shape (%d tables)' % len(set(vt for c, vt, s, td, off in vs)), 'high' if len(set(tds)) == 1 else 'medium'
        else: note.append('rtti slots of unrelated classes')
    if not P and rt and shp and symkind(X) not in ('special_G', 'special_E'):
        pv = set(x[1] for l_ in sc.values() for x in l_)
        if len(sc) == 1 and all(s_ == 0 for t_, s_ in rt): P, rec, ev, conf = '??%s%sUAEPAXI@Z' % (shp, list(sc)[0]), 'R1b_STORE_DTOR', 'no-RTTI table slot 0 + ctor/dtor vtable store (%s) + deleting-dtor shape' % ','.join(sorted(pv)), 'medium' if (pv & {'agree_pdb'}) and nsets('??%s%sUAEPAXI@Z' % (shp, list(sc)[0])) else 'low'
        elif sc: note.append('table class by store: ' + ','.join(sc))
    if not P and r.get('pdb_spelling'):
        if r['pdb_spelling'] != X: P, rec, ev, conf = r['pdb_spelling'], 'R2_TRACKER_PDB', 'tracker pdb_spelling (caller binding + PDB set)', 'high'
        elif group != '1_collision' or row['cluster_all'] <= 1: P, rec, ev, conf = X, 'R3_CALLER_RESPELL', 'self is the PDB spelling; other binder spellings are wrong', 'high'
        else: note.append('self is a PDB spelling held by %d rows: this address may not be its owner' % row['cluster_all'])
    if not P and m and m[0] and m[1] in ('P1', 'P2', 'P3', 'P1a', 'P2a') and set(m[2].split(',')) - {'trk'}:
        if m[0] != X: P, rec, ev, conf = m[0], 'R4_MAP_PROVEN', 'symbol map %s (%s)' % (m[1], m[2]), 'high' if m[1] != 'P1' else 'medium-high'
        elif row['cluster_all'] <= 1: P, rec, ev, conf = X, 'R3_CALLER_RESPELL', 'self equals symbol map %s (%s)' % (m[1], m[2]), 'high'
    pos = [p for p in po if p['how'] == 'pos' and not p['name'].startswith('static ')]
    if not P and pos:
        nm = set(p['name'] for p in pos)
        if len(nm) == 1 and (len(pos) == 2 or pos[0]['size_eq']) and list(nm)[0] not in pdbaddr and not tw:
            n0 = list(nm)[0]
            if n0 != X: P, rec, ev, conf = n0, 'R5_PDB_ORDER', 'object proc order (%s)' % '+'.join(p['donor'] for p in pos), 'medium-high' if len(pos) == 2 else 'medium'
            elif row['cluster_all'] <= 1: P, rec, ev, conf = X, 'R3_CALLER_RESPELL', 'self equals object-order name', 'medium-high'
    if not P:
        pcs = prefix_cands([X] + [sp for sp, n in spc.items()])
        if len(pcs) == 1:
            n0 = list(pcs)[0]; own = pdbaddr.get(n0)
            if own in (None, a) and not [x for x in selfaddrs.get(n0, []) if x != a]:
                if n0 != X: P, rec, ev, conf = n0, 'R12_PDB_SCOPE_NAME', 'the only PDB name with this ?Name@Class@@ scope (%s), free of any other address; self/caller spelling differs in letters or types' % '+'.join(nsets(n0)), 'medium-high' if len(nsets(n0)) > 1 else 'medium'
                elif row['cluster_all'] <= 1: P, rec, ev, conf = X, 'R3_CALLER_RESPELL', 'self is the only PDB name of its scope', 'medium-high'
    mc = ''
    if m and m[0] and m[1].startswith('CAND') and m[0] != X and not DINKUM.search(m[0]):
        srcs = set(m[2].split(','))
        mc = 'medium' if srcs & {'ref2', 'cdxr', 'fwe'} else 'low'
        if mc == 'medium' and not P: P, rec, ev, conf = m[0], 'R6_MAP_CANDIDATE', 'symbol map candidate (%s): review, never auto' % m[2], 'medium'
        elif not P: note.append('map candidate (low, evidence only): ' + m[0][:90])
    others = [(sp, n) for sp, n in spc.most_common() if sp != X]
    def uniq_to_me(sp): return bound_targets.get(sp, set()) <= {a} and all(x == a for x in selfaddrs.get(sp, []))
    selfuniq = bool(X) and row['cluster_all'] <= 1 and bound_targets.get(X, set()) <= {a}
    if (not P or rec == 'R6_MAP_CANDIDATE') and others:
        cands = [(sp, n) for sp, n in others if uniq_to_me(sp)]
        inp = [(sp, n) for sp, n in cands if nsets(sp)]; real = [(sp, n) for sp, n in cands if realistic(sp)]
        if P and any(sp == P for sp, n in others): ev += ' + landed caller binding'; conf = 'medium-high'
        elif len(inp) == 1 and not (selfuniq and nsets(X)): P, rec, ev, conf = inp[0][0], 'R7_BINDER_PDB', 'landed caller binding x%d + PDB set %s' % (inp[0][1], '+'.join(nsets(inp[0][0]))), 'medium-high'
        elif not P:
            s_real = realistic(X) and is_local(a, X) is False
            hb = [(sp, n) for sp, n in real if any(is_local(b_, sp) is False for b_, s2 in bl if s2 == sp)]
            if hb and not s_real and len(hb) == 1: P, rec, ev, conf = hb[0][0], 'R8a_BINDER_HEADER', 'one-source: caller binding x%d compiled from shared headers (no local model of that scope in the caller); self is a local model / made-up' % hb[0][1], 'medium'
            elif s_real and not hb and selfuniq: P, rec, ev, conf = X, 'R3c_UNIFY_TO_HEADER_SELF', 'self is header-made and unique; %d other binder spelling(s) come from local models: callers respelt (caller model port)' % len(others), 'medium'
            elif s_real and hb: rec, ev, conf = 'R11_BOTH_HEADER_DIFFER', 'self and a caller both compile from shared headers yet spell differently (%s): one side\'s types are wrong; hand' % hb[0][0][:80], 'hand'
            elif selfuniq and (realistic(X) or not real): P, rec, ev, conf = X, 'R3b_UNIFY_TO_SELF', 'self is unique to this address; %d other binder spelling(s) respelt to it (link fix; neither side header-made, name unproven)' % len(others), 'link-only'
            elif not real and cands and not selfuniq: P, rec, ev, conf = cands[0][0], 'R8b_BINDER_STANDIN', 'callers\' made-up spelling x%d, unique to this address; self is a shared stand-in (link fix, 0 caller edits; not a retail name)' % cands[0][1], 'link-only'
            elif len(real) == 1: P, rec, ev, conf = real[0][0], 'R8c_BINDER_MODEL', 'callers\' spelling x%d from a local model, unique to this address, self is made-up (link fix; name unproven)' % real[0][1], 'link-only'
        elif not P and cands: P, rec, ev, conf = cands[0][0], 'R8b_BINDER_STANDIN', 'callers\' made-up spelling, unique to this address (consistent stand-in, not a retail name)', 'link-only'
        elif not P: note.append('binder spellings contested or shared with other addresses')
    if not P and rec != 'R11_BOTH_HEADER_DIFFER':
        if selfuniq: rec, ev, conf = 'R10_NOT_SELF', 'self and binders agree and are unique; the collision / wrong binding sits in a non-row copy (header instance or caller copy: decl edit R4b / home question)', 'n/a'
        else: rec, ev, conf = 'R9_UNIQUE_STANDIN', 'no name evidence: unique descriptive stand-in' + (' qualified by table class ' + ','.join(sc) if sc else ''), 'link-only'
    if P and P != X and tw and ('?$' in P or '??$' in P) and rec in ('R2_TRACKER_PDB', 'R4_MAP_PROVEN', 'R7_BINDER_PDB', 'R8a_BINDER_HEADER'):
        conf = 'medium'; note.append('twinned template instance (%d identical bodies): element-run + label_trust check before landing' % len(tw))
    if P and 'Unproven' in P: note.append('proposed spelling carries Unproven: rename under the stand-in ruling, do not spread')
    row['proposed'] = P; row['proposed_pdb_sets'] = '+'.join(nsets(P)) if P else ''; row['recipe'] = rec; row['evidence_class'] = ev; row['confidence'] = conf
    # clash (lower bound): proposed already a landed self elsewhere, or bound to another address
    cl2 = []
    if P and P != X:
        o1 = [x for x in selfaddrs.get(P, []) if x != a]; o2 = sorted(bound_targets.get(P, set()) - {a})
        if o1: cl2.append('self_of:' + ','.join(o1[:3]) + ('(+%d)' % (len(o1) - 3) if len(o1) > 3 else ''))
        if o2: cl2.append('bound_to:' + ','.join(o2[:3]))
    row['clash'] = ' '.join(cl2)
    # fix kind
    kx, kp = symkind(X), symkind(P or X); pc = symclass(P) if P else ''
    if L.get('grade') not in GOOD: fk = 'needs a new row body (grade %s)' % L.get('grade', 'none')
    elif rec == 'R11_BOTH_HEADER_DIFFER': fk = 'needs model or header port (hand: decide which side)'
    elif rec == 'R3c_UNIFY_TO_HEADER_SELF': fk = 'caller respell needs model or header port (caller onto shared header)'
    elif rec in ('R3_CALLER_RESPELL', 'R3b_UNIFY_TO_SELF'):
        osp = [sp for sp, n in spc.items() if sp != X]
        if symclass(X) in hdrs and any(symclass(sp) != symclass(X) for sp in osp): fk = 'caller respell needs model or header port (caller uses a local class; the target class has a shared header)'
        elif all(same_form(X, sp) for sp in osp): fk = 'caller respell'
        else: fk = 'caller respell needs model or header port (caller declaration changes form: kind, template or signature differ)'
    elif rec == 'R10_NOT_SELF': fk = 'caller decl edit / copy removal'
    elif rec == 'R8a_BINDER_HEADER': fk = 'needs model or header port (self row onto the shared header the caller uses: explicit instantiation / header member)'
    elif rec == 'R9_UNIQUE_STANDIN': fk = 'respell only'
    elif rec in ('R8b_BINDER_STANDIN', 'R8c_BINDER_MODEL'): fk = 'respell only' if same_form(X, P) else 'needs model or header port (the callers\' spelling has another form than the self: kind, template or signature differ)'
    elif kp in ('special_G', 'special_E'):
        fk = 'respell only (class rename in an existing ??_G form)' if kx in ('special_G', 'special_E') and row['src_form'].startswith('local') else 'needs model or header port (??_G is compiler-generated: class with virtual dtor + scaffold)'
    elif kp == 'tmember' or (kp == 'free' and '?$' in P): fk = 'needs model or header port (template instance: explicit instantiation or real template text)' if not (kx == kp and row['src_form'].startswith('hdr')) else 'respell only'
    elif kp == 'free': fk = 'respell only' if kx in ('free', 'c') else 'needs model or header port'
    elif kp.startswith('special'): fk = 'needs model or header port (ctor/dtor/assign form)' if kx != kp else ('needs model or header port' if pc in hdrs and row['src_form'].startswith('local') else 'respell only')
    else: fk = 'needs model or header port (shared header exists, row has a local model)' if pc in hdrs and not row['src_form'].startswith('hdr') else ('respell only' if kx in ('member', 'tmember') else 'needs model or header port (free stand-in -> member)')
    if row['n_binders_multi_target'] and fk.startswith('respell only'): fk = 'caller respell needs a model split (%d binder rows bind this spelling to several addresses)' % row['n_binders_multi_target']
    pw = probe_wrong.get(a, []); row['probe_wrong_binding'] = ';'.join('%s:%s' % (k_[6:], 'SELF' if s_ == X else s_[:80]) for k_, s_ in pw[:3])
    row['probe_self_dup'] = ';'.join(sorted(probe_dup.get(X, ()))); row['probe_unresolved'] = ';'.join('%s:%s' % (k_, 'SELF' if s_ == X else s_[:80]) for k_, s_ in probe_unres.get(a, [])[:3])
    if rec in ('R3_CALLER_RESPELL', 'R3b_UNIFY_TO_SELF', 'R3c_UNIFY_TO_HEADER_SELF'):
        osp = set(sp for sp, n in spc.items() if sp != X); hit = [s_ for k_, s_ in pw if s_ in osp] + [s_ for k_, s_ in probe_unres.get(a, []) if s_ in osp]
        selfbad = [s_ for k_, s_ in pw if s_ == X] or probe_dup.get(X)
        if selfbad and not hit: fk = 'caller decl edit / copy removal (the probe\'s break is on the self spelling itself: a copy elsewhere defines it; respelling callers clears nothing)'; row['recipe'] = rec = 'R10b_SELF_COPY'; row['confidence'] = 'hand'
        elif selfbad: note.append('the self spelling also has a copy elsewhere (%s): the caller respell clears only part' % (row['probe_self_dup'] or 'wrong binding on SELF'))
        elif not hit and (pw or probe_unres.get(a)): note.append('probe break not on a current binder spelling (probe older than HEAD?)')
    row['fix_kind'] = fk; row['hdr_exists'] = ('y' if pc in hdrs else 'n') if pc else ''
    row['standin_fallback'] = '' if rec in ('R3_CALLER_RESPELL', 'R3b_UNIFY_TO_SELF', 'R3c_UNIFY_TO_HEADER_SELF', 'R10_NOT_SELF') else 'unique stand-in respell possible (%d exact binders, %d multi-target)' % (row['n_exact_binders'], row['n_binders_multi_target'])
    row['notes'] = '; '.join(note)
    return row
if __name__ == '__main__':
    if '--holdout' in sys.argv:
        n = int(sys.argv[sys.argv.index('--holdout') + 1]); random.seed(20261220); pool = sorted(addr_name); random.shuffle(pool); res = collections.Counter()
        for a in pool[:n]:
            po = pdb_order(a, hide=a); truth = addr_name[a]; save = pdbaddr.pop(truth, None)
            po = pdb_order(a, hide=a); pdbaddr[truth] = save
            pos = [p for p in po if p['how'] == 'pos']; nm = set(p['name'] for p in pos)
            if not pos: res['none'] += 1; continue
            key = ('both' if len(pos) == 2 else pos[0]['donor']) + ('' if len(nm) == 1 else '_disagree') + ('_sizeeq' if any(p['size_eq'] for p in pos) else '')
            res[key + (':right' if truth in nm and len(nm) == 1 else ':wrong')] += 1
        for k in sorted(res): print(k, res[k])
        sys.exit()
    rows = [l.split('\t') for l in open(sys.argv[1]).read().split('\n')[1:] if l]
    out = [one(a, g, s) for a, g, s in rows]
    with open(sys.argv[2], 'w') as f:
        keys = list(out[0].keys())
        f.write('\t'.join(keys) + '\n')
        for r in out: f.write('\t'.join(str(r[k]).replace('\t', ' ') for k in keys) + '\n')
    c = collections.Counter((r['recipe'], r['fix_kind'].split(' (')[0]) for r in out)
    for k, v in sorted(c.items()): print(v, *k, sep='\t')
