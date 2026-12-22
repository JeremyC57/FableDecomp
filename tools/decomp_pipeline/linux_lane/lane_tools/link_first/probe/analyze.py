#!/usr/bin/env python3
"""analyze.py <tag> [--alias-out FILE]: classify the link of $LP/<tag> (link.log + link.map) against the row tables.
Inputs: $LP/rows.tsv, $LP/coff.tsv (coffscan of $LP/obj), census cache ($CENSUS, sha-matched to the worktree sources),
$FABLE_ROOT rebuild/oracles/reloc_bindings.tsv, self_symbols.tsv, naming/status/NAMES.tsv. Writes $LP/<tag>/*.tsv and summary.txt."""
import sys, os, re, collections, hashlib, glob, json
ROOT = os.environ['FABLE_ROOT']; LP = os.environ['LP']; CEN = os.environ.get('CENSUS', '$S/census/cache')
tag = sys.argv[1]; D = f'{LP}/{tag}'
alias_out = sys.argv[sys.argv.index('--alias-out') + 1] if '--alias-out' in sys.argv else None
S = open(f'{D}/summary.txt', 'w')
def say(*a):
    print(*a); print(*a, file=S)
def hx(a): return int(a, 16)
TEXT = (0x401000, 0x401000 + 0xe2b8a8); RDATA = (0x122d000, 0x1374000); DATA = (0x1374000, 0x143f000); IDATA = (0x143f000, 0x1443000)
def region(t):
    v = hx(t)
    for n, (lo, hi) in (('text', TEXT), ('rdata', RDATA), ('data', DATA), ('idata', IDATA)):
        if lo <= v < hi: return n
    return 'other'
# ---- rows
rows = {}; inc = {}; ps = open(f'{ROOT}/rebuild/build_candidates.ps1', encoding='utf-8-sig').read()
src_of = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: src_of[kv['Address'].lower()] = kv['Source']
for l in open(f'{LP}/rows.tsv').read().splitlines()[1:]:
    a, kind, ts, fl, ic = l.split('\t'); rows[a] = kind; inc[a] = [x for x in ic.split(',') if x]
objs = set(f[:-4] for f in os.listdir(f'{LP}/obj') if f.endswith('.obj'))
dropped = set(p for a, k in rows.items() if k == 'fat' for p in inc[a])
def obj_of(a, depth=0):
    k = rows.get(a)
    if k is None or k == 'library' or depth > 5: return None
    if k == 'thin':
        return obj_of(inc[a][0], depth + 1) if inc[a] and not inc[a][0].startswith('?') else None
    if a in dropped:
        for f, kk in rows.items():
            if kk == 'fat' and a in inc[f]: return obj_of(f, depth + 1)
    return a if a in objs else None
objof = {a: obj_of(a) for a in rows}
covers = collections.defaultdict(set)
for a, o in objof.items():
    if o: covers[o].add(a)
library = set(a for a, k in rows.items() if k == 'library')
failed = sorted(a for a, k in rows.items() if k in ('row', 'fat') and a not in objs)
say(f'rows {len(rows)}: ' + ', '.join(f'{k} {v}' for k, v in collections.Counter(rows.values()).most_common()))
say(f'objects in link set {len(objs - dropped)} (fat-row parents dropped {len(dropped & objs)}); rows with no object (compile failure) {len(failed)}')
open(f'{D}/compile_failures.tsv', 'w').write('addr\tsource\n' + ''.join(f'{a}\t{src_of.get(a,"")}\n' for a in failed))
# ---- census cache (sha-matched)
cache = {}
for p in os.listdir(CEN):
    if p.endswith('.tsv'):
        a, h = p[:8], p[9:-4]; cache.setdefault(a, []).append(h)
selfsym = {}; pairs = collections.defaultdict(set); miss = []
for a in rows:
    try: h = hashlib.sha1(open(f'{ROOT}/rebuild/src/compiled/{src_of[a]}', 'rb').read()).hexdigest()
    except Exception: h = None
    if h in cache.get(a, []):
        L = open(f'{CEN}/{a}.{h}.tsv').read().splitlines()
        hd = L[0].split('\t')
        if len(hd) >= 5 and hd[4]: selfsym[a] = hd[4]
        for x in L[1:]:
            s, t = x.split('\t'); pairs[a].add((s, t.lower()))
    else:
        miss.append(a)
        m = re.search(r'^//\s*Leaf:\s*(\S+)', open(f'{ROOT}/rebuild/src/compiled/{src_of[a]}', encoding='utf-8', errors='replace').read(), re.M)
        if m: selfsym[a] = m.group(1)
say(f'census cache sha-matched rows {len(rows)-len(miss)}; stale/missing {len(miss)} (self from the Leaf line; their reference pairs unknown)')
open(f'{LP}/self.tsv', 'w').write(''.join(f'{a}\t{s}\n' for a, s in sorted(selfsym.items())))
selfaddrs = collections.defaultdict(set)
for a, s in selfsym.items(): selfaddrs[s].add(a)
for l in open(f'{ROOT}/rebuild/oracles/self_symbols.tsv').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) >= 4 and q[2].startswith('LIBRARY'):
        for s in (q[1], q[3]):
            if s: selfaddrs[s].add(q[0].lower()); library.add(q[0].lower())
# ---- symbol -> retail targets
tgt = collections.defaultdict(set)
for l in open(f'{ROOT}/rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]:
    q = l.split('\t')
    if len(q) >= 2: tgt[q[0]].add(q[1].lower())
for a, ps_ in pairs.items():
    for s, t in ps_: tgt[s].add(t)
names_sym = collections.defaultdict(set); names_stat = {}
for l in open(f'{ROOT}/rebuild/candidates/manual/naming/status/NAMES.tsv').read().splitlines()[1:]:
    q = l.split('\t'); names_stat[q[0].lower()] = q[3]
    if q[1]: names_sym[q[1]].add(q[0].lower())
for s, ads in selfaddrs.items(): tgt[s] |= ads
# ---- COFF
defs = collections.defaultdict(list); undef_by = collections.defaultdict(set); static_defs = collections.defaultdict(set); objalias = []
for l in open(f'{LP}/coff.tsv'):
    q = l.rstrip('\n').split('\t'); o, k, s = q[0], q[1], q[2]
    if o in dropped: continue
    if k == 'D': defs[s].append((o, int(q[4]), int(q[5]), q[6], q[3]))
    elif k == 'C': defs[s].append((o, -1, int(q[5]), '', 'common'))
    elif k == 'U': undef_by[s].add(o)
    elif k == 'S': static_defs[s].add(o)
    elif k == 'A': objalias.append((o, s, q[3]))
# ---- link log
log = open(f'{D}/link.log', errors='replace').read().splitlines()
unres = collections.Counter(); dupl = collections.Counter(); other = collections.Counter(); nlines = collections.Counter()
for l in log:
    m = re.search(r'(LNK\d{4})', l)
    if not m: continue
    c = m.group(1); nlines[c] += 1
    if c in ('LNK2001', 'LNK2019'):
        m2 = re.search(r'unresolved external symbol (?:"[^"]*" \((\S+)\)|(\S+))', l); unres[m2.group(1) or m2.group(2)] += 1
    elif c in ('LNK2005', 'LNK4006'):
        m2 = re.search(r'(?:"[^"]*" \((\S+)\)|(\S+)) already defined', l); dupl[m2.group(1) or m2.group(2)] += 1
    elif c not in ('LNK4088',): other[l.strip()[:300]] += 1
say('link message codes: ' + ', '.join(f'{k} {v}' for k, v in sorted(nlines.items())))
say(f'unique unresolved symbols {len(unres)}; unique duplicate-definition symbols reported by link {len(dupl)}')
for k, v in other.most_common(20): say('  other:', v, k)
# ---- map
mapdef = {}
if os.path.exists(f'{D}/link.map'):
    for l in open(f'{D}/link.map', errors='replace'):
        f = l.split()
        if len(f) >= 4 and re.match(r'[0-9a-f]{4}:[0-9a-f]{8}$', f[0]) and re.match(r'[0-9a-f]{8}$', f[2]):
            mapdef.setdefault(f[1], (f[2], f[-1][:-4] if f[-1].endswith('.obj') else f[-1]))
if not mapdef:   # no map (coff-only run): the linker keeps the first definition in command-line (= sorted object) order
    for s_, L_ in defs.items(): mapdef[s_] = ('', L_[0][0])
    say('binding check uses simulated first-definition order (no link.map)')
CRT_PATS = [r'^__imp_', r'^___?(rtc|security|SEH_|except_handler|CxxFrameHandler|chkstk|alloca|ftol|all(mul|div|rem|shl|shr)|aull(div|rem|shr)|load_config|fltused|ldused|purecall|CI[a-z]+[0-9]*$|CxxThrowException|EH_prolog|ArrayUnwind|local_unwind|global_unwind|abnormal_termination|NLG|setjmp|longjmp|dllonexit|onexit|initterm|getmainargs|set_app_type|p__|controlfp|XcptFilter|c?exit|amsg_exit|adjust_fdiv|RTC_|xc_|xi_|xp_|xt_|tls_|crt)',
            r'^_(mem|str|wcs|_str|_wcs|_mbs|_tcs)[a-z0-9_]*$', r'^_(sprintf|swprintf|printf|vsprintf|vswprintf|_vsnprintf|_snprintf|_snwprintf|_vsnwprintf|sscanf|swscanf|atoi|atof|atol|_atoi64|_itoa|_ltoa|_ultoa|_wtoi|_wtol|qsort|bsearch|rand|srand|malloc|free|realloc|calloc|_msize|abs|labs|fabs|floor|ceil|sqrt|sin|cos|tan|atan|atan2|acos|asin|exp|log|log10|pow|fmod|modf|frexp|ldexp|_hypot|_isnan|_finite|time|_time64|localtime|gmtime|mktime|clock|_ftime|fopen|fclose|fread|fwrite|fseek|ftell|fflush|fprintf|fputs|fgets|_wfopen|toupper|tolower|towupper|towlower|isalpha|isdigit|isspace|isalnum|isupper|islower|isprint|iswalpha|iswdigit|iswspace|_errno|abort|exit|_exit|atexit|_beginthreadex|_endthreadex|_beginthread|setlocale|getenv|_purecall|_CxxThrowException|_onexit|terminate|_set_new_handler|_set_se_translator|_controlfp|_control87|_clearfp|_statusfp|_fpreset|signal|raise|_assert|_wassert)$',
            r'^\?\?[23]@YA', r'^\?\?_[UV]@YA', r'^\?terminate@@', r'^\?_type_info', r'type_info@@', r'^\?what@exception@std', r'^\?\?[01_][0-9A-Z]?(exception|bad_alloc|bad_cast|bad_typeid)@', r'^__(CT|TI|CTA)', r'^\?\?_R0\?AV(exception|bad_alloc|bad_cast|bad_typeid|type_info)']
CRT = re.compile('|'.join('(?:%s)' % x for x in CRT_PATS))
cls = {}; detail = {}
for s in unres:
    ts = tgt.get(s, set()) | names_sym.get(s, set())
    m = re.match(r'^_?(?:DAT|PTR|FUN|LAB|SUB|sub|g_DAT|s_DAT|PTR_DAT|PTR_LAB|PTR_FUN|UNK|BYTE|WORD|DWORD|float|double)_([0-9a-fA-F]{8})', s) or re.search(r'(?:DAT|PTR|FUN|sub|Global|Unk|Data)_?([0-9a-fA-F]{8})\b', s)
    if m and not ts: ts = {m.group(1).lower()}
    landed = sorted(t for t in ts if objof.get(t))
    lib = [t for t in ts if t in library]
    if s.startswith('__imp_') or any(region(t) == 'idata' for t in ts): c = 'c_import'
    elif lib or (CRT.search(s) and not landed): c = 'c_crt_lib'
    elif landed:
        defined_as = sorted(set(selfsym.get(t, '?') for t in landed))
        c = 'a_split' if len(set(landed)) == 1 else 'a_split_multi_target'
        detail[s] = (','.join(landed), ' '.join(defined_as))
    elif ts:
        r = collections.Counter(region(t) for t in ts).most_common(1)[0][0]
        kinds = set(rows.get(t) for t in ts)
        if r == 'text':
            c = 'b_missing_code'
            if any(rows.get(t) for t in ts): c = 'b_row_without_object'
        elif r in ('data', 'rdata'): c = 'b_missing_data_' + r
        else: c = 'd_other_target'
        detail[s] = (','.join(sorted(ts))[:200], '')
    else:
        if s.startswith('??_7') or s.startswith('??_R') or s.startswith('??_8'): c = 'd_vftable_rtti'
        elif re.search(r'@@[23]', s): c = 'd_data_symbol'
        elif s.startswith('?'): c = 'd_function_no_table'
        else: c = 'd_c_symbol_no_table'
    cls[s] = c
# data vs function for C symbols: from coff U isfunc flag
isfunc = {}
for l in open(f'{LP}/coff.tsv'):
    q = l.rstrip('\n').split('\t')
    if q[1] == 'U' and q[2] in unres: isfunc[q[2]] = isfunc.get(q[2], 0) | int(q[7] or 0)
for s, c in cls.items():
    if c == 'd_c_symbol_no_table' and not isfunc.get(s): cls[s] = 'd_data_symbol'
# referencing context of each unresolved symbol (R lines): from the object's graded self function(s), from a vftable / RTTI
# COMDAT, from a scalar/vector deleting destructor, or from another function of the TU (inline helper, template instance)
objselfs = collections.defaultdict(set)
for o, ads in covers.items():
    for a in ads:
        if selfsym.get(a): objselfs[o].add(selfsym[a])
refctx = collections.defaultdict(collections.Counter)
for l in open(f'{LP}/coff.tsv'):
    q = l.rstrip('\n').split('\t')
    if q[1] != 'R' or q[2] not in cls or q[0] in dropped: continue
    ow = q[4]
    if ow in objselfs.get(q[0], ()): k = 'self'
    elif ow.startswith(('??_7', '??_R', '??_8')): k = 'vftable_rtti'
    elif ow.startswith(('??_G', '??_E')): k = 'deleting_dtor'
    elif q[3].startswith('.CRT') or ow.startswith(('??__E', '??__F', '_$E', '$E')): k = 'static_init'
    elif q[3] in ('.data', '.rdata', '.bss') or not ow: k = 'data_section'
    else: k = 'other_tu_function'
    refctx[q[2]][k] += 1
def ctxsum(s):
    c = refctx.get(s)
    if not c: return 'none'
    return 'self' if c['self'] else max(c, key=c.get)
for s, c in list(cls.items()):
    if c in ('d_function_no_table', 'd_c_symbol_no_table', 'd_data_symbol'):
        if '?A0x' in s: cls[s] = 'd_anon_namespace_cross_tu'
        elif re.match(r'^\?[a-z]{1,3}\d[\d_]*@', s): cls[s] = 'd_vslot_placeholder'
        elif c == 'd_function_no_table': cls[s] = 'd_function_no_table_from_' + ctxsum(s)
cc = collections.Counter(cls.values())
say('\n## unresolved (unique symbols) by class')
for k, v in sorted(cc.items()): say(f'{k}\t{v}\t(referencing lines {sum(unres[s] for s in cls if cls[s]==k)})')
with open(f'{D}/unresolved.tsv', 'w') as f:
    f.write('class\tsymbol\tlnk_lines\tn_referencing_objs\tref_context\ttargets\ttarget_row_self_symbols\n')
    for s in sorted(cls, key=lambda s: (cls[s], s)):
        t, ds = detail.get(s, ('', ''))
        f.write(f'{cls[s]}\t{s}\t{unres[s]}\t{len(undef_by.get(s, ()))}\t{" ".join(f"{k}:{v}" for k, v in refctx.get(s, {}).items())}\t{t}\t{ds}\n')
# ---- duplicates (from COFF, all symbols defined in >1 object)
dup = {}
for s, L in defs.items():
    if len(L) < 2: continue
    strong = [x for x in L if x[1] in (0, 1)]; anyc = [x for x in L if x[1] not in (0, 1)]
    if strong and len(L) > 1: k = 'strong'
    else: k = 'pickany_identical' if len(set(x[3] for x in L)) == 1 and len(set(x[2] for x in L)) == 1 else 'pickany_differ'
    sa = selfaddrs.get(s, set()) & set(rows)
    where = 'diff_addr' if len(sa) >= 2 else ('same_addr' if len(sa) == 1 else 'no_self_row')
    dup[s] = (k, where, L, sa)
say('\n## duplicate definitions (symbol defined in >1 link object; COFF scan)')
dc = collections.Counter((v[0], v[1]) for v in dup.values())
for k, v in sorted(dc.items()): say(f'{k[0]}\t{k[1]}\t{v}')
say(f'link-reported duplicate symbols (LNK2005/LNK4006): {len(dupl)}; of them strong in COFF: {sum(1 for s in dupl if s in dup and dup[s][0]=="strong")}')
with open(f'{D}/duplicates.tsv', 'w') as f:
    f.write('kind\taddr_relation\tsymbol\tn_objs\tobjs\tself_addrs\n')
    for s, (k, w, L, sa) in sorted(dup.items(), key=lambda x: (x[1][0], x[1][1], x[0])):
        if k == 'pickany_identical' and w == 'no_self_row': continue   # header inlines / literals: harmless, counted only
        f.write(f'{k}\t{w}\t{s}\t{len(L)}\t{",".join(x[0] for x in L[:12])}\t{",".join(sorted(sa))}\n')
# ---- binding check: every census (row, symbol, target) reference whose symbol resolves
ALIAS = {}   # /ALTERNATENAME files named in this link's command (an aliased reference is checked under the symbol it resolved to)
for a_ in (open(f'{D}/cmd.txt').read().split() if os.path.exists(f'{D}/cmd.txt') else []):
    if a_.startswith('@') and 'objs.rsp' not in a_:
        pth = a_[1:].replace('Z:', '').replace('\\', '/')
        for l in open(pth):
            if l.startswith('/ALTERNATENAME:'): f_, t_ = l.strip()[15:].split('=', 1); ALIAS[f_] = t_
if ALIAS: say(f'aliases in this link: {len(ALIAS)}')
bc = collections.Counter(); wrong = collections.defaultdict(set)
for a, ps_ in pairs.items():
    if objof.get(a) is None: continue
    for s, t in ps_:
        via = s in ALIAS and s not in defs
        if via: bc['(resolved through an alias)'] += 1; s = ALIAS[s]
        if s not in mapdef:
            bc['unresolved_or_unmapped'] += 1; continue
        if not re.match(r'[0-9a-f]{8}$', t) or t not in rows:
            bc['target_not_a_row'] += 1; continue
        if t in library: bc['target_library'] += 1; continue
        o = mapdef[s][1]
        if t in covers.get(o, ()): bc['ok_defining_object_is_target'] += 1; bc['  alias:ok_defining_object'] += via
        elif len(selfaddrs.get(s, set()) & set(rows)) > 1:   # (added after the run, untested) one spelling is the self of several rows:
            bc['WRONG_symbol_shared_by_several_rows'] += 1; wrong[(s, t)].add(('wrong_shared_spelling', o))   # the linker keeps one body
        elif t in selfaddrs.get(s, ()):
            to = objof.get(t); mine = [x for x in defs.get(s, []) if x[0] == to]; ch = [x for x in defs.get(s, []) if x[0] == o]
            if mine and ch and mine[0][3] == ch[0][3] and mine[0][2] == ch[0][2]: bc['ok_identical_pickany_copy'] += 1; bc['  alias:ok_identical_copy'] += via
            else: bc['copy_of_target_but_differs'] += 1; bc['  alias:copy_differs'] += via; wrong[(s, t)].add(('copy_differs', o))
        elif selfaddrs.get(s, set()) & set(rows):
            bc['WRONG_symbol_is_self_of_another_row'] += 1; bc['  alias:WRONG_other_row_self'] += via; wrong[(s, t)].add(('wrong_other_row_self', o))
        else:
            k_ = 'strong' if any(x[1] in (0, 1) for x in defs.get(s, [])) else 'pickany'
            bc['WRONG_bound_to_non_row_copy_' + k_] += 1; bc['  alias:WRONG_nonrow_copy'] += via; wrong[(s, t)].add(('wrong_nonrow_copy_' + k_, o))
say('\n## binding check of census references (row, symbol, retail target) whose symbol resolved in the link')
for k, v in sorted(bc.items()): say(f'{k}\t{v}')
say('unique (symbol, target) pairs: ' + ', '.join(f'{k} {v}' for k, v in sorted(collections.Counter(x[0] for v in wrong.values() for x in set((y[0], 0) for y in v)).items())))
with open(f'{D}/wrong_bindings.tsv', 'w') as f:
    f.write('kind\tsymbol\tretail_target\ttarget_row_self\tbound_object\tbound_object_covers\n')
    for (s, t), v in sorted(wrong.items()):
        for k, o in sorted(v): f.write(f'{k}\t{s}\t{t}\t{selfsym.get(t,"")}\t{o}\t{",".join(sorted(covers.get(o, ())))[:120]}\n')
# ---- alias table
if alias_out:
    defined = set(defs)
    al = []; drop = collections.Counter(); dropl = []; anonhow = collections.Counter()
    for s in sorted(s for s in cls if cls[s] in ('a_split', 'a_split_multi_target')):
        landed = sorted(set(t for t in (tgt.get(s, set()) | names_sym.get(s, set())) if objof.get(t)))
        tos = sorted(set(selfsym.get(t) for t in landed if selfsym.get(t)))
        if len(landed) > 1 and len(tos) > 1: drop['multi_target'] += 1; dropl.append(('multi_target', s, ','.join(landed), ' '.join(tos))); continue
        if not tos: drop['no_self_symbol'] += 1; dropl.append(('no_self_symbol', s, ','.join(landed), '')); continue
        to = tos[0]
        if to not in defined:
            st = 'self_static' if to in static_defs else 'self_not_defined'
            drop[st] += 1; dropl.append((st, s, ','.join(landed), to)); continue
        if to == s: drop['self_equals_from'] += 1; dropl.append(('self_equals_from', s, ','.join(landed), to)); continue
        al.append((s, to, landed[0]))
    # anonymous-namespace hashes are per-TU (path-dependent): alias an unresolved ?A0x<hash> symbol to the one defined symbol that
    # is equal once every hash is blanked
    AN = re.compile(r'\?A0x[0-9a-f]{8}')
    anidx = collections.defaultdict(set)
    for d_ in defined:
        if '?A0x' in d_: anidx[AN.sub('?A0x', d_)].add(d_)
    # (B's proposal, 2026-12-22) the retail address the referencing row binds decides: census pairs are read with the hash blanked, because the
    # census compiled the rows under other paths. target row -> its self; data / no self -> the candidate whose own object binds that address
    mp = collections.defaultdict(lambda: collections.defaultdict(set))   # object -> masked symbol -> retail addresses
    for a, ps_ in pairs.items():
        o_ = objof.get(a)
        if not o_: continue
        for x, t in ps_:
            if '?A0x' in x: mp[o_][AN.sub('?A0x', x)].add(t)
        if '?A0x' in selfsym.get(a, ''): mp[o_][AN.sub('?A0x', selfsym[a])].add(a)
    for s in sorted(s for s in cls if cls[s] == 'd_anon_namespace_cross_tu'):
        k_ = AN.sub('?A0x', s); c_ = anidx.get(k_, set()); ts = set()
        for o_ in undef_by.get(s, ()): ts |= mp.get(o_, {}).get(k_, set())
        to = how = None
        if len(ts) == 1:
            t = next(iter(ts)); own = objof.get(t); in_home = sorted(c for c in c_ if own and any(x[0] == own for x in defs[c]))
            by_addr = sorted(c for c in c_ if any(t in mp.get(x[0], {}).get(k_, ()) for x in defs[c]))
            tself = selfsym.get(t, ''); ms = AN.sub('?A0x', tself)
            if in_home: to, how = in_home[0], 'anon:home object of ' + t
            elif own and tself in defined: to, how = tself, 'anon:self of ' + t
            elif own and '?A0x' in tself and [d_ for d_ in anidx.get(ms, ()) if any(x[0] == own for x in defs[d_])]:
                to, how = sorted(d_ for d_ in anidx[ms] if any(x[0] == own for x in defs[d_]))[0], 'anon:self of ' + t
            elif by_addr: to, how = by_addr[0], f'anon:definer that binds {t} ({len(by_addr)} definers)'
        if not to and len(c_) == 1 and not ts: to, how = next(iter(c_)), 'anon:only candidate, no address'
        if to: al.append((s, to, how)); anonhow[re.sub(r'[0-9a-f]{8}|\(.*', '', how).strip()] += 1
        else:
            r_ = 'anon_' + ('several_targets' if len(ts) > 1 else 'candidate_elsewhere' if c_ and ts else 'no_candidate' if not c_ else 'ambiguous'); drop[r_] += 1
            dropl.append((r_, s, ','.join(sorted(ts)), ' '.join(sorted(c_))))
    say('anonymous-namespace aliases: ' + ', '.join(f'{k} {v}' for k, v in anonhow.items()))
    open(alias_out, 'w').write(''.join(f'/ALTERNATENAME:{s}={to}\n' for s, to, _ in al))
    with open(f'{D}/alias_table.tsv', 'w') as f:
        f.write('from\tto\ttarget\n'); f.writelines(f'{s}\t{to}\t{t}\n' for s, to, t in al)
    with open(f'{D}/alias_dropped.tsv', 'w') as f:
        f.write('reason\tfrom\ttargets\tself_symbols\n'); f.writelines('\t'.join(x) + '\n' for x in dropl)
    say(f'\n## alias table: {len(al)} lines written to {alias_out}; not aliasable: ' + ', '.join(f'{k} {v}' for k, v in drop.items()))
json.dump({'cls': cls}, open(f'{D}/cls.json', 'w'))
S.close()
