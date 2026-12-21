#!/usr/bin/env python3
"""tier.py RESULTS.jsonl OUT.tsv : tier each generator pass (tinst3 / U-tinst) the way FZ2 / LF22 do, at the AUTO1 index.
 clean   = MATCH/RM, COMDAT identical to the binder's copy (when the binder defines it), no strong definition, no extra external, every
           shared COMDAT identical;
 A       = clean, the generated source has no row-local class/struct model of a class with a shared header;
 A_local = clean, no model of a header class, but X's scope is declared in the binder's own text (FZ2 local_decl): the name rests on a
           made-up type, so it is a best guess (descriptive), not caller-binding evidence
 C_multi = a third caller spelling is bound at several addresses (group 3, not fixed by the alias table)
 B       = clean, carries such a model (owner: allowed, LOCAL_MODEL_CLEANUP);
 S       = the HEAD self already is X (nothing to respell; the split is elsewhere)
 D       = X itself carries a stand-in token (naming_status STANDIN): consistent and link-fixed, but the tracker reads standin
 X2      = X already is the HEAD self of another address (gate step 3c: one name, one address)
 O       = a binder still spells the old self (EXTRA_RULES exact-spelling-binder rule: it must be retyped in the same kit; not generated)
 C       = another caller binds the target under a third spelling (needs that caller respelt in the same kit);
 (claims by paused lanes are reported in the claims column, not as a tier)"""
import sys, os, re, json, glob, csv, pickle
sys.path.insert(0, (os.environ.get('AUTO1_ROOT') or '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wt_gen4') + '/tools/decomp_pipeline')
from naming_status import STANDIN
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
ROOT = os.environ.get('AUTO1_ROOT', S + '/wt_gen4'); WORK = os.environ.get('AUTO1_WORK', S + '/auto1/work/tinst3')
ix = pickle.load(open(S + '/auto1/work/idx70b.pkl', 'rb')); rec, rev = ix[1], ix[2]
op = {r['address']: r for r in csv.DictReader(open(S + '/auto1/work/open39.tsv'), delimiter='\t')}
HDRS = set(os.path.basename(h)[:-2] for h in glob.glob(ROOT + '/rebuild/include/engine/*.h'))
HDRS |= set(h.split('_')[-1] for h in HDRS)
def models(src):
    return sorted(set(m.group(2) for m in re.finditer(r'\b(class|struct)\s+(\w+)\s*(?::[^{;()]*)?\{', src) if m.group(2) in HDRS))
# FZ2 analyze.py local_decl (copied): is the spelling's scope declared in the binder's row text (row-local model) or a shared header?
def srctext(a):
    try: return open(ROOT + '/rebuild/src/compiled/' + rec[a]['src'], errors='replace').read()
    except Exception: return ''
def strip(t):
    t=re.sub(r'//[^\n]*','',t); t=re.sub(r'/\*.*?\*/','',t,flags=re.S); return t
def names_of(sym):
    """scope identifiers of a decorated name (outermost class etc.), crude"""
    m=re.match(r'^\?\??(?:\$)?([A-Za-z_0-9]+)',sym)
    ids=re.findall(r'[A-Za-z_]\w*',sym.split('@@')[0])
    return ids
def local_decl(a,sym):
    """is the spelling's own scope declared in the row text (row-local model / extern) rather than a header?"""
    t=strip(srctext(a))
    ids=names_of(sym)
    if not ids: return '?'
    if '@std@@' in sym or sym.startswith('??$') and 'std@@' in sym:
        return 'local' if re.search(r'\bnamespace\s+std\b',t) else 'header'
    # class scope: second id for members ?m@C@@ ; for free ?f@@Y
    m=re.match(r'^\?\?[0-9A-Z_]\w?\??\$?([A-Za-z_]\w*)',sym) or None
    parts=sym.split('@@')[0].lstrip('?').split('@')
    free = re.match(r'^\?[A-Za-z_]\w*@@Y',sym) is not None
    if free:
        fn=parts[0]
        return 'local' if re.search(r'\b'+re.escape(fn)+r'\s*\(',t) and re.search(r'(?m)^[^\n=]*\b'+re.escape(fn)+r'\s*\([^;{]*\)\s*;',t) else 'header'
    cls=[p for p in parts if p and not p.startswith('$')]
    c=cls[-1] if cls else ''
    c=re.sub(r'^\?\$','',c)
    cands=[re.sub(r'^\?*\$?','',p) for p in parts[1:]] or [re.sub(r'^\?*\$?_?[0-9A-Z]?','',parts[0])]
    for c in cands:
        c=re.match(r'[A-Za-z_]\w*',c)
        if c and re.search(r'\b(?:class|struct)\s+'+re.escape(c.group(0))+r'\b[^;{]*\{',t): return 'local'
    return 'header'

tgts = {}
selfof = {}
for a_, r_ in rec.items():
    if r_.get('self'): selfof.setdefault(r_['self'], set()).add(a_)
for t_, l_ in rev.items():
    for b_, s_ in l_: tgts.setdefault(s_, set()).add(t_)
w = open(sys.argv[2], 'w'); w.write('address\tform\tstatus\tclean\ttier\tmodels\tthird_spellings\tclaims\tX\tbinder\tx_decl\n')
for l in open(sys.argv[1]):
    r = json.loads(l); T = r['T']
    ok = r['status'] in ('MATCH', 'RELOCATION_MATCH') and (r.get('ident_B') or r.get('binder_defines') is False)
    # extras accepted: the placement operator new that the 0x0042D910 / 0x004371A0 construction-scaffolding form already emits (a no-home,
    # unreached pick-any COMDAT, LF5_HITEV_1 ruling) and static EH labels ($L...); any other new external is not clean
    ex_ = [s for s in r.get('extra_syms', []) if s != '??2@YAPAXIPAX@Z' and not s.startswith('$L')]
    clean = ok and not r.get('strong') and not (ex_ or r.get('extra', 0) > len(r.get('extra_syms', []))) and r.get('shared', 0) == r.get('shared_ok', 0)
    f = '%s/%s.%s.cpp' % (r.get('work', WORK), T, r.get('form', 'tmpl'))
    src = open(f, errors='replace').read() if os.path.exists(f) else ''
    ms = models(src) if clean else []
    selfs = rec.get(T, {}).get('self', '')
    third = sorted(set(x for _, x in rev.get(T, []) if x not in (r['X'], selfs)))
    cl = op.get(T, {}).get('claims', '')
    oldb = sorted(set(b for b, x in rev.get(T, []) if x == selfs and b != T))
    xd = local_decl(r['B'], r['X']) if clean else ''
    multi = [y for y in third if len(tgts.get(y, ())) > 1]
    tier = '-' if not clean else ('S' if r['X'] == selfs else (('X2' if (selfof.get(r['X'], set()) - {T}) else ('O' if oldb else ('D' if STANDIN.search(r['X']) else (('C_multi' if multi else 'C') if third else ('B' if ms else ('A' if xd == 'header' else 'A_local'))))))))
    w.write('\t'.join([T, r.get('form', ''), r['status'], 'y' if clean else 'n', tier, ','.join(ms), ' | '.join(third)[:400], cl, r['X'], r['B'], xd]) + '\n')
