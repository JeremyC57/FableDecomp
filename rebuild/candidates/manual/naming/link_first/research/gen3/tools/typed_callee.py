#!/usr/bin/env python3
"""typed_callee.py TDIR : GEN3 extended callee scan (main 2026-12-21, 1d0a88ee9a as read by main: a proven typed callee such as ~CFoo or a
typed member fixes T / the class of a template-shaped or stand-in body). For every generatable candidate (class i / GX, or T / Q sub iii;
status standin / split_unknown / agree_unverified) list each direct call / jmp target outside the body whose landed self is a real
(non-generic, non-stand-in) name. Generic: _free, _malloc, operator new / delete, memset / memcpy, _Rb_global<bool> statics.
Stand-in: a name carrying a 6-8 digit hex address, a CRetail* / AutoTiny* / T / List / Pair / CIVCP stand-in class, or tracker status standin.
Writes TDIR/TYPED_CALLEE.tsv (one line per row: address, self, class, sub, typed callees)."""
import os, sys, json, csv, gzip, re
S = os.environ['S']; W = os.environ['W']; TD = sys.argv[1]
sys.path.insert(0, W + '/tools/decomp_pipeline/linux_lane/lane_tools/symbol_map'); os.environ.setdefault('REPO', W)
import match_bytes as mb
R = mb.Img(os.environ['FABLE_EXE']); trk = json.load(open(S + '/census/out/trk/real.json'))
CAT = {}
for l in gzip.open(S + '/symmap_in/starts.tsv.gz', 'rt'):
    p = l.split('\t')
    if len(p) >= 3 and p[2] == 'function': CAT[p[0]] = int(p[1])
GENERIC = re.compile(r'^(_free|_malloc|_memset|_memcpy|_memmove|\?\?2@YAPAXI@Z|\?\?3@YAXPAX@Z|\?\?_U@YAPAXI@Z|\?\?_V@YAXPAX@Z)$|_Rb_global@_N@std@@')
STANDIN = re.compile(r'[0-9a-fA-F]{6,8}|@CRetail|CRetail[A-Z_]|AutoTiny|@T@@|@List@@|@Pair@@|@CIVCP@@|_OnKill@@|_OnReadFinished@@|OnReadFinished@@')
n = 0
with open(TD + '/TYPED_CALLEE.tsv', 'w') as o:
    o.write('address\tself\tclass\tsub\ttyped_callees\n')
    for r in csv.DictReader(open(TD + '/CLASSES.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE):
        a = r['address']
        if not (r['class'] in ('i', 'GX') or (r['class'] in ('T', 'Q') and r['sub'] == 'iii')): continue
        if (trk.get(a) or {}).get('status') not in ('standin', 'split_unknown', 'agree_unverified'): continue
        sz = CAT.get(a); out = []
        for i in mb.MD.disasm(R.code(int(a, 16), sz), int(a, 16)):
            if i.mnemonic in ('call', 'jmp') and i.op_str.startswith('0x'):
                t = int(i.op_str, 16)
                if int(a, 16) <= t < int(a, 16) + sz: continue
                c = '%08x' % t; v = trk.get(c) or {}; s = v.get('self_leaf') or ''
                if not s or GENERIC.search(s) or STANDIN.search(s) or v.get('status') == 'standin': continue
                out.append('%s [%s] %s' % (c, v.get('status'), s))
        if out:
            o.write('\t'.join([a, r['self'], r['class'], r['sub'], ' ; '.join(sorted(set(out)))]) + '\n'); n += 1
print('rows with a typed callee:', n)
