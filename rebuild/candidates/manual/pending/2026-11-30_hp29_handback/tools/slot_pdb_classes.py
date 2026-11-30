#!/usr/bin/env python3
"""slot_pdb_classes.py <SLOT_OTHER.tsv> <rec.json> <out.tsv> <counts.txt>: HP28 item 4. Sorts HP27's pdb_name slot pairs (slot symbol in a PDB
set, target self not) into NF520's SLOT_QUEUE kinds. Per pair, with the fresh self from the rec dump (R507-4):
  folded          another spelling at the target is itself a PDB name of a different class scope (identical-COMDAT case; NF520 rule: leave, list)
                  or rtti-vtables-full.tsv puts the target in vftables of unrelated classes at different slot indices
  not_respell     same scope, but the mangled difference is beyond R489-3 (signature, convention, stand-in parameter types) -- by bucket
  same_scope      same scope (member@class equal), letter / const / ptr->ref / int-width difference, and no engine header for the class
  port_onto_header  an engine header for the class declares the member name (the row models the class locally)
  header_lane     an engine header for the class exists and lacks the member
  unclassified    the self's scope differs (stand-in free function / other class) and no header decides, or unparsed
Reads only (repo, rec dump). Columns: kind, bucket, header, then the input columns."""
import sys, csv, json, re, os, collections
R = '/home/user/FableDecomp'
src, recp, out, cnt = sys.argv[1:5]
rec = json.load(open(recp))
SS = {}
for l in open(R + '/rebuild/oracles/self_symbols.tsv', encoding='utf-8', errors='replace'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 1 and q[1].startswith('?'): SS[q[0].lower()] = q[1]
def self_of(t, fallback=''):
    rr = rec.get(t, {}); s = rr.get('self_leaf') or ''
    if not s and rr.get('n_spellings') == 1 and rr.get('names'): s = rr['names'][0]
    return s or fallback or SS.get(t, '')
rows = [r for r in csv.DictReader(open(src), delimiter='\t') if r['class'] == 'pdb_name']
eg = set(l.split('\t')[1].strip() for l in open(R + '/ghidra_out/egor_pdb_names.tsv', encoding='utf-8', errors='replace') if '\t' in l)
fw = set(l.split('\t')[1].strip() for l in open(R + '/ghidra_out/fablewin_pdb_names.tsv', encoding='utf-8', errors='replace') if '\t' in l)
ed = set()
for l in open(R + '/ghidra_out/egod_carved_names.tsv', encoding='utf-8', errors='replace'):
    for t in l.rstrip('\n').split('\t'):
        if t.startswith('?'): ed.add(t)
PDB = eg | fw | ed
vt = collections.defaultdict(set)
for l in csv.DictReader(open(R + '/rebuild/manifest/rtti-vtables-full.tsv'), delimiter='\t'): vt[l['func_va']].add((l['class'], l['slot']))
INC = R + '/rebuild/include/engine/'; hdrs = set(os.listdir(INC)); htext = {}
import subprocess
def demangle_all(syms):
    syms = sorted(set(x for x in syms if x)); r = subprocess.run(['llvm-undname'], input='\n'.join(syms) + '\n', capture_output=True, text=True)
    L = [l for l in r.stdout.split('\n')]; out = {}
    i = 0
    while i < len(L) - 1:
        if L[i] in syms: out[L[i]] = L[i + 1]; i += 2
        else: i += 1
    return out
DM = {}
def scope(sym):
    """(member, class '@'-joined innermost-first, access, conv, rest) from the demangled form; None when unparsed."""
    d = DM.get(sym)
    if not d or d == sym or 'error' in d.lower(): return None
    m = re.match(r'^(?:(public|protected|private): )?(?:(virtual|static) )?(.*?)(__thiscall|__cdecl|__fastcall|__stdcall) (.+?)\((.*)\)(.*)$', d)
    if not m: return None
    qual = m.group(5); ret = m.group(3).strip(); params = m.group(6); tail = m.group(7).strip()
    depth = 0; cut = -1
    for i in range(len(qual) - 1):
        ch = qual[i]
        if ch in '<(': depth += 1
        elif ch in '>)': depth -= 1
        elif depth == 0 and qual[i:i + 2] == '::': cut = i
    if cut < 0: return None
    cls, mem = qual[:cut], qual[cut + 2:]
    if 'deleting dtor' in mem: mem = 'deleting_dtor'
    return (mem, cls, (m.group(1) or '') + '/' + (m.group(2) or ''), m.group(4), (ret, params, tail))
def header_for(cls):
    base = re.sub(r'<.*$', '', cls); parts = base.split('::'); c = parts[-1]; ns = parts[:-1]
    cands = [('_'.join(ns) + '_' + c + '.h') if ns else None, c + '.h']
    for h in cands:
        if h and h in hdrs: return h
    return ''
def declares(h, member, cls=''):
    if h not in htext: htext[h] = open(INC + h, encoding='utf-8', errors='replace').read()
    if member == 'deleting_dtor':   # ??_E / ??_G: the header must declare a virtual destructor of the class
        c = re.sub(r'<.*$', '', cls).split('::')[-1]
        return re.search(r'virtual\s+~\s*' + re.escape(c) + r'\s*\(', htext[h]) is not None
    return re.search(r'\b' + re.escape(member) + r'\s*\(', htext[h]) is not None
def bucket(s1, s2):
    (r1, p1, q1), (r2, p2, q2) = s1[4], s2[4]
    if s1[3] != s2[3]: return 'c_convention'
    if (r1, p1, q1) == (r2, p2, q2): return 'a_letter_only'
    if (r1, p1) == (r2, p2): return 'b_letter_const'
    if re.search(r'CRetail|_[0-9a-f]{8}\b|N_00|Stand|_Retail', r2 + p2): return 'c_standin_type'
    if (r1, p1.replace('&', '*'), q1) == (r2, p2.replace('&', '*'), q2) or (r1, p1.replace('&', '*')) == (r2, p2.replace('&', '*')): return 'b_ptr_to_ref'
    n = lambda x: re.sub(r'\b(unsigned )?(long|int)\b', 'INT', x)
    if (n(r1), n(p1)) == (n(r2), n(p2)): return 'b_int_width'
    return 'c_signature'
DM.update(demangle_all([r['symbol'] for r in rows] + [self_of(r['target'], r['target_self']) for r in rows] + [n for r in rows for n in rec.get(r['target'], {}).get('names', [])]))
res = []; C = collections.Counter(); CB = collections.Counter()
for r in rows:
    s, t = r['symbol'], r['target']; rr = rec.get(t, {}); self_ = self_of(t, r['target_self'])
    others = set(n for n in rr.get('names', []) if n != s and n != self_)
    s1 = scope(s); s2 = scope(self_) if self_ else None
    fold = [n for n in others | ({self_} if self_ else set()) if n in PDB and scope(n) and s1 and scope(n)[1] != s1[1]]
    slots = vt.get(t, set()); idx = {x[1] for x in slots}
    kind = bk = ''; h = header_for(s1[1]) if s1 else ''
    if fold: kind, bk = 'folded', 'pdb_other_scope:' + '|'.join(sorted(fold))[:300]
    elif not s1: kind, bk = 'unclassified', 'unparsed_symbol'
    elif s2 and s2[0] == s1[0] and s2[1] == s1[1]:
        bk = bucket(s1, s2)
        if bk.startswith('c_'): kind = 'not_respell'
        elif not h: kind = 'same_scope'
        elif declares(h, s1[0], s1[1]): kind = 'port_onto_header'
        else: kind = 'header_lane'
    else:
        bk = 'scope_differs' if s2 else ('self_free_function' if self_ else 'no_self')
        if h and declares(h, s1[0], s1[1]): kind = 'port_onto_header'
        elif h: kind = 'header_lane'
        else: kind = 'unclassified'
    if len(idx) > 1 and kind not in ('folded',): bk += ';multi_slot_index'
    C[kind] += 1; CB[(kind, bk.split(':')[0].split(';')[0])] += 1
    res.append([kind, bk, h, s, t, r['witness'], r['vftable_slot'], rr.get('status', r['target_status']), self_, r['detail']])
with open(out, 'w') as f:
    f.write('kind\tbucket\theader\tsymbol\ttarget\twitness\tvftable_slot\ttarget_status\ttarget_self\tdetail\n')
    for x in sorted(res, key=lambda x: (x[0], x[4], x[3])): f.write('\t'.join(x) + '\n')
with open(cnt, 'w') as f:
    f.write('pdb_name pairs %d\n' % len(rows))
    for k, v in C.most_common(): f.write('%s\t%d\n' % (k, v))
    f.write('\nby kind / bucket\n')
    for k, v in sorted(CB.items()): f.write('%s\t%s\t%d\n' % (k[0], k[1], v))
print(open(cnt).read())
