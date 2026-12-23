"""fill.py: op F of plan.py. A class model that has only a stand-in (`virtual void v00();`) or only its destructor gets the virtual functions of its
retail table: the ones its own class has in its body, the inherited ones in the model of the base. Refuses where the base would have to be a class the
row does not have (then: hand)."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from vt import *; import json, pdbn, cxx
from want import SELF, pe
want = json.load(open(ME + '/work/want.json'))
FIX = {q[0]: q[2] for q in (l.rstrip('\n').split('\t') for l in open(ME + '/work/rowfix.tsv'))}
VN = {}
for q in rd(S + '/lanes/LK2/out4/vft/vft_names.tsv'):
    if q['retail']: VN[q['table']] = q['retail'].split()[0]
SC = {}
for q in rd(S + '/lanes/LK2/out4/vft/vft_copies.tsv'):
    if q['retail_slots'].isdigit(): SC[q['table']] = int(q['retail_slots'])
VN.update({'??_7CEntityScriptBase@@6B@': '012c3224', '??_7CScriptBase@@6B@': '012c1648'}); SC.update({'??_7CEntityScriptBase@@6B@': 7, '??_7CScriptBase@@6B@': 5})
ROWS1 = {n for n in SELF.values() if n.startswith('??1')}
def names(p):
    """right names of the class's retail table"""
    t = '??_7%s@@6B@' % '@'.join(reversed(p.split('::')))
    if t in want: w = next(iter(want[t].values()))['slots']; return [FIX.get(s[0]) or s[2] or s[1] for s in w]
    if t in VN and t in SC:
        a = int(VN[t], 16); return [FIX.get('%08x' % v) or ('__purecall' if v == 0xbfea08 else SELF.get(v)) for v in (pe.u32(a + 4*i) for i in range(SC[t]))]
    return None
def decl(n, cls, pure=False):
    """(declaration, access, forward declarations) of a virtual member from its name; None where a type is nested or a template"""
    u = undname([n])[n]; m = re.match(r'(public|protected|private): virtual (.*?)\s*__thiscall (.*)$', u)
    if not m: return None
    a, ret, rest = m.groups(); q = cls.replace('::', '::') + '::'
    i = rest.find(q); 
    if i != 0: return None
    rest = rest[len(q):].rstrip(); rest = re.sub(r'\)\s*const\s*$', ') const', rest); rest = rest.replace('(void)', '()'); body = ret + ' ' + rest
    fw = set(re.findall(r'\b(class|struct|enum) ([\w:]+(?:<)?)', body))
    if any('::' in y or '<' in y for x, y in fw): return None
    t = 'virtual ' + re.sub(r'\b(class|struct|enum) ', '', body); t = re.sub(r'\s+([*&])', r'\1', t); t = re.sub(r'([*&])(?=\w)', r'\1 ', t)
    return t + (' = 0' if pure else '') + ';', a, sorted('%s %s;' % x for x in fw)
def fill(r, p, seen=()):
    """the model of class p in row r gets its whole table; True when done"""
    if ('F', p) in r.done: return True
    N = names(p); d = r.cls(p)
    if not N or not d: r.no.append((p, 'F: no table address' if not N else 'F: class body not found once')); return False
    if not d and False: pass
    helper = False
    base = re.sub(r'\b(public|private|protected|virtual)\b', '', d['bases']).strip()
    if ',' in base: r.no.append((p, 'F: two bases')); return False
    ns = p.rsplit('::', 1)[0] + '::' if '::' in p else ''; bc = base.split('<')[0].strip().lstrip(':')
    cand = [x for x in r.L if bc and x['name'].split('<')[0] == bc.split('::')[-1]]; bp = cand[0]['path'] if len(cand) == 1 else None
    if bp and not names(bp):                                      # a helper base of the row, no class of retail: allowed when it brings only a destructor
        hv = [t for a, e, t in cxx.members(r.b, cand[0]) if re.match(r'(?:FABLE_\w+\s+)?virtual\b', t)]
        if all('~' in t.split('(')[0] for t in hv) and not cand[0]['bases']: bp = None; bc = ''; helper = bool(hv)
    own = [i for i, n in enumerate(N) if n and (scope(n) == p or n.startswith('??_G') )]; inh = [i for i, n in enumerate(N) if i not in own]
    root = not bc
    helper = bool(d['bases']) and root and helper
    if any(n is None for n in N): r.no.append((p, 'F: a slot without a landed row')); return False
    foreign = [i for i in inh if N[i] != '__purecall']
    mem = cxx.members(r.b, d); virt = [(a, e, t) for a, e, t in mem if re.match(r'(?:FABLE_\w+\s+)?virtual\b', t)]
    ph = [(a, e, t) for a, e, t in virt if re.match(r'virtual void \w+\s*\(\s*(?:void)?\s*\)\s*;', re.sub(r'[ \t]+', ' ', t)) and re.match(r'(?:v|b|f|e|m|h|s|t|Slot|slot|vfunc|_slot)_?\d+$', re.search(r'(\w+)\s*\(', t).group(1))]
    dt = [(a, e, t) for a, e, t in mem if re.match(r'(?:FABLE_\w+\s+)?(?:virtual\s+)?~', t)]; other = [x for x in virt if x not in ph and x not in dt]
    if any('{' in t for a, e, t in other): r.no.append((p, 'F: virtual function with a body')); return False
    use = [re.search(r'(\w+)\s*\(', t).group(1) for a, e, t in ph + other]; rest = r.b
    for a, e, t in ph + other: rest = rest[:a] + ' ' * (e - a) + rest[e:]
    called = [u for u in use if re.search(r'(?:->|\.|::)\s*%s\s*\(' % u, rest)]
    good = {method(n) for n in N if n}
    if [u for u in called if u not in good]: r.no.append((p, 'F: %s is called in the row' % called)); return False
    if root and foreign:
        cs = {scope(N[i]) for i in foreign} - {None}
        hd = {'CEntityScriptBase': 'E', 'CScriptBase': 'S'}
        need = 'CEntityScriptBase' if len(N) == 7 and ns.startswith('NScript::') else 'CScriptBase' if len(N) == 5 and ns.startswith('NScript::') else None
        if not need: r.no.append((p, 'F: base class %s is not in the row' % '/'.join(sorted(cs)))); return False
        return stub(r, p, d, need)
    if not root:
        if not bp:
            if foreign and not os.path.exists(f'{INC}/engine/{bc}.h'): r.no.append((p, 'F: base %s not in the row' % bc)); return False
        else:
            BN = names(bp)
            if not BN:
                if bp in ('CEntityScriptBase', 'CScriptBase'): pass
                r.no.append((p, 'F: no table address of base ' + bp)); return False
            wrong = [i for i in foreign if i < len(BN) and BN[i] != N[i]]
            if wrong: r.no.append((p, 'F: a class between %s and %s is missing in the row' % (bp, p))); return False
            if not fill(r, bp): r.no.append((p, 'F: base ' + bp + ' stays open')); return False
    ds = []; fw = set()
    for i, n in enumerate(N):
        if n and n.startswith('??_G'): continue
        if n == '__purecall':
            if not root: continue
            q = pure_name(p, i) if p != 'CEntityScriptBase' else {1: ('?Main@CEntityScriptBase@@UAEXXZ', p), 3: ('?GetParentScript@CEntityScriptBase@@UBEPAVCScriptBase@@XZ', p)}[i]
            if not q: r.no.append((p, 'F: pure slot %d has no name' % i)); return False
            x = decl(q[0], q[1], True)
        elif scope(n) != p: continue
        else: x = decl(n, p)
        if not x: r.no.append((p, 'F: cannot write the declaration of ' + n)); return False
        ds.append((i, x[0], x[1], q[0] if n == '__purecall' else n)); fw |= set(x[2])
    ds.sort(key=lambda x: x[0]); ov = collections.Counter(method(n) for _, _, _, n in ds)
    if max(ov.values() or [1]) > 1: r.no.append((p, 'F: overloads')); return False
    di = next((i for i, n in enumerate(N) if n and n.startswith('??_G')), None); cn = p.split('::')[-1]; lines = []
    need_dt = not dt and not helper and not (not root and 'nodt' in r.opt) and (root or ('??1%s@@UAE@XZ' % '@'.join(reversed(p.split('::')))) in ROWS1)
    if dt and di not in (0, None) and root: r.no.append((p, 'F: destructor not in slot 0')); return False
    if need_dt: lines.append('virtual ~%s();' % cn)
    for i, t, a, n in ds: lines.append((t if a == 'public' else f'{a}: {t} public:'))
    cut = sorted(ph + other)
    if dt and not re.match(r'(?:FABLE_\w+\s+)?virtual', dt[0][2]) and root: r.no.append((p, 'F: destructor not virtual')); return False
    at = cut[0][0] if cut and not (dt and root and cut[0][0] < dt[0][0]) else None
    if at is None: at = dt[0][1] if dt else None
    if at is None: at, _ = r.body_end(d)
    lab = re.findall(r'\b(public|private|protected)\s*:(?!:)', r.b[d['open']:at]); now = lab[-1] if lab else ('public' if d['key'] == 'struct' else 'private')
    txt = ('public: ' if now != 'public' else '') + '\n    '.join(lines) + (('\n' + now + ':') if now != 'public' else '')
    put = False
    for a, e, t in cut:
        r.edit(a, e, txt if a == at else ''); put |= a == at
    if not put: r.edit(at, at, '\n    ' + txt + '\n')
    r.fwds |= {x for x in fw if not re.search(r'\b%s\b' % re.escape(x[:-1].split()[1]), r.b[:d['start']])}
    r.done.add(('F', p)); r.log.append(('F fill', p, ' '.join(lines), 'public', -1, '')); return True
def stub(r, p, d, need):
    """op G: the scaffolding class of a destructor row stands alone; it gets its base from the shared header"""
    if need != 'CScriptBase': r.no.append((p, 'F: needs base %s' % need)); return False
    cn = p.split('::')[-1]; hs = [f for f in glob.glob(f'{INC}/engine/{cn}.h')]
    m = re.search(r'class %s\s*(?:FABLE_\w+\s*)?:\s*public\s+(CLevelScriptBase\s*<\s*[\w:]+\s*>|CLevelScriptNoMasterBase|CScriptBase)' % cn, open(hs[0], errors='replace').read()) if hs else None
    if not m: r.no.append((p, 'G: no shared header says the base')); return False
    b = m.group(1); bh = re.match(r'\w+', b).group(0); T = re.search(r'<\s*([\w:]+)', b)
    c = [x for x in re.finditer(r'(NScript::)?%s::%s\s*\(\s*CScriptDataBase\s*\*\s*(\w*)\s*,\s*CGameScriptInterfaceBase\s*&\s*(\w*)\s*\)\s*\{\s*\}' % (cn, cn), r.b)]
    if len(c) != 1: r.no.append((p, 'G: constructor of the scaffolding has another form')); return False
    r.edit(c[0].start(), c[0].end(), '%s%s::%s(CScriptDataBase* data, CGameScriptInterfaceBase& game) : %s { }' % (c[0].group(1) or '', cn, cn, (b + '(data, game)') if bh != 'CScriptBase' else 'CScriptBase()'))
    k = d['start'] + re.match(r'(?:class|struct)\s+\w+', r.b[d['start']:]).end(); r.edit(k, k, ' : public ' + b)
    N = names(p); l = [(SIG[method(n)], n) for n in N[1:] if n and scope(n) == p]
    dt = [(a, e) for a, e, t in cxx.members(r.b, d) if '~' in t.split('(')[0]]
    at = whole_line(r.s, dt[0][1]) if dt else r.body_end(d)[0]
    r.edit(at, at, ''.join('    %s\n' % x[0] for x in l))
    ns = r.b.rfind('namespace', 0, d['start']); ns = r.s.rfind('\n', 0, ns) + 1
    r.edit(ns, ns, '#define FABLE_RETAIL_NSCRIPT\n#include "engine/%s.h"\n' % bh + ('namespace NScript { class %s; }\n' % T.group(1).split('::')[-1] if T else ''))
    r.log.append(('G stub', p, 'public ' + b + '; ' + ' '.join(x[0] for x in l), 'public', -1, '')); r.done.add(('F', p)); return True
def whole_line(s, e):
    j = s.find('\n', e); return len(s) if j < 0 else j + 1
SIG = {'Main': 'virtual void Main();', 'Init': 'virtual void Init();', 'RegisterMain': 'virtual void RegisterMain();', 'OnPersist': 'virtual void OnPersist(CPersistContext&);'}
PURE = {}
def pure_name(p, i):
    if not PURE:
        import pdbintro as PI
        rec = PI.load(S + '/pdb/debug tlc/Ego_r.pdb'); C = PI.cls(rec); IDX = collections.defaultdict(list)
        for k in pdbn.SETS:
            for n in pdbn.SETS[k]:
                s = scope(n)
                if s: IDX[method(n)].append((s, n))
        PURE.update(rec=rec, C=C, IDX=IDX, PI=PI)
    if p not in PURE['C']: return None
    m = [n for off, n, _ in PURE['PI'].intro(PURE['rec'], PURE['C'][p]) if off == 4*i and n[0] != '_' and n[0] != '~']
    # a pure function has no name of its own in a PDB: the overrides of the same method agree on the signature, or it stays open
    ns = p.rsplit('::', 1)[0]
    sig = collections.Counter(); ex = {}
    for x in m:
        for s, n in PURE['IDX'].get(x, []):
            if s.rsplit('::', 1)[0] == ns and re.search(r'@@[EMU][AB]E', n): sig[re.search(r'@@[EMU]([AB]E.*)$', n).group(1)] += 1; ex[re.search(r'@@[EMU]([AB]E.*)$', n).group(1)] = (n, s)
    return ex[next(iter(sig))] if len(sig) == 1 else None
