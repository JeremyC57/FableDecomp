#!/usr/bin/env python3
"""fix_row.py ROW [...] [--out DIR]: gives the class models that stand in a row's own source the PDB's virtual functions, in slot order.
Per local class that the PDB knows as polymorphic: every virtual member is replaced by the complete list of decl.py (retail's names, access, signatures);
inline bodies and the declaration of a method the row itself defines are kept; placeholder calls (`p->v05()`) take the name of their slot; data members and
everything else stay byte for byte. Missing forward declarations go in front of the first class. A class whose local bases lack a base with virtual functions
is left alone and reported (needs the shared header). Opt-in macros for classes from shared headers: see EDITS.tsv.
Writes DIR/<row>.cpp and prints: row, classes changed, classes left with the reason. It never writes into the repository."""
import collections, os, re, sys, glob
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import decl, rowmodel as RM
W = os.environ['FABLE_ROOT']
NSP = ('', 'NParticleEngine::', 'NGameText::', 'C3DAnimationInfo::', 'CGraphicInfoFrame::', 'C3DMeshMaterial::', 'CSimpleMemoryPool::', 'CLocalDetailCacheMap::', 'NParticleEngine::CParticleEmitterInfo::')
ALIAS = {'CParticleUpdateParamCallback': 'NParticleEngine::CParticleUpdateParamCallback<unsigned long,unsigned long>'}
def pdbname(n):
    for q in [p + n for p in NSP] + [ALIAS.get(n, '-')]:
        if decl.V(q) and (decl.V(q).table(q) or any(decl.V(x) for x, o in decl.V(q).rec(q)[0])): return q
def trivial(q):
    """a base that adds no slot but the destructor's"""
    t = decl.V(q) and decl.V(q).table(q); return not t or (len(t) == 1 and t[0] and t[0][0] == '~')
def plain(q):
    """nothing to complete: no virtual function but the destructor in the class and its bases"""
    return trivial(q) and all(plain(x) for x, o in decl.V(q).rec(q)[0] if decl.V(x)) and not [o for o in decl.own(q) if o[3][0] != '~']
def roots(q):
    """the PDB bases with more than a destructor, by last name"""
    return [x.split('::')[-1].split('<')[0] for x, o in decl.V(q).rec(q)[0] if not plain(x)]
def lbases(c): return [re.sub(r'^((public|protected|private|virtual)\s+)+', '', x.strip()).split('::')[-1].split('<')[0].strip() for x in re.split(r',(?![^<]*>)', c.bases) if x.strip()]
def key(m): return '~' if m and m[0] == '~' else m
def size(q):
    import pdbdata
    v = decl.V(q) if q else None; return pdbdata.Pdb._class(v, v.full[q])[0] if v else -1
def dtorbase(q):
    """the first base of q when it only brings the virtual destructor (CBaseClass and the like), else None"""
    b = [x for x, o in decl.V(q).rec(q)[0] if o == 0] if q and decl.V(q) else []
    return b[0].split('::')[-1] if b and plain(b[0]) and (decl.V(b[0]) and decl.V(b[0]).table(b[0])) and size(b[0]) == 4 else None
INCSTUB = False                                              # a base with nothing but the destructor comes from its shared header
def stub(text, n, at):
    """position-safe definition of such a base, unless the row has it already"""
    if re.search(r'\b(class|struct)\s+%s\b[^;{]*\{' % n, RM.blank(text)[:at]) or re.search(r'#include\s+"engine/%s\.h"' % n, text[:at]): return ''
    if INCSTUB and os.path.exists(W + '/rebuild/include/engine/%s.h' % n) and RM.blank(text)[:at].count('{') == RM.blank(text)[:at].count('}'): return '#include "engine/%s.h"\n' % n
    return 'class %s {\npublic:\n    virtual ~%s() { }\n    %s() { }\n};\n' % (n, n, n)
def addbase(text):
    """puts a missing base with virtual functions between a local class and its present base, when that base adds no data (PDB sizes); returns text, {class: bases added}"""
    added = {}
    for _ in range(12):
        cs = RM.classes(text); names = {c.name.split('::')[-1]: c for c in cs}; hit = False
        for c in cs:
            n = c.name.split('::')[-1]; q = pdbname(n)
            if not q or plain(q) or n in added or ONLY and n not in ONLY: continue
            ms = RM.members(text, c); lb = lbases(c)
            if not any(re.match(r'[\w\s]*\bvirtual\b', m[2]) for m in ms) and not lb: continue
            rt = roots(q); have = [x for x in lb if pdbname(x) and not plain(pdbname(x))]
            if have == rt and not lb and dtorbase(q) and not (any(o[3][0] == '~' for o in decl.own(q)) and any(key(RM.method(m[2])) == '~' for m in ms if '(' in RM.blank(m[2]))):
                k = dtorbase(q); at = text.rfind('\n', 0, c.start) + 1
                text = text[:at] + stub(text, k, at) + text[at:c.open].rstrip() + ' : public ' + k + ' ' + text[c.open:]; added[n] = [k]; hit = True; break
            if have == rt or len(rt) != 1 or len(lb) > 1: continue
            chain = []; x = rt[0]; stop = have[0] if have else None
            while x and x != stop and x not in names: chain.append(x); r = roots(pdbname(x)) if pdbname(x) else []; x = r[0] if r else None
            if x != stop and not (x in names and names[x].start < c.start): continue
            under = x or (lb[0] if lb else None)
            if lb and not have and pdbname(lb[0]) is None: continue      # an unknown stand-in base: its data and constructor are the row's own
            want = size(pdbname(under)) if under and pdbname(under) else 4; grow = size(pdbname(chain[0])) - want if chain else 0; pad = None
            if chain and any(size(pdbname(k)) != want for k in chain):   # a base with data: only when the model starts with a filler that covers it
                data = [m for m in ms if '(' not in RM.blank(m[2]) and not re.match(r'(public|protected|private):|(friend|typedef|enum|class|struct|static)\b[^{]*;$', m[2])]
                pad = []; need = grow
                for m in data:
                    if need <= 0: break
                    x = re.match(r'((?:unsigned )?char\s+(\w+)\s*\[\s*)(0x[0-9a-fA-F]+|\d+)(\s*\]\s*;)$', m[2]); y = re.match(r'[\w ]*(?:\*\s*|\b(?:long|int|float|unsigned long|unsigned int)\s+)(\w+)\s*;$', m[2])
                    nm = x[2] if x else y and y[1]
                    if not nm or len(re.findall(r'\b%s\b' % nm, RM.blank(text))) > 1 and not nm.startswith('_'): break
                    if len(re.findall(r'(?<!char )\b%s\b(?!\s*\[\w+\];)' % nm, RM.blank(text))) > (0 if x else 1): break
                    k_ = int(x[3], 0) if x else 4; r_ = k_ - need; need -= k_
                    pad.append((m[0], m[1], x[1] + hex(r_) + x[4] if r_ > 0 and x else '')); 
                    if r_ > 0 and not x: need = 1; break
                if data and need > 0: continue
            if lb and re.search(r'\b%s\s*\(\s*[^)\s]' % re.escape(lb[0]), RM.blank(text)[c.open:]): continue   # base constructor with arguments
            L = ''
            if chain and not under and dtorbase(pdbname(chain[-1])):
                under = dtorbase(pdbname(chain[-1])); L = stub(text, under, text.rfind('\n', 0, c.start) + 1)
            top = len(chain)                                 # bases that a shared header defines completely come from there
            if HB:
                for j, k in enumerate(chain):
                    if pdbname(k) in hdrs() and k not in ALIAS: top = j; break
            if top < len(chain):
                pth, mac = hdrs()[pdbname(chain[top])]; L = ''
                if pth not in text:
                    ns = re.search(r'namespace\s+\w+\s*\{\s*$', RM.blank(text)[:c.start]); fc = min(x.start for x in RM.classes(text)); ix = text.rfind('\n', 0, ns.start() if ns else c.start) + 1
                    inc = ('#define %s\n' % mac if mac else '') + '#include "%s"\n' % pth
                    if ns: hd = (ix, inc)
                    else: L = inc; hd = None
                else: hd = None
                under = chain[top]; used.setdefault(under, 1)
            else: hd = None
            for k in reversed(chain[:top]):
                kb = roots(pdbname(k)); gap = size(pdbname(k)) - (size(pdbname(under.split('<')[0])) if under and pdbname(under.split('<')[0]) else 4)
                body = decl.text(pdbname(k)); body = [re.sub(r'(~\w+\(\));', r'\1 { }', y) for y in body]
                tp = k in ALIAS
                L += ('template<class TKey, class TParam> ' if tp else '') + 'class %s%s {\n%s\npublic:\n    %s() { }\n};\n' % (k, ' : public ' + under if under else '', '\n'.join(body), k)
                if gap: L = L[:-3] + 'protected:\n    unsigned char _body%s[0x%x];\n};\n' % (k, gap)
                under = k + ('<unsigned long,unsigned long>' if tp else '')
            at = text.rfind('\n', 0, c.start) + 1; head = text[c.start:c.open]; h = re.sub(r'\s*:(?!:).*$', '', head, flags=re.S).rstrip()
            for x, y, z in reversed(pad or []): text = text[:x] + z + text[y:]
            c = [x for x in RM.classes(text) if x.name == c.name and x.start == c.start][0]
            hc = chain[:top]
            text = text[:at] + L + text[at:c.start] + h + ' : public ' + rt[0] + ' ' + text[c.open:]
            if lb:                                           # `X() : OldBase()` of this class
                text = re.sub(r'(\b%s\s*\([^(){};]*\)\s*:\s*)%s(\s*\(\s*\))' % (re.escape(n), re.escape(lb[0])), lambda m: m[1] + rt[0] + m[2], text)
            added[n] = chain or [rt[0]]; hit = True
            if hd: text = text[:hd[0]] + hd[1] + text[hd[0]:]
            break
        if not hit: break
    return text, added
PH = re.compile(r'(?i)_?(v|vf|vfn|slot|virt|virtual|unk|unproven|pad|f|fn|m|vfunc|method|dummy|reserved)_?(slot|func|fn)?_?[0-9a-f]*(_\w*)?$')   # placeholder names
HD = None; HB = '--hb' in sys.argv; used = {}
def hdrs():
    """class -> (include path, macro) of the shared headers whose body under one macro has every virtual function and the right bases (tmp/HEADERS.tsv)"""
    global HD
    if HD is None:
        import csv; HD = {}
        for r in csv.DictReader(open(os.environ['S'] + '/research/C5/tmp/HEADERS.tsv'), delimiter='\t', quoting=csv.QUOTE_NONE):
            for b in r['bodies'].split(' || '):
                m = re.match(r'(?:defined\()?(always|FABLE_\w+)\)?(?: \|\| defined\(\w+\))* :', b); mis = re.search(r'missing (\S+)', b)
                if mis and mis[1] == '~' and not any(o[3][0] == '~' for o in decl.own(r['class'])): mis = None      # implicit destructor
                if not m and not mis and 'FLAT' not in b and ' :' in b and r['header'] != '-':    # only switches that must stay off: the default body
                    cnd = b.split(' :')[0]; pos = [x for x in re.findall(r'(!?)\s*(?:defined\()?(FABLE_\w+)', cnd) if not x[0]]
                    if not pos or cnd.startswith('!('): HD.setdefault(r['class'], (r['header'].replace('rebuild/include/', ''), ''))
                if m and not mis and 'FLAT' not in b and r['header'] != '-': HD.setdefault(r['class'], (r['header'].replace('rebuild/include/', ''), '' if m[1] == 'always' else m[1]))
        if HD.get('CBankFileAsync', ('', ''))[1] == 'FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS': HD['CBankFileAsync'] = (HD['CBankFileAsync'][0], 'FABLE_RETAIL_CBANKFILEASYNC_DATA')      # same body, without the texture helpers
        if 'CResourceBank' in HD: HD['CResourceBank'] = (HD['CResourceBank'][0], 'FABLE_RETAIL_CRESOURCELIST')          # its virtual destructor needs no switch
        if '--vt' in sys.argv:                               # the blocks of this folder in place of incomplete headers
            VT = {l.split('\t')[0]: l.rstrip('\n').split('\t')[1:] for l in open(os.environ['S'] + '/research/C5/blocks/MACROS.tsv')}
        else: VT = {}
        def mac(q):                                          # a class needs its bases' switches too
            L = [HD[q][1]] if q in HD and HD[q][1] else []
            for x, o in decl.V(q).rec(q)[0]: L = [y for y in mac(x) if y not in L] + L
            return L + (['FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER'] if q == 'CEngineInternalPrimitiveBase' else ['FABLE_RETAIL_CLOTH_RUN_ANIMATED_PASS33'] if q == 'CEngineSimulationBase' else [])
        HD = {q: (HD[q][0], '\n#define '.join(dict.fromkeys(mac(q)))) for q in HD}
        HD.update({q: (v[0], v[1].replace(' ', '\n#define ')) for q, v in VT.items()})
    return HD
def toheader(text, skip=(), ALL=False):
    """local models whose base with data is missing -> the shared header; returns text, [classes]"""
    out = []
    for _ in range(8):
        hit = False
        for c in RM.classes(text):
            n = c.name.split('::')[-1]; q = pdbname(n)
            if not q or plain(q) or n in out or n in skip or '::' in q and not q.startswith('NParticle') or q not in hdrs(): continue
            have = [x for x in lbases(c) if pdbname(x) and not plain(pdbname(x))]
            if have == roots(q) and '--all' not in sys.argv and not ALL: continue
            b = RM.blank(text); e = b.find(';', c.close) + 1; p, m = hdrs()[q]; ns = re.search(r'namespace\s+\w+\s*\{\s*$', b[:c.start])
            at = ns.start() if ns else text.rfind('\n', 0, c.start) + 1
            text = text[:c.start] + text[e:]; text = text[:at] + ('#define %s\n' % m if m and m not in text else '') + '#include "%s"\n' % p + text[at:]; out.append(n); hit = True; break
        if not hit: break
    return text, out
SPECIAL = {'CEngineInternalRepeatedStaticMeshNative': 'CEngineInternalPrimitiveRepeatedStaticMesh', 'CEngineInternalRepeatedZSpriteNative': 'CEngineInternalPrimitiveRepeatedZSprite'}
def standins(text):
    """class names such as X_Retail / XNativeView -> the PDB name X, when the row does not use X for another model; returns text, {old: new}, {old: why not}"""
    done, no = {}, {}
    for c in RM.classes(text):
        n = c.name; m = re.match(r'(\w+?)(_Retail|Retail|NativeView|ConstructorView|Native)$', n); x = SPECIAL.get(n) or m and m[1]
        if not x or not pdbname(x) or n in done: continue
        b = RM.blank(text)
        if re.search(r'\b%s\b' % x, b) or re.search(r'#\s*include\s+"engine/%s\.h"' % x, text): no[n] = '%s is also in the row (its shared header or another model)' % x; continue
        text = re.sub(r'\b%s\b' % n, x, text); done[n] = x
    return text, done, no
ONLY = set()                                                 # when set: only these classes are completed
def fix(text, nodtor=False, header=False):
    text, fix.ren, fix.noren = standins(text)
    text, added = addbase(text); fix.added = added; fix.hdr = []
    if header: text, fix.hdr = toheader(text)
    done, left, ren = [], [], {}; b = RM.blank(text); cs = RM.classes(text); need = {}; edits = []
    code_defs = set(re.findall(r'\b(\w+)::(~?\w+)\s*\([^;{}]*\)\s*(?:const\s*)?(?::[^;{}]*)?\{', b))
    for c in cs:
        n = c.name.split('::')[-1]; q = pdbname(n)
        if not q or plain(q) or n in {k for v in added.values() for k in v} or ONLY and n not in ONLY: continue
        ms = RM.members(text, c); vs = [m for m in ms if re.match(r'[\w\s]*\bvirtual\b[^=;{]*\(', m[2])]; lb = lbases(c)
        if not vs and not lb: left.append((n, 'flat model without virtual functions')); continue
        rt = [r for r in roots(q)]
        if [x for x in lb if pdbname(x) and not plain(pdbname(x))] != rt: left.append((n, 'base %s is not in the model (it has %s)' % (','.join(rt) or '-', c.bases or 'none'))); continue
        if any(x in [y for y, z in left] for x in lb): left.append((n, 'base %s is a model without virtual functions' % ','.join(lb))); continue
        own = decl.own(q); tab = decl.V(q).table(q) or []; pn = [key(o[3]) for o in own]
        basetab = []
        for x, o in decl.V(q).rec(q)[0]:
            if o == 0: basetab = basetab or decl.V(x).table(x) or []
        # slot of every local virtual, as VC7.1 would number them -> the PDB's method there
        plainm = []; nslot = len(basetab); bn = [x and x[0] for x in basetab]; keep = {}; seen = collections.Counter()
        if basetab == [] and False: pass
        for m in vs:
            nm = key(RM.method(m[2])); hasbody = '{' in RM.blank(m[2])
            if nm in pn or nm in bn:
                if nm not in bn: nslot += 1
                if hasbody or (n, RM.method(m[2])) in code_defs: keep.setdefault(nm, []).append(m[2])
            else:
                k = nslot; nslot += 1
                if not PH.match(nm): plainm.append(m[2]); continue      # a real name that is not virtual in retail
                if k < len(tab) and tab[k]: ren[RM.method(m[2])] = tab[k][0]
        acc = 'private' if c.key == 'class' else 'public'; first = None; cur = acc
        for m in ms:
            if re.match(r'(public|protected|private):$', m[2].replace(' ', '')): cur = m[2].rstrip(':').strip()
            nm = key(RM.method(m[2])) if '(' in RM.blank(m[2]) else None
            isv = m in vs or bool(re.match(r'[\w\s]*\bvirtual\b', m[2])) or (nm in pn and not re.match(r'(static|friend|typedef|class|struct|enum|explicit)\b', m[2]) and not re.search(r'\boperator\b', m[2]) and RM.method(m[2]) is not None and m[2].split('(')[0].split()[-1:] != [n])
            if isv:
                if m not in vs and nm != '~' and nm in pn and ('{' in RM.blank(m[2]) or (n, nm) in code_defs): keep.setdefault(nm, []).append('virtual ' + m[2])
                if m not in vs and nm == '~' and ('{' in RM.blank(m[2]) or (n, '~' + n) in code_defs): keep.setdefault(nm, []).append('virtual ' + m[2])
                if nm == '~' and '~' not in pn: continue
                if first is None: first = (m[0], cur)
                e = m[1]; tail = re.match(r'[ \t]*//[^\n]*', text[e:])
                if tail: e += tail.end()
                edits.append((m[0], e, ''))
        if first is None:                                    # bases only: the list goes in front
            first = (c.open + 1, acc)
        L = []; a = first[1]
        if plainm:
            L += [acc2 for acc2 in (['public:'] if a != 'public' else [])] + ['    ' + re.sub(r'\bvirtual\s+', '', x) for x in plainm]; a = 'public'
        for k, ac, txt, nm, new in own:
            nk = key(nm)
            if nk == '~' and nodtor and not any(key(RM.method(m[2])) == '~' for m in ms if '(' in RM.blank(m[2])): continue
            if keep.get(nk) and sum(1 for x in own if key(x[3]) == nk) == 1: txt = keep[nk][0]
            elif keep.get(nk):
                same = [x for x in keep[nk] if bool(re.search(r'\)\s*const', RM.blank(x))) == bool(re.search(r'\)\s*const', txt)) and x.count(',') == txt.count(',')]
                if same: txt = same[0]
            if ac != a: L.append(ac + ':'); a = ac
            L.append('    ' + txt.strip())
        if a != first[1]: L.append(first[1] + ':')
        inner = [x.split('::')[-1] for x in decl.deps([q]) if x.startswith(q + '::') and not re.search(r'\b(class|struct|enum)\s+%s\b' % x.split('::')[-1], b[c.open:c.close])]
        if inner: L = ['public:'] + ['    class %s;' % x for x in inner] + [first[1] + ':'] + L
        edits.append((first[0], first[0], '\n' + '\n'.join(L) + '\n')); done.append(n); need.update(decl.deps([q] + [pdbname(k) for k in added.get(n, [])]))
    out = text
    for s, e, r in sorted(edits, key=lambda x: (-x[0], -x[1])): out = out[:s] + r + out[e:]
    for o, nw in ren.items():
        if nw != '~': out = re.sub(r'(->|\.|\b\w+::)%s(\s*\()' % re.escape(o), lambda m: m[1] + nw + m[2], out)
    if done:
        need = {k: v for k, v in need.items()}; f, nested = decl.forward(need); b2 = RM.blank(out); L = []
        first = min((c.start for c in RM.classes(out)), default=0)
        ns = re.compile(r'^[ \t]*(template\s*<[^\n]*>\s*$|namespace\b[^\n]*\{[ \t]*$)', re.M)
        at = first; prev = out.rfind('\n', 0, at) + 1; at = prev
        while True:                                          # not between `template<..>` / `namespace x {` and the class
            q = out.rfind('\n', 0, max(at - 1, 0)) + 1; l = b2[q:at]
            if at and re.match(r'\s*(template\s*<.*>\s*$|namespace\b.*\{\s*$|#\s*pragma pack|#\s*if)', l): at = q
            else: break
        st = []                                              # not inside a namespace that is open there
        for i, ch in enumerate(b2[:at]):
            if ch == '{': st.append(i)
            elif ch == '}' and st: st.pop()
        if st: at = out.rfind('\n', 0, st[0]) + 1
        for l in f:
            m = re.match(r'(class|struct|enum|union) (\w+);$', l)
            if m:
                d = re.search(r'\b(class|struct|enum|union)\s+%s\b' % m[2], b2)
                if d: l = '%s %s;' % (d[1], m[2]) if d.start() > at else None
                elif re.search(r'\btypedef\b[^;]*\b%s\s*;' % m[2], b2): l = None
            elif l.startswith('template'):
                m = re.search(r'(class|struct) (\w+);', l); d = re.search(r'template\s*<([^>]*)>\s*(class|struct)\s+%s\b' % m[2], b2)
                if d and d.start() < at: l = None
            if l: L.append(l)
        for x, k in nested:
            q = x.split('::')
            if q[0].startswith('N') and len(q) == 2 and re.match(r'N[A-Z]', q[0]): L.append('namespace %s { %s %s; }' % (q[0], k, q[1]))
        if L: out = out[:at] + '// Types that the virtual functions below name (declarations only)\n' + '\n'.join(L) + '\n' + out[at:]
    return out, done, left, ren
if __name__ == '__main__':
    A = [x for x in sys.argv[1:] if re.match('^[0-9a-f]{8}$', x)]; O = sys.argv[sys.argv.index('--out') + 1] if '--out' in sys.argv else os.environ['S'] + '/research/C5/tmp/new'
    os.makedirs(O, exist_ok=True)
    for a in A:
        f = glob.glob(f'{W}/rebuild/src/compiled/{a[:2]}/{a[2:4]}/*_{a}.cpp')[0]; t = open(f, encoding='utf-8', errors='replace', newline='').read().replace('\r\n', '\n')
        o, d, l, r = fix(t, '--nodtor' in sys.argv, '--header' in sys.argv); o = re.sub(r'\n([ \t]*\n)+(?=[ \t]*(\n|virtual|public:|protected:|private:))', '\n', o) if d or fix.hdr else o; open(f'{O}/{a}.cpp', 'w').write(o); print(a, 'changed:', ' '.join(d) or '-', '| bases added:', fix.added or '-', '| renamed:', fix.ren or '-', fix.noren or '', '| from headers:', ' '.join(fix.hdr) or '-', '| left:', '; '.join('%s: %s' % x for x in l) or '-', '| calls:', r or '-')
