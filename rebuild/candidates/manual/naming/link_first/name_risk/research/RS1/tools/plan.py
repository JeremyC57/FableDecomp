"""plan.py: makes the source edits row by row (copies in out/, never the tree) and logs every edit with the slots it is for.
  A insert    an override that the row's class model lacks: declared at the end of the class body, with the PDB's access
  B extra     a stand-in `virtual void v00();` behind the base's last slot: removed
  C reslot    a local model of CScriptThing / CScriptGameResourceObjectScriptedThingBase: placeholders replaced by the shared slot list; declarations the
              row needs with a body, and named ones with the right signature, stay in their slot
  D predicate local NScript::CPredicateBase and the predicates: operator() and Clone in slots 0 and 1
  E level     entity or level script whose base is a stub with one `v00`: the base's real virtual functions
Prints what it cannot do; clang (check.py) and cl decide whether an edit is right, not this script."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from vt import *; import json, cxx, slots, pre as PRE
want = json.load(open(ME + '/work/want.json')); C = rd(S + '/lanes/LK2/out4/vft/vft_copies.tsv')
ACC = {'E': 'private', 'A': 'private', 'I': 'protected', 'M': 'protected', 'Q': 'public', 'U': 'public'}
SIG = {'Main': 'virtual void Main();', 'Init': 'virtual void Init();', 'RegisterMain': 'virtual void RegisterMain();', 'OnPersist': 'virtual void OnPersist(CPersistContext&);',
       'OnPredicateFail': 'virtual void OnPredicateFail();', 'OnInterrupted': 'virtual void OnInterrupted();', 'GetParentScript': 'virtual CScriptBase* GetParentScript() const;'}
def acc(n):
    m = re.search(r'@@([A-Z])[A-E]', n[1:]); return ACC.get(m.group(1), 'public') if m else 'public'
class Row:
    def __init__(s, o):
        s.opt = OPT; s.o = o; s.s = open(src(o), encoding='utf-8', errors='surrogateescape', newline='').read(); s.s = re.sub(r'\bCVtable_012c3224\b', 'CEntityScriptBase', s.s) if re.search(r'\bclass CVtable_012c3224\b|\bstruct CVtable_012c3224\b', s.s) and not re.search(r'(class|struct) CEntityScriptBase\b', s.s) else s.s; s.s, s.pl = PRE.pre(o, s.s); s.b = cxx.blank(s.s); s.L = cxx.classes(s.b); s.E = []; s.log = list(s.pl); s.no = []; s.done = set(); s.fwds = set()
        s.nl = '\r\n' if '\r\n' in s.s else '\n'
    def body_end(s, d): return body_end(s, d)
    def cls(s, path):
        h = [d for d in s.L if d['path'] == path] or [d for d in s.L if path and d['path'].endswith('::' + path)]
        return h[0] if len(h) == 1 else None
    def edit(s, a, b, t): s.E.append((a, b, t.replace('\n', s.nl)))
    def text(s):
        out = s.s; last = None
        for a, b, t in sorted(s.E, key=lambda e: (e[0], e[1]), reverse=True):
            assert last is None or b <= last, (s.o, 'edits overlap'); out = out[:a] + t + out[b:]; last = a
        return out
def body_end(r, d):
    """where a line is put before the closing brace"""
    k = d['close']
    j = r.s.rfind('\n', 0, k)
    return (j + 1, '') if not r.s[j+1:k].strip() else (k, '\n')
def insert(r, path, decls):
    """decls: [(text, access, slot, right name)] into the class at path"""
    d = r.cls(path)
    if not d: r.no.append((path, 'class body not found once')); return False
    by = collections.defaultdict(list)
    for t, a, i, n in decls: by[a].append((t, i, n))
    at, pre = body_end(r, d); ind = re.match(r'[ \t]*', r.s[r.s.rfind('\n', 0, d['close']) + 1:]).group(0) if not pre else '    '
    mem = [re.sub(r'\s+', ' ', m[2]) for m in cxx.members(r.b, d)]
    for t, a, i, n in decls:
        nm = method(n)
        if any(re.search(r'(?<![~\w])%s\s*\(' % re.escape(nm), x.split('{')[0]) for x in mem if nm[0] != '?'): r.no.append((path, 'already declares ' + nm)); return False
    txt = pre
    for a in ('private', 'protected', 'public'):
        if by[a]: txt += ind + a + ':\n' + ''.join(ind + '    ' + t + '\n' for t, i, n in by[a])
    r.edit(at, at, txt)
    for t, a, i, n in decls: r.log.append(('A insert', path, t, a, i, n))
    return True
def whole(r, a, e):
    """a declaration with the comment lines right above it and the comment behind it"""
    s = r.s; j = s.find('\n', e); j = len(s) if j < 0 else j; tail_ = s[e:j]
    if re.match(r'[ \t]*//', tail_): e = j
    k = s.rfind('\n', 0, a) + 1
    if not s[k:a].strip():
        while k > 0:
            p = s.rfind('\n', 0, k - 1) + 1
            if s[p:k].strip().startswith('//') and p < k: k = p
            else: break
        a = k
    return a, e
OPT = set()                                                       # variants of an edit; prove.py picks the one that equals retail
DUMMY = re.compile(r'^(?:[a-z_]{1,2}\d+(?:_\d+)?|_?slot_?\d+|Virtual_?Slot\w*|UnknownSlot\w*|Slot\d+|vfunc_?\w*|Unused\w*|V\d+|Reserved\w*|Pad\w*)$')
def reslot(r, K):
    d = r.cls(K)
    if not d: r.no.append((K, 'local model not found once')); return False
    H = slots.header_slots(K); order = slots.ORDER[K]; name2 = collections.defaultdict(list)
    for i, (t, a) in H.items(): name2[re.search(r'(\w+)\s*\(', t).group(1)].append(i)
    keep = {}; cut = []; macros = [m for m in re.finditer(r'\bVPAD\w*\s*\([^()]*\)', r.b[d['open']:d['close']])]
    mem = cxx.members(r.b, d); first = None
    sigof = lambda x: re.sub(r'\s+|\bclass\b|\bstruct\b|\benum\b', '', re.sub(r'(?<=[\w&*>])\s+\w+(?=\s*[,)])', '', re.sub(r'\bFABLE_\w+\b|\binline\b|\b__\w+inline\b', '', x.split('{')[0].split('=')[0]))).rstrip(';')
    for a, e, t in mem:
        t0 = re.sub(r'^(?:\s*VPAD\w*\s*\([^()]*\))+\s*', '', t); a += len(t) - len(t0); t = t0
        if 'virtual' not in t.split('(')[0]:
            m = re.match(r'[\w:&*<> \t]*?(\w+)\s*\([^{}]*\)\s*(?:const)?\s*;$', t)
            if m and any(sigof('virtual ' + t) == sigof(H[i][0]) for i in name2.get(m.group(1), [])): cut.append(whole(r, a, e)); r.log.append(('C nonvirtual', K, t, '', -1, 'was declared without virtual'))
            continue
        m = re.search(r'(~?\w+)\s*\(', t.replace('virtual', '       ', 1))
        if not m or m.group(1).startswith('~'): continue
        nm = m.group(1); first = a if first is None else min(first, a); hit = None
        for i in name2.get(nm, []):
            if sigof(t).replace('=0', '') == sigof(H[i][0]): hit = i
        if hit and '{' in t: a2, e2 = whole(r, a, e); keep[hit] = r.s[a2:e2].rstrip(); cut.append((a2, e2)); first = min(first, a2)
        elif hit: cut.append(whole(r, a, e)); first = min(first, cut[-1][0])
        else:
            if '{' in t and not DUMMY.match(nm): r.no.append((K, f'body of {nm} with another signature')); return False
            others = r.b[:a] + ' ' * (e - a) + r.b[e:]
            u = [x for x in re.finditer(r'(?:->|\.)\s*%s\s*\(' % re.escape(nm), others)]
            if u: r.no.append((K, f'{nm} is called in the row and is no name of the class')); return False
            if name2.get(nm) and re.search(r'(?:->|\.)\s*%s\s*\(' % re.escape(nm), others): r.no.append((K, f'{nm} is called with another signature')); return False
            cut.append((a, e))
    for m in macros: cut.append((d['open'] + m.start(), d['open'] + m.end())); first = min(first or 1 << 30, d['open'] + m.start())
    pb = first is None
    over = [a for a, e, t in mem if 'virtual' not in t.split('(')[0] and re.search(r'(\w+)\s*\(', t) and re.search(r'(\w+)\s*\(', t).group(1) in name2 and not any(x <= a < y for x, y in cut)]
    if over and (pb or min(over) < first) and not keep:            # VC7.1 puts overloads of one name together at the first of them: the list comes before the row's helper of the same name
        m = re.compile(r'\s*public\s*:').match(r.b, d['open'] + 1); first = m.end() if m else d['open'] + 1; pb = False
    if pb: first, pre = body_end(r, d)
    # access at that place
    lab = re.findall(r'\b(public|private|protected)\s*:(?!:)', r.b[d['open']:first]); now = lab[-1] if lab else ('public' if d['key'] == 'struct' else 'private')
    out = [('\n' if r.s[max(0, first-1)] != '\n' else '') + 'public:'] if now != 'public' or pb else ([''] if r.s[max(0, first - 1)] != '\n' else [])
    run = []
    def flush():
        if run:
            out.append('#define FABLE_SLOT_FIRST %d' % min(run)); out.append('#define FABLE_SLOT_LAST %d' % max(run)); out.append('#include "engine/%sSlots.h"' % K); run.clear()
    for i in order:
        if i in keep: flush(); out.append(keep[i].lstrip('\r\n'))
        else:
            if run and abs(i - run[-1]) > 1 and not {i, run[-1]} <= {12, 13, 14, 15}: flush()
            run.append(i)
    flush()
    if now != 'public': out.append(now + ':')
    merged = []
    for a, e in sorted(cut):
        k = r.s.rfind('\n', 0, a) + 1; j = r.s.find('\n', e)
        if a != first and not r.s[k:a].strip() and j >= 0 and not r.s[e:j].strip(): a, e = k, j + 1      # a line that held nothing else goes as a whole
        if merged and (a <= merged[-1][1] or not r.s[merged[-1][1]:a].strip()): merged[-1][1] = max(e, merged[-1][1])
        else: merged.append([a, e])
    txt = '\n'.join(out) + '\n'
    done = False
    for a, e in merged:
        if a == first and not done: r.edit(a, e, txt); done = True
        else: r.edit(a, e, '')
    if not done: r.edit(first, first, txt)
    fw = r.s.rfind('\n', 0, d['start']) + 1
    while True:                                                   # in front of the comments of the class
        p = r.s.rfind('\n', 0, fw - 1) + 1 if fw else 0
        if fw and r.s[p:fw].strip().startswith('//'): fw = p
        else: break
    r.fwd = min(getattr(r, 'fwd', 1 << 30), fw)
    r.log.append(('C reslot', K, 'engine/%sSlots.h' % K, 'public', -1, '%d slots kept from the row' % len(keep))); return True
def predicate(r):
    ok = True
    for d in [x for x in r.L if x['name'] == 'CPredicateBase' or 'CPredicateBase' in x['bases'] or x['name'] in ('CIsThingAlive', 'CIsThingConscious')]:
        base = d['name'] == 'CPredicateBase'
        if base:
            on = '#define FABLE_RETAIL_NSCRIPT' in r.s[:d['start']]; t = ('' if 'novt0' in OPT else '#define FABLE_RETAIL_CPREDICATEBASE_NOVTABLE\n') + ('' if on else '#define FABLE_RETAIL_NSCRIPT\n') + '#include "engine/CPredicateBase.h"\n' + ('' if on else '#undef FABLE_RETAIL_NSCRIPT\n')
            m0 = re.compile(r'namespace\s+NScript\s*\{\s*$').search(r.b, 0, d['start']); m1 = re.compile(r'\s*;[ \t]*').match(r.b, d['close'] + 1); m2 = re.compile(r'\s*\}').match(r.b, m1.end()) if m1 else None
            if [m for m in cxx.members(r.b, d) if '(' in m[2] and 'virtual' not in m[2] or '{' in m[2] and '~' not in m[2]]: r.no.append((d['path'], 'more than virtual functions in the local base')); return False
            if not (m0 and m1): r.no.append((d['path'], 'local base not alone at the head of a namespace block')); return False
            if m2: r.edit(m0.start(), m2.end(), t.rstrip())
            else: r.edit(m0.start(), m0.start(), t); r.edit(d['start'], whole(r, d['start'], m1.end())[1], '')
            r.log.append(('D predicate', d['path'], 'shared header engine/CPredicateBase.h', 'public', 0, '')); continue
        mem = cxx.members(r.b, d); ph = []; have = set()
        for a, e, t in mem:
            if 'virtual' not in t.split('(')[0]: continue
            if '~' in t.split('(')[0]: dt = a; continue
            m = re.search(r'(operator\s*\(\s*\)|\w+)\s*\(', t.replace('virtual', '       ', 1)); nm = re.sub(r'\s', '', m.group(1))
            if '{' in t: r.no.append((d['path'], 'body of ' + nm)); return False
            others = r.b[:a] + ' ' * (e - a) + r.b[e:]
            if nm != 'operator()' and nm != 'Clone' and re.search(r'(?:->|\.)\s*%s\s*\(' % nm, others): r.no.append((d['path'], nm + ' is called')); return False
            ph.append(whole(r, a, e)[1:] and (a, e))
        d2 = ['virtual bool operator()() const%s;' % (''), 'virtual CPredicateBase* Clone() const%s;' % ('')]
        dt = [a for a, e, t in mem if 'virtual' in t.split('(')[0] and '~' in t.split('(')[0]]
        at = min([a for a, e in ph] + dt) if ph or dt else None
        if at is None: at, pre = body_end(r, d)
        lab = re.findall(r'\b(public|private|protected)\s*:(?!:)', r.b[d['open']:at]); now = lab[-1] if lab else ('public' if d['key'] == 'struct' else 'private')
        txt = ('public:\n    ' if now != 'public' else '') + '\n    '.join(d2) + '\n    '
        for k, (a, e) in enumerate(sorted(ph)): r.edit(a, e, txt.rstrip() if a == at else '')
        if at not in [a for a, e in ph]: r.edit(at, at, txt)
        r.log.append(('D predicate', d['path'], ' '.join(d2), 'public', 0, ''))
        if not re.search(r'\bCPredicateBase\b', r.b[:d['start']] + d['bases']): r.edit(d['start'], d['start'], 'class CPredicateBase;\n')
    return ok
def plan(o, bad):
    """bad: [(table, retail address, got slots)] of this object"""
    r = Row(o); ins = collections.defaultdict(list); K = set(); pred = False; F = []; import fill
    for t, ra, got in bad:
        w = want[t].get(ra) or next(iter(want[t].values())); fm = w['fam']; sl = w['slots']; p = scope('?x@' + t[4:]); used = set()
        if fm != None and len(got) < len(sl) or fm is None and p and p not in slots.ORDER and len(got) < len(sl) and 'CPredicate' not in p and 'CIsThing' not in p: F.append(p); continue
        for i, g in enumerate(got):
            rn = (sl[i][2] or sl[i][1]) if i < len(sl) else None
            if g and rn and norm(g) == norm(rn): continue
            if rn is None:
                nm = method(g); d = r.cls(p); h = [m for m in cxx.members(r.b, d) if re.match(r'virtual void %s\s*\(\s*\)\s*;$' % nm, re.sub(r'[ \t]+', ' ', m[2]))] if d else []
                if len(h) == 1 and not re.search(r'(?:->|\.|::)\s*%s\s*\(' % nm, r.b):
                    r.edit(*whole(r, h[0][0], h[0][1])[0:0] or (h[0][0], whole(r, h[0][0], h[0][1])[1]), ''); r.log.append(('B extra', p, 'virtual void %s();' % nm, '', i, ''))
                else: r.no.append((p, 'extra slot %d %s' % (i, nm)))
                continue
            kg = scope(g) if g != '__purecall' else None
            if g != '__purecall' and kg in slots.ORDER: K.add(kg); continue
            if kg and kg.split('::')[-1] in ('CPredicateBase', 'CIsThingAlive', 'CIsThingConscious') or 'CPredicate_And' in t: pred = True; continue
            if scope(rn) == p and (g == '__purecall' or method(g) == method(rn) and tail(g) == tail(rn)) and kg != p:
                m = method(rn)
                if m in SIG: ins[p].append((SIG[m], acc(rn), i, rn)); continue
            r.no.append((p, f'slot {i}: {g[:70]} -> {rn[:70]}'))
        if len(got) < len(sl):
            if p in slots.ORDER: K.add(p)
            elif p and p.split('::')[-1] in ('CPredicateBase', 'CIsThingAlive', 'CIsThingConscious'): pred = True
            elif p: F.append(p)
            else: r.no.append((p, 'table too short: %d of %d' % (len(got), len(sl))))
    for k in sorted(K): reslot(r, k)
    if pred and 'noD' not in OPT: predicate(r)
    for p, l in ins.items(): insert(r, p, l)
    for p in dict.fromkeys(F if 'noF' not in OPT else ()):
        k = len(r.E), len(r.log), set(r.done), set(r.fwds)
        if not fill.fill(r, p): del r.E[k[0]:]; del r.log[k[1]:]; r.done = k[2]; r.fwds = k[3]
    for d in r.L if 'noF' not in OPT else ():                      # classes of the row below a base that now has pure functions
        b = re.sub(r'\b(public|private|protected|virtual)\b', '', d['bases']).strip().split('::')[-1]
        if any(x[0] == 'F fill' and x[1].split('::')[-1] == b and '= 0' in x[2] for x in r.log) and ('F', d['path']) not in r.done and fill.names(d['path']):
            k = len(r.E), len(r.log), set(r.done), set(r.fwds)
            if not fill.fill(r, d['path']): del r.E[k[0]:]; del r.log[k[1]:]; r.done = k[2]; r.fwds = k[3]
    if r.fwds:
        at = min(d['start'] for d in r.L); m = re.search(r'\bnamespace\b[^;{}]*\{', r.b); at = min(at, m.start()) if m else at; at = r.s.rfind('\n', 0, at) + 1
        r.edit(at, at, '\n'.join(sorted(r.fwds)) + '\n')
    if hasattr(r, 'fwd'):
        for m in re.finditer(r'^[ \t]*typedef\s+(?:long|int|unsigned long)\s+(EAIStateGroupType|EScriptAIPriority|EHeroAbility|EScriptEntityMoveType|ETextGroupSelectionMethod)\s*;', r.b, re.M):
            r.edit(m.start(), m.end(), 'enum %s;' % m.group(1)); r.log.append(('C typedef', m.group(1), 'the enum itself instead of a typedef', '', -1, ''))
        if any(x[0] == 'C typedef' and x[1] == 'EScriptAIPriority' for x in r.log):
            for m in re.finditer(r'StartScriptingEntity\s*\([^;{}]*?,\s*(\d+)\s*\)', r.b): r.edit(m.start(1), m.end(1), '(EScriptAIPriority)' + m.group(1))
        if any(x[0] == 'C typedef' and x[1] == 'ETextGroupSelectionMethod' for x in r.log):
            for m in re.finditer(r'\bSpeak\s*\([^;{}]*?,\s*(\d+)\s*,\s*(?:true|false)\b', r.b): r.edit(m.start(1), m.end(1), '(ETextGroupSelectionMethod)' + m.group(1))
        if any(x[0] == 'C typedef' and x[1] == 'EScriptEntityMoveType' for x in r.log):
            for m in re.finditer(r'\bMoveTo\w+\s*\([^;{}]*?,\s*(\d+)\s*,\s*(?:true|false)\b', r.b): r.edit(m.start(1), m.end(1), '(EScriptEntityMoveType)' + m.group(1))
        for d in r.L:                                              # a CBaseClass whose one virtual function stands for the destructor
            if d['name'] == 'CBaseClass' and 'nobase' not in OPT:
                h = [x for x in cxx.members(r.b, d) if re.match(r'virtual\s+void\s+\w+\s*\(\s*\)\s*;$', x[2])]; v = [x for x in cxx.members(r.b, d) if 'virtual' in x[2] or '~' in x[2]]
                if len(h) == 1 == len(v): r.edit(h[0][0], h[0][1], 'virtual ~CBaseClass();'); r.log.append(('C base destructor', 'CBaseClass', 'virtual ~CBaseClass(); for ' + h[0][2], 'public', 0, ''))
        r.edit(r.fwd, r.fwd, '#include "engine/fable_slot_types.h"\n')
    return r
def bads():
    out = collections.defaultdict(list)
    for c in C:
        if c['table'] in want and c['verdict'] != 'right': out[c['object']].append((c['table'], c['retail'].split()[0] if c['retail'] else '', tables(c['object'])[c['table']]))
    return out
if __name__ == '__main__':
    import pickle; B = bads(); pickle.dump(dict(B), open(ME + '/work/bads.pkl', 'wb')); n = collections.Counter(); os.makedirs(ME + '/out', exist_ok=True); res = {}
    for o in sorted(B):
        try: r = plan(o, B[o])
        except AssertionError as e: print('ASSERT', e); n['assert'] += 1; continue
        res[o] = (r.log, r.no); n['planned' if (r.E or r.pl) and not r.no else 'part' if r.E or r.pl else 'nothing'] += 1
        if r.E or r.pl: open(f'{ME}/out/{o}.cpp', 'w', encoding='utf-8', errors='surrogateescape', newline='').write(r.text())
    pickle.dump(res, open(ME + '/work/plan.pkl', 'wb')); print(n); print(collections.Counter(x[0] for l, no in res.values() for x in l))
    w = collections.Counter(re.sub(r'\d+', 'N', x[1])[:60] for l, no in res.values() for x in no); [print(v, k) for k, v in w.most_common(45)]
