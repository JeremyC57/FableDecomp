#!/usr/bin/env python3
"""agent_rows.py TDIR : GEN3 AGENT_ROWS.tsv (for LF21) = step 1 agent classes (K / T-ii / Q-ii) + the rows whose callee's landed source
names the instance (main's ruling "a callee can fix T", 2026-12-21: TDIR/CALLEE_SCAN.tsv) + the vector-dtor siblings of 00473023.
Columns: address, self, route, matched member, evidence (callee / binder with its landed name), shared_callee_with, proposed_name."""
import os, sys, csv, json, gzip, subprocess, collections, re
S = os.environ['S']; W = os.environ['W']; TD = sys.argv[1]
sys.path.insert(0, W + '/tools/decomp_pipeline/linux_lane/lane_tools/symbol_map'); os.environ.setdefault('REPO', W)
import match_bytes as mb
R = mb.Img(os.environ['FABLE_EXE']); trk = json.load(open(S + '/census/out/trk/real.json'))
CAT = {}
for l in gzip.open(S + '/symmap_in/starts.tsv.gz', 'rt'):
    p = l.split('\t')
    if len(p) >= 3 and p[2] == 'function': CAT[p[0]] = int(p[1])
cl = {r['address']: r for r in csv.DictReader(open(TD + '/CLASSES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE)}
def und(n):
    p = subprocess.run(['llvm-undname'], input=n + '\n', capture_output=True, text=True).stdout.strip().split('\n')
    return p[1] if len(p) > 1 and not p[1].startswith('error') else n
def callees(a):
    out = []
    for i in mb.MD.disasm(R.code(int(a, 16), CAT[a]), int(a, 16)):
        if i.mnemonic in ('call', 'jmp') and i.op_str.startswith('0x'):
            c = '%08x' % int(i.op_str, 16); v = trk.get(c) or {}; out.append((c, v.get('status') or '', v.get('self_leaf') or ''))
    return out
def cls_of(d):
    """the class part (up to the last top-level ::) of a demangled member name, without the calling convention / return type"""
    d = re.sub(r'^(public|private|protected): ', '', d); d = re.sub(r'^(static |virtual )', '', d)
    k = d.find('std::'); s = d[k:] if k >= 0 else d
    dep = 0; last = -1; i = 0
    while i < len(s):
        if s[i] == '<': dep += 1
        elif s[i] == '>': dep -= 1
        elif s[i] == '(' and dep == 0: break
        elif s.startswith('::', i) and dep == 0: last = i; i += 1
        i += 1
    return s[:last] if last > 0 else s
rows = []
for a, r in sorted(cl.items()):
    if r['class'] == 'K' or (r['class'] in ('T', 'Q') and r['sub'] == 'ii'):
        rows.append([a, r['self'], 'step1 %s/%s' % (r['class'], r['sub']), r['keys'][:200], (r['T_evidence'] or r['nonmember_names'] or r['flags'])[:400], '', ''])
fix = {}
for r in csv.DictReader(open(TD + '/CALLEE_SCAN.tsv'), delimiter='\t'):
    fix.setdefault(r['address'], r)
bycallee = collections.defaultdict(list)
for a in fix:
    for c, st, s in callees(a):
        if '?$' in s and '_Rb_global@_N' not in s: bycallee[c].append(a); break
for a in sorted(fix):
    k = cl[a]; cs = [(c, st, s) for c, st, s in callees(a) if '?$' in s and '_Rb_global@_N' not in s]
    c, st, s = cs[0]; d = und(s); C = cls_of(d)
    m = k['members']
    if m == 'clear' and '_M_erase' in s: prop = '%s::clear() (or the map/set::clear of a shared-callee pair, B R-B1-4 order)' % C
    elif m == 'dtor' and '_List_base' in C: prop = '%s::~_List_base() (or list::~list)' % C
    elif '__destroy_aux' in s:
        t = re.search(r'__destroy_aux<class (.*?) \*>', d); prop = 'std::vector<%s>::~vector()' % (t.group(1) if t else '?')
    elif '_List_base' in C and 'clear' in d: prop = '%s::~_List_base() (body: clear + free sentinel)' % C
    elif '__find<' in d: prop = 'std::find<...> over the iterator / value of %s' % d[d.find('__find<'):][:120]
    elif '__uninitialized_fill_n' in d: prop = 'std::uninitialized_fill_n<...> (instance of the callee %s)' % d[d.find('__uninitialized_fill_n'):][:100]
    elif '~vector' in d: prop = 'std::pair<?, %s>::~pair() (first type: agent check)' % C
    else: prop = 'agent: instance named by callee'
    ev = 'callee %s [%s] %s ; source: %s' % (c, st, d[:220], 'rebuild/src/compiled row of 0x%s' % c.upper())
    sh = [x for x in bycallee.get(c, []) if x != a]
    rows.append([a, k['self'], 'callee_fixes_T (%s/%s)' % (k['class'], k['sub']), (k['keys'].split(' | ')[0] if k['keys'] else '-')[:120], ev, ' '.join(sh), prop])
# typed callees (main 2026-12-21, after 1d0a88ee9a): a proven typed callee (~CFoo, a typed member) fixes T / the class. Counted: callee
# status agree_* or split_fixable. Not counted: CBaseIntelligentPointer::GetPItem (the non-template base every CIntelligentPointer<T>
# instance calls: fixes no T; main approved those rows as T/iii) and descriptive stand-in callees (split_unknown, no template spelling).
done = {x[0] for x in rows}
if os.path.exists(TD + '/TYPED_CALLEE.tsv'):
    for r in csv.DictReader(open(TD + '/TYPED_CALLEE.tsv'), delimiter='\t'):
        a = r['address']
        if a in done: continue
        ev = [x for x in r['typed_callees'].split(' ; ') if re.search(r'\[(agree_[a-z]+|split_fixable)\]', x) and 'GetPItem@CBaseIntelligentPointer' not in x]
        if not ev: continue
        k = cl[a]; dd = ' ; '.join('%s %s' % (x.split(' ', 2)[0], und(x.split(' ', 2)[2])) for x in ev)
        prop = {'??1CTCBase': 'the destructor of a CTCBase-derived class (calls ~CTCBase); callers spell CTCActivationReceptor*_Destruct',
                '??0CCharString': 'an STLport _Construct / pair copy over the element type the CCharString / CWideString copy-constructors fix',
                '??1CWideString': 'an STLport _Destroy / pair destructor over the element type the ~CWideString / ~CCharString calls fix',
                '??0CWideString': 'an STLport _Construct / pair copy over the element type the CWideString copy-constructor fixes',
                '??1CCharString': 'an STLport _Destroy / pair destructor over the element type the ~CCharString calls fix',
                '??1CBaseIntelligentPointer': 'an STLport _Destroy / pair destructor over a CIntelligentPointer<T> element (calls ~CBaseIntelligentPointer)',
                'CPersistTraitsSLONG': 'a CTransferable<long>-style TransferOut member (the callee CPersistTraitsSLONG::TransferOut fixes the long trait)'}
        pn = next((v for kk, v in prop.items() if kk in r['typed_callees']), 'agent: class / T named by the typed callee')
        rows.append([a, k['self'], 'typed_callee (%s/%s)' % (k['class'], k['sub']), (k['keys'].split(' | ')[0] if k['keys'] else '-')[:120],
                     'callee ' + dd[:380], '', pn])
# vftable slot names (main 2026-12-21): a retail vftable slot whose same-offset donor vftable names the slot -> agent row with that name
done = {x[0] for x in rows}
if os.path.exists('VSLOT_ROWS.tsv'):
    for r in csv.DictReader(open('VSLOT_ROWS.tsv'), delimiter='\t'):
        a = r['address']
        if a in done or not r['donor_names'] or r['status'] not in ('standin', 'split_unknown', 'agree_unverified', 'generated_linkonly'): continue
        nm = sorted({x.split(':', 1)[1] for x in r['donor_names'].split(' ; ') if '|' not in x.split(':', 1)[1] and x.split(':', 1)[1] != '?'})
        prop = nm[0] if len(nm) == 1 else ('donors disagree / ICF-folded: ' + ' | '.join(nm)) if nm else 'ICF-folded in the donors: ' + r['donor_names'][:200]
        if a == '00550b80': prop += ' (lands generated in GEN_B02 as ?NUISystem_CMesh_GetIntMember_00550b80@T@@QAEHXZ; main: LF21 replaces it)'
        rows.append([a, r['self'], 'vftable_slot', '-', 'retail vftable 0x%s slot %s (COL offset %s); donor slot: %s' % (r['retail_vftable'], r['slot'], r['col_offset'], r['donor_names'][:300]), '', prop])
        done.add(a)
with open(os.environ.get('AGENT_OUT', 'AGENT_ROWS.tsv'), 'w') as o:
    o.write('address\tself\troute\tmatched_member\tevidence\tshared_callee_with\tproposed_name\n')
    for x in rows: o.write('\t'.join(x) + '\n')
print('rows', len(rows), collections.Counter(x[2].split(' ')[0] for x in rows))
