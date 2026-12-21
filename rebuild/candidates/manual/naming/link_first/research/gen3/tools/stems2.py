#!/usr/bin/env python3
"""stems2.py TDIR OUT.tsv : GEN2 step 3 draft, FAMILY_STEMS keyed on (self spelling, masked-body hash).
body hash = sha1(match_bytes.mask(retail, address, size))[:16] at the catalog size (starts.tsv.gz; the table carries the size, and
gen_kit recomputes and compares both). One line per (family, hash): rows, the step 1 class mix, the template key, the proposed stem,
basis and a disassembly signature for review. Stem rules:
  i / GX (no template / known-member match): the main-approved GEN1 family stem (FAMILY_STEMS.tsv), basis generated:link-only
  T (one template member X<T>::m): the member (MEMBER_STEM below), basis generated:link-only:template=X::m (rows with step 1 sub iii only)
  Q (several keys): per the Q1 ruling (QSTEM below), basis generated:link-only:template=<keys joined by |>
  K / G / ii: no stem (agent list / held); the generator refuses them."""
import os, sys, csv, gzip, hashlib, collections, re
S = os.environ['S']; W = os.environ['W']; TD, OUTF = sys.argv[1], sys.argv[2]
sys.path.insert(0, W + '/tools/decomp_pipeline/linux_lane/lane_tools/symbol_map'); os.environ.setdefault('REPO', W)
import match_bytes as mb
R = mb.Img(os.environ['FABLE_EXE'])
CAT = {}
for l in gzip.open(S + '/symmap_in/starts.tsv.gz', 'rt'):
    p = l.split('\t')
    if len(p) >= 3 and p[2] == 'function': CAT[p[0]] = int(p[1])
# Q4 (35870614a5): the spellings landed stand-ins already use: <X>_dtor (CThingComponentSet_dtor, 23+ rows), StdList_Construct_<addr>
# (67 rows, the same list-constructor shape), Increment (CRetailTreeIterator::Increment, 15 rows); otherwise the member's own name,
# with a leading _M_ / _ dropped
MEMBER_STEM = {'dtor': 'dtor', 'ctor': 'Construct', 'operator++': 'Increment'}
def mstem(m):
    s = MEMBER_STEM.get(m, m)
    return re.sub(r'^(_M_|_)+', '', s)
def kspell(k):
    if '::' not in k: return k
    X, m = k.split('::', 1)
    return '%s::%s' % (X, {'dtor': '~' + X, 'ctor': X}.get(m, m))
QSTEM = {frozenset({'Release', 'dtor'}): 'Release', frozenset({'Reset'}): 'Reset'}
gen1 = {}
for l in open(S + '/gen1/FAMILY_STEMS.tsv').read().splitlines():
    if l.startswith('#') or l.startswith('family\t'): continue
    f = l.split('\t')
    if f[7] == 'R9': gen1[f[0]] = f[4]
import json
trk = json.load(open(S + '/census/out/trk/real.json'))
cls = {r['address']: r for r in csv.DictReader(open(TD + '/CLASSES.tsv'), delimiter='\t')}
def bhash(a):
    m, _, off = mb.mask(R, int(a, 16), CAT[a]); return hashlib.sha1(m).hexdigest()[:16]
def sig(a):
    out = []
    for ins in mb.MD.disasm(R.code(int(a, 16), CAT[a]), int(a, 16)):
        op = ins.op_str
        if ins.mnemonic in ('call', 'jmp') and op.startswith('0x'):
            v = trk.get('%08x' % int(op, 16), {}); op = 'X' if not v.get('self_leaf') else '{' + v['self_leaf'][:40] + '}'
        out.append((ins.mnemonic + ' ' + op).strip())
    s = '; '.join(out)
    return s if len(s) <= 220 else s[:217] + '...'
groups = collections.OrderedDict()
for a, r in sorted(cls.items(), key=lambda kv: (kv[1]['self'], kv[0])):
    k = (r['self'], bhash(a), CAT[a]); groups.setdefault(k, []).append(r)
with open(OUTF, 'w') as f:
    f.write('# GEN2 draft %s: FAMILY_STEMS keyed on (family, body_hash, size); body_hash = sha1(match_bytes.mask at the catalog size)[:16].\n' % '2026-12-21')
    f.write('# basis: template keys of the body (X::m; * = matched only through agree_descriptive retail rows, no proven row or donor).\n')
    f.write('# A row is generated only if its (family, hash, size) line has a stem AND its own step 1 class allows it (i / GX; T or Q with sub iii).\n')
    f.write('family\tbody_hash\tsize\trows\tclasses\ttemplate_key\tstem\tbasis\texample\tsignature\n')
    for (fam, h, sz), rs in groups.items():
        cc = collections.Counter(r['class'] + ('/' + r['sub'] if r['sub'] else '') for r in rs)
        c0 = rs[0]['class']; keys = rs[0]['keys']
        tkeys = sorted({k.split('[')[0].replace('<T>', '') for k in keys.split(' | ') if '<T>' in k}) if c0 in ('T', 'Q') else []
        donly = {k.split('[')[0].replace('<T>', '') for k in keys.split(' | ') if '<T>' in k and k.split('[')[1].rstrip(']') == 'agree_descriptive'}
        sg = sig(rs[0]['address'])
        if c0 in ('i', 'GX'):
            stem = gen1.get(fam, ''); basis = 'generated:link-only'
            if not stem or stem.startswith('('): stem = 'NEEDS_STEM'
            # body-hash overrides where the family stem does not describe this body
            if re.fullmatch(r'(mov eax, 0x[0-9a-f]+|push 0x[0-9a-f]+; pop eax); ret', sg): stem = 'ReturnConstant'
            elif sg == 'mov al, 1; ret': stem = 'ReturnTrue'
        elif c0 == 'T':
            m = (tkeys[0].split('::', 1)[1] if '::' in tkeys[0] else tkeys[0]) if tkeys else ''
            if fam.startswith('?CTCCarryable_OnKill@@'): tkeys = ['_Rb_tree::clear']; m = 'clear'
            stem = mstem(m); basis = 'generated:link-only:template=' + '|'.join(kspell(k) + ('*' if k in donly else '') for k in tkeys)
        elif c0 == 'Q':
            ms = frozenset(k.split('::', 1)[1] for k in tkeys)
            stem = QSTEM.get(ms, 'NEEDS_RULING'); basis = 'generated:link-only:template=' + '|'.join(kspell(k) + ('*' if k in donly else '') for k in tkeys)
        else:
            stem = {'K': 'AGENT', 'G': 'HELD'}[c0]; basis = '-'
        if c0 in ('T', 'Q') and not any(r['sub'] == 'iii' for r in rs): stem = 'AGENT'; basis = '-'
        if fam.startswith('?CTCCarryable_OnKill@@') and c0 == 'T': basis = 'generated:link-only:template=_Rb_tree::clear'
        # main 2026-12-21 (stem table review)
        if fam.startswith('?RBTree_GetMaxNodePtr@@') and c0 in ('i', 'GX'): stem = 'Decrement'      # its callee is _M_decrement (Increment convention)
        if fam.startswith('?thingbuilding_ip_equal@@'):
            # main 2026-12-21: after LF21_IPEQ_1 (da49161916) the body equals operator==(CIntelligentPointer<T>, CIntelligentPointer<T>); no
            # operator== stand-in convention exists (the one operator_eq_ spelling left with that kit), so the stem is Equal
            stem = 'Equal'; basis = 'generated:link-only:template=operator==<CIntelligentPointer>'
            sg = '[re-classified after LF21_IPEQ_1: equal to 0x0065D655..0x0065D700, callees GetPItem] ' + sg
        if fam == '_Advance': sg = '[returns the stack argument + k] ' + sg
        if fam.startswith('?Advance@T@@'): sg = '[returns the pointer member at [this] + k] ' + sg
        f.write('\t'.join([fam, h, str(sz), str(len(rs)), ' '.join('%s=%d' % kv for kv in sorted(cc.items())), '|'.join(tkeys) or '-',
                           stem, basis, rs[0]['address'], sg]) + '\n')
print('groups', len(groups))
