#!/usr/bin/env python3
"""readaid.py STAGE_DIR [BASE_TREE]
Shows the source difference of a kit with each different change once. Read-only; writes to stdout only.
Rule of the tool: a line is grouped only when it is EQUAL to a line shown in full (or is a proven one-to-one name swap,
an include, a switch, a comment); likeness never groups. Every changed line is printed or counted once: line ACCOUNT.
Exit 0 = account right, 1 = STOP."""
import os, re, subprocess, sys
from collections import defaultdict, Counter
from difflib import SequenceMatcher

KEYWORDS = set("""asm auto bool break case catch char class const const_cast continue default delete do double dynamic_cast else enum
explicit extern false float for friend goto if inline int long mutable namespace new operator private protected public register
reinterpret_cast return short signed sizeof static static_cast struct switch template this throw true try typedef typeid typename
union unsigned using virtual void volatile while NULL""".split())
TOK = re.compile(r'''//|/\*|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|0[xX][0-9a-fA-F]+\w*|\.?\d(?:[eE][+-]|[\w.])*|[A-Za-z_$][\w$]*|<<=|>>=|\.\.\.|->\*|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|::|\#\#|\s+|.''', re.S)
IDENT = re.compile(r'[A-Za-z_$][\w$]*\Z')
DANGER = re.compile(r'\b(volatile|__asm|_asm|asm|__emit|_emit|__emit__|naked|reinterpret_cast|const_cast|__forceinline|noinline|__declspec|FABLE_FORCEINLINE|FABLE_NOINLINE|\w*FORCEINLINE\w*|\w*NOINLINE\w*|goto|__try|__except|_ReturnAddress|_AddressOfReturnAddress|_heapwalk)\b')
CHECKWORD = re.compile(r'\b(?:check|expect|assert|require|verify|fail)\w*\s*\(', re.I)
FLAGCOMMENT = re.compile(r'(?:\bFlags\s*:|(?:^|\s)/(?:O[12dxsty]|G[A-Zyz]|d2|EH|arch|Z[a-z]|fp|Ob)\w*\b)')
HOLDS = re.compile(r'0x[0-9A-Fa-f]{5,8}\b|\b00[0-9A-Fa-f]{6}\b|\b\d+(?:\s*\([^)]*\))?[ -]bytes?\b|\w::~?\w|[?@]\w+@|\bN?C[A-Z]\w+|\b[EST][A-Z]\w*[a-z]\w*|\bFABLE_\w+|\b\w+\(|\b[a-z]+(?:_\w+)+|\b[A-Z][a-z]+[A-Z]\w*|\bLeaf:|[;{}=]')

class Line:
    __slots__ = ('raw', 'toks', 'comment', 'pp', 'ppcont', 'commentcont', 'key')

def lex(raws):
    """Lex the whole file, so that block comments and backslash continuations reach the lines they really cover."""
    out = []; block = False; cont_pp = None; cont_comment = False; cont_line = False
    for raw in raws:
        L = Line(); L.raw = raw; toks = []; com = []; s = raw[:-1] if raw.endswith('\r') else raw
        L.commentcont = cont_comment; L.ppcont = cont_pp is not None; L.pp = cont_pp
        i = 0; n = len(s); spliced = s.endswith('\\')
        linecomment = cont_comment
        if linecomment: com.append(s); i = n
        while i < n:
            if block:
                j = s.find('*/', i)
                if j < 0: com.append(s[i:]); i = n; break
                com.append(s[i:j + 2]); i = j + 2; block = False; continue
            m = TOK.match(s, i); t = m.group()
            if t == '//': com.append(s[i:]); linecomment = True; i = n; break
            if t == '/*': com.append('/*'); block = True; i = m.end(); continue
            if not t.isspace(): toks.append(t)
            i = m.end()
        if toks and toks[0] == '#' and L.pp is None: L.pp = toks[1] if len(toks) > 1 else '#'
        if L.pp is not None and spliced and not linecomment and toks and toks[-1] == '\\' : cont_pp = L.pp
        elif L.pp is not None and block: cont_pp = L.pp
        else: cont_pp = None
        cont_comment = linecomment and spliced
        L.toks = tuple(toks); L.comment = ' '.join(' '.join(com).split())
        L.key = (L.toks, L.comment)
        out.append(L)
    return out

def nest(lines):
    """for every line the conditions (#if ...) it stands under"""
    st = []; out = []
    for L in lines:
        if L.pp and not L.ppcont:
            t = ' '.join(L.toks[1:])
            if L.pp in ('if', 'ifdef', 'ifndef'): st = st + [t]
            elif L.pp in ('else', 'elif') and st: st = st[:-1] + ['%s, %s' % (st[-1], t)]
            elif L.pp == 'endif': st = st[:-1]
        out.append(tuple(st))
    return out

def is_ident(t): return bool(IDENT.match(t)) and t not in KEYWORDS
def shape(toks): return tuple('\0ID' if is_ident(t) else t for t in toks)

def read(path):
    with open(path, 'rb') as f: b = f.read()
    t = b.decode('utf-8', 'surrogateescape').split('\n')
    noeol = t[-1] != ''
    if not noeol: t.pop()
    return t, noeol

def run_diff(args):
    p = subprocess.run(['diff', '-a'] + args, stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    if p.returncode > 1: raise SystemExit('STOP diff failed: ' + p.stderr.decode('utf-8', 'replace'))
    return p.stdout

# ---------------------------------------------------------------- classes
def find_classes(lines):
    """Outermost class/struct/union/enum definitions that end in `;`: (kind+name text, bare name, first line, last line, whole-lines set)."""
    seq = [(t, ln, k) for ln, L in enumerate(lines) if L.pp is None for k, t in enumerate(L.toks)]
    res = []; i = 0; n = len(seq); depth_other = 0; stack = []; stmt = 0
    def skip_angle(j):
        d = 0
        while j < n:
            t = seq[j][0]
            if t == '<': d += 1
            elif t == '>': d -= 1
            elif t == '>>': d -= 2
            elif t in ('{', ';'): return j
            j += 1
            if d <= 0: return j
        return j
    while i < n:
        t = seq[i][0]
        if t == 'template' and i + 1 < n and seq[i + 1][0] == '<' and i == stmt: i = skip_angle(i + 1); continue
        if t in ('class', 'struct', 'union', 'enum') and not any(stack):
            j = i + 1; name = []; d = 0
            while j < n and seq[j][0] not in ('{', ';', '(', ')', '=', ':'):
                if seq[j][0] == '__declspec':
                    j += 1; p = 0
                    while j < n:
                        p += (seq[j][0] == '(') - (seq[j][0] == ')'); j += 1
                        if p == 0: break
                    continue
                name.append(seq[j][0]); j += 1
            if j < n and seq[j][0] == ':':
                while j < n and seq[j][0] not in ('{', ';', '('): j += 1
            if j < n and seq[j][0] == '{' and name:
                d = 0; k = j
                while k < n:
                    d += (seq[k][0] == '{') - (seq[k][0] == '}'); k += 1
                    if d == 0: break
                plain = k < n and seq[k][0] == ';' and all(seq[x][0] == 'template' for x in range(stmt, stmt + 1)) if stmt != i else (k < n and seq[k][0] == ';')
                if plain:
                    a, b = seq[stmt], seq[k]
                    first, last = a[1], b[1]; whole = set(range(first, last + 1))
                    if a[2] != 0: whole.discard(first)
                    if b[2] != len(lines[last].toks) - 1: whole.discard(last)
                    base = next((x for x in name if is_ident(x)), '?')
                    pps = any(lines[q].pp not in (None, 'include') for q in range(first, last + 1))
                    res.append((' '.join(name), base, first, last, whole, pps, tuple(x[0] for x in seq[stmt:k + 1])))
                    i = k + 1; stmt = i; continue
            # a use or a forward declaration: go on behind the name
        if t == '{':
            back = [seq[x][0] for x in range(stmt, i)]
            stack.append(not (back[:1] == ['namespace'] or (back[:1] == ['extern'] and len(back) == 2))); i += 1; stmt = i; continue
        if t == '}':
            if stack: stack.pop()
            i += 1; stmt = i; continue
        i += 1
        if t == ';': stmt = i
    return res

CASTOPS = ('static_cast', 'reinterpret_cast', 'const_cast', 'dynamic_cast')
def cast_positions(toks):
    """Token positions that stand inside a cast (named casts; `(type)` before an operand)."""
    pos = set(); n = len(toks)
    for i, t in enumerate(toks):
        if t in CASTOPS:
            d = 0
            for j in range(i + 1, n):
                d += (toks[j] == '<') - (toks[j] == '>') - 2 * (toks[j] == '>>'); pos.add(j)
                if d <= 0: break
        elif t == '(' and not (i and (IDENT.match(toks[i - 1]) and toks[i - 1] not in ('return', 'case', 'else') or toks[i - 1] in (')', '>', ']'))):
            j = i + 1; d = 1; ok = True; paren = False
            while j < n and d:
                u = toks[j]
                if u == '(': d += 1; paren = True
                elif u == ')': d -= 1
                elif not (IDENT.match(u) or u in ('*', '&', '::', '<', '>', ',', '>>', '...')): ok = False; break
                j += 1
            if ok and d == 0 and j > i + 2 and j < n and (IDENT.match(toks[j]) or toks[j] in ('(', '&', '*', '-', '~', '!', '+', '::') or toks[j][0] in '"\'.0123456789'):
                pos.update(range(i + 1, j - 1))
    return pos

# ---------------------------------------------------------------- main data
class F: pass
def main():
    if len(sys.argv) < 2 or len(sys.argv) > 3 or sys.argv[1].startswith('-'): raise SystemExit(__doc__)
    stage = os.path.abspath(sys.argv[1])
    base = os.path.abspath(sys.argv[2]) if len(sys.argv) > 2 else os.path.join(re.sub(r'(/scratchpad)/.*', r'\1', stage), 'wt_coord')
    if not os.path.isdir(stage) or not os.path.isdir(os.path.join(base, 'rebuild')): raise SystemExit('STOP no stage folder or no base tree: %s %s' % (stage, base))
    out = []; P = out.append
    files = []; equal = []; odd = []
    for d, dn, fn in os.walk(stage):
        dn.sort()
        for x in fn: files.append(os.path.relpath(os.path.join(d, x), stage))
    files.sort(key=lambda r: (0 if '/include/' in r else 2 if '/tests/' in r else 1, r))
    FS = []; short_used = {}
    IND = {'-': 0, '+': 0}
    for rel in files:
        f = F(); f.rel = rel; new = os.path.join(stage, rel); old = os.path.join(base, rel); f.isnew = not os.path.isfile(old)
        f.B, nb = read(new); f.A, na = ([], False) if f.isnew else read(old)
        # independent count: plain diff, its own run, lines counted by their first letter only
        plain = run_diff([old if not f.isnew else os.devnull, new])
        f.cm = len(re.findall(rb'^<', plain, re.M)); f.cp = len(re.findall(rb'^>', plain, re.M)); IND['-'] += f.cm; IND['+'] += f.cp
        if not plain: equal.append(rel); continue
        if na != nb and not f.isnew and f.A and f.B: odd.append((rel, 'the line end at the end of the file changed'))
        f.header = '/include/' in rel or rel.endswith(('.h', '.hpp', '.inl')); f.test = '/tests/' in rel
        f.c = rel.endswith(('.cpp', '.h', '.hpp', '.inl', '.c', '.cxx')) and True
        m = re.search(r'_([0-9a-f]{8})(?:_test)?\.\w+$', rel)
        f.addr = m.group(1) if m else None
        s = (f.addr.lstrip('0') + ('t' if f.test else '')) if f.addr else os.path.basename(rel)
        if s in short_used: s = os.path.basename(rel) if os.path.basename(rel) not in short_used else rel
        short_used[s] = rel; f.s = s
        f.a = lex(f.A); f.b = lex(f.B)
        # structure
        u = run_diff(['-U0', old if not f.isnew else os.devnull, new]).decode('utf-8', 'surrogateescape').split('\n')
        f.hunks = []; last_a = last_b = 0; f.same = []
        for l in u:
            m = re.match(r'@@ -(\d+)(?:,(\d+))? \+(\d+)(?:,(\d+))? @@', l)
            if not m: continue
            a0, an, b0, bn = int(m[1]), int(m[2] or 1), int(m[3]), int(m[4] or 1)
            if an: a0 -= 1
            if bn: b0 -= 1
            for k in range(a0 - last_a): f.same.append((last_a + k, last_b + k))
            if a0 - last_a != b0 - last_b: raise SystemExit('STOP hunks do not fit: ' + rel)
            f.hunks.append((list(range(a0, a0 + an)), list(range(b0, b0 + bn)))); last_a, last_b = a0 + an, b0 + bn
        for k in range(len(f.A) - last_a): f.same.append((last_a + k, last_b + k))
        if len(f.A) - last_a != len(f.B) - last_b or any(f.A[x] != f.B[y] for x, y in f.same if not (na != nb and x == len(f.A) - 1)):
            raise SystemExit('STOP the difference does not rebuild the file: ' + rel)
        f.cat = {}      # (sign, index) -> group
        f.dup = []
        FS.append(f)
    done = set()        # (file, sign, line) printed or counted, with the group
    SUM = {'-': Counter(), '+': Counter()}; double = []
    def take(f, sg, i, group):
        k = (f.rel, sg, i)
        if k in done: double.append(k)
        done.add(k); SUM[sg][group] += 1
    marks = []          # (kind, text)
    odd1 = []           # (file, number, index, onetoken result, what it is compared with, tokens)
    # words of the whole kit for commented-out code
    codelines = defaultdict(set)
    for f in FS:
        for sg, ls in (('-', f.a), ('+', f.b)):
            for L in ls:
                if len(L.toks) >= 3 and L.pp is None: codelines[L.toks].add(f.s)
    ends = {t[-3:] for t in codelines}
    def hides_code(L):
        c = re.sub(r'^\s*(?://+|/\*+|\*+(?!/))|\*/\s*$', '', L.comment).strip()
        if not c: return None
        t = tuple(x for x in (m.group() for m in TOK.finditer(c)) if not x.isspace())
        for e in range(len(t), 2, -1):
            if t[e - 3:e] in ends and t[e - 1] in (';', '{', '}', ')'):
                for b in range(0, e - 2):
                    if t[b:e] in codelines and (b == 0 or e == len(t)): return 'the comment holds the code line `%s`' % ' '.join(t[b:e])
        if re.search(r'[;{}]\s*$', c) and re.search(r'^\s*[\w:<>*&,\s\[\].>-]+(?:=|\(.*\)\s*[;{]|\+\+|--)|^\s*(?:return|if|for|while)\b', c) and not re.search(r'[`"]', c) and len(re.findall(r'[A-Za-z]+ [a-z]+ [a-z]+ [a-z]+', c)) == 0:
            return 'the comment looks like code'
        return None

    # ---------------------------------------------------------------- classification
    classes = defaultdict(list); swaps = []; incs = defaultdict(lambda: defaultdict(list)); fwd = defaultdict(lambda: defaultdict(list))
    comments = []; P1 = []; P3 = []; localnew = []
    for f in FS:
        f.ia = Counter(t for L in f.a for t in L.toks if is_ident(t)); f.ib = Counter(t for L in f.b for t in L.toks if is_ident(t))
        # code of an unchanged line that changed all the same (a comment opened above it, a backslash at a line end)
        bad = [(x, y) for x, y in f.same if f.a[x].toks != f.b[y].toks or (f.a[x].pp is None) != (f.b[y].pp is None)]
        for x, y in bad[:12]: marks.append(('HIDDEN', '%s:%d the line is unchanged, but its code is not (comment or line join above it): %s' % (f.s, y + 1, f.B[y].strip())))
        if len(bad) > 12: marks.append(('HIDDEN', '%s: %d more such lines, up to line %d' % (f.s, len(bad) - 12, bad[-1][1] + 1)))
        # unchanged lines that now stand under other preprocessor conditions
        na_, nb_ = nest(f.a), nest(f.b); run = []
        for x, y in [(x, y) for x, y in f.same if f.b[y].toks and f.b[y].pp is None and na_[x] != nb_[y]]:
            if run and run[-1][2] == nb_[y] and run[-1][3] == na_[x]: run[-1][1] = y; run[-1][4] += 1
            else: run.append([y, y, nb_[y], na_[x], 1])
        for y0, y1, n1, n0, k in run: marks.append(('COND', '%s:%d-%d %d unchanged code lines, now under [%s], before under [%s]' % (f.s, y0 + 1, y1 + 1, k, ' / '.join(n1), ' / '.join(n0))))
        rem = {i for h in f.hunks for i in h[0]}; add = {i for h in f.hunks for i in h[1]}
        ca = find_classes(f.a) if f.c else []; cb = find_classes(f.b) if f.c else []
        nb = Counter(c[0] for c in cb); oa = Counter(c[0] for c in ca)
        bodies_a = {c[6] for c in ca}
        f.gone = {}; f.localb = [c for c in cb]
        if f.c and not f.header:
            for c in ca:
                if c[0] in nb:
                    if not any(c[6] == d[6] for d in cb): localnew.append((f, 'altered', c[0], next(d for d in cb if d[0] == c[0])[2] + 1))
                    continue
                if c[5]: continue      # a preprocessor line inside: shown in part 1
                ls = [i for i in range(c[2], c[3] + 1) if i in rem and i in c[4] and f.a[i].toks]
                if ls:
                    for i in ls: f.gone[i] = c
                    classes[c[1]].append((f, c, ls))
            for d in cb:
                if d[0] not in oa: localnew.append((f, 'NEW', d[0], d[2] + 1))
        clean = []; rest = []
        for hi, (ra, rb) in enumerate(f.hunks):
            core = {'-': [], '+': []}; full = False
            for sg, idx, ls in (('-', ra, f.a), ('+', rb, f.b)):
                for i in idx:
                    L = ls[i]
                    if f.header or not f.c: core[sg].append(i); continue
                    if not L.toks:
                        if not L.comment: f.cat[sg, i] = 'blank'; continue
                        why = hides_code(L) if sg == '+' else None
                        if L.comment.endswith('\\') and L.raw.rstrip('\r').endswith('\\'): why = 'a backslash at the end of a comment joins the next line'
                        if FLAGCOMMENT.search(L.comment): why = 'compiler flags in the comment'
                        if '/*' in L.comment and '*/' not in L.comment and sg == '+' and not L.comment.startswith('//'):
                            if bad: why = 'opens a block comment'
                        if why:
                            core[sg].append(i)
                            marks.append(('COMMENT', (f, sg, i, why)))
                        else: f.cat[sg, i] = 'comment'
                        continue
                    if sg == '-' and i in f.gone: f.cat[sg, i] = 'class'; continue
                    if L.pp in ('include', 'define', 'undef') and not L.ppcont and L.toks[-1] != '\\' and not L.comment.count('/*'):
                        if L.pp == 'include' or (len(L.toks) == 3 and L.toks[2].startswith('FABLE_')):
                            incs[sg][' '.join(L.raw.split('//')[0].split())].append((f, i)); f.cat[sg, i] = 'include'; continue
                    if L.pp is None and len(L.toks) == 3 and L.toks[0] in ('class', 'struct') and L.toks[2] == ';':
                        fwd[sg][' '.join(L.toks)].append((f, i)); f.cat[sg, i] = 'forward'; continue
                    core[sg].append(i)
            r, a = core['-'], core['+']
            # code equal, only comment or blanks differ
            if r and a and not f.header and f.c:
                sm = SequenceMatcher(None, [f.a[i].toks for i in r], [f.b[i].toks for i in a], autojunk=False)
                er, ea = set(), set()
                for x, y, k in sm.get_matching_blocks():
                    for q in range(k):
                        i, j = r[x + q], a[y + q]
                        if not f.a[i].toks or not f.b[j].toks: continue
                        if hides_code(f.b[j]): continue
                        er.add(i); ea.add(j); f.cat['-', i] = f.cat['+', j] = 'layout'
                        if f.a[i].comment != f.b[j].comment: comments.append((f, j, True))
                r = [i for i in r if i not in er]; a = [i for i in a if i not in ea]
                if r and a and tuple(t for i in r for t in f.a[i].toks) == tuple(t for i in a for t in f.b[i].toks) and not any(f.a[i].pp for i in r) and not any(f.b[i].pp or hides_code(f.b[i]) for i in a):
                    for i in r: f.cat['-', i] = 'layout'
                    for i in a: f.cat['+', i] = 'layout'; f.b[i].comment and comments.append((f, i, True))
                    r = a = []
            rest.append([hi, r, a])
        # name swaps
        def pair(i, j):
            x, y = f.a[i], f.b[j]
            if x.pp or y.pp or shape(x.toks) != shape(y.toks): return None
            m = {}; casts = cast_positions(x.toks) | cast_positions(y.toks)
            for k, (s, t) in enumerate(zip(x.toks, y.toks)):
                if s == t: continue
                if k in casts: return None                                              # a changed cast
                if m.setdefault(s, t) != t: return None
                if f.ib[s] or f.ia[t]: return None                                       # the old name lives on, or the new one was there: not one-to-one
                if re.sub(r'\d|(?<=_)[0-9a-fA-F]{6,8}\b', '', s) == re.sub(r'\d|(?<=_)[0-9a-fA-F]{6,8}\b', '', t): return None  # field_10 -> field_14: an offset
                if not re.search('[a-z]', s) or not re.search('[a-z]', t): return None   # ENUM or MACRO: a constant
                if s.startswith('__') or t.startswith('__') or DANGER.fullmatch(s) or DANGER.fullmatch(t): return None
            return m
        f.map = {}; f.pairs = []; bad_names = set()
        if not f.header and f.c:
            for h in rest:
                _, r, a = h
                if r and len(r) == len(a):
                    ms = [pair(i, j) for i, j in zip(r, a)]
                    if all(m is not None for m in ms) and not any(hides_code(f.b[j]) for j in a):
                        clean.append((h, ms))
            fw = defaultdict(set); bw = defaultdict(set)
            for h, ms in clean:
                for m in ms:
                    for s, t in m.items(): fw[s].add(t); bw[t].add(s)
            bad_names = {s for s in fw if len(fw[s]) > 1} | {s for t in bw if len(bw[t]) > 1 for s in bw[t]}
            for h, ms in clean:
                if any(s in bad_names for m in ms for s in m): continue
                for m in ms: f.map.update(m)
                for i, j, m in zip(h[1], h[2], ms): f.pairs.append((i, j, m))
                h[1] = []; h[2] = []
            for h in rest:                                  # unclean hunks: only with a mapping the file has proved
                if h[1] and h[2]:
                    inv = {t: s for s, t in f.map.items()}
                    ka = [f.a[i].toks for i in h[1]]; kb = [tuple(inv.get(t, t) for t in f.b[i].toks) for i in h[2]]
                    got = []
                    for x, y, k in SequenceMatcher(None, ka, kb, autojunk=False).get_matching_blocks():
                        for q in range(k):
                            i, j = h[1][x + q], h[2][y + q]; m = pair(i, j)
                            if m and all(f.map.get(s) == t for s, t in m.items()) and not hides_code(f.b[j]): got.append((i, j, m))
                    f.pairs += got; gi = {g[0] for g in got}; gj = {g[1] for g in got}
                    h[1] = [i for i in h[1] if i not in gi]; h[2] = [i for i in h[2] if i not in gj]
            for i, j, m in f.pairs:
                f.cat['-', i] = f.cat['+', j] = 'swap'
                if f.a[i].comment != f.b[j].comment: comments.append((f, j, True))
        # part 1 or part 3
        for hi, r, a in rest:
            if not r and not a: continue
            if r or f.header or not f.c:
                P1.append((f, r, a, hi))
                for i in r: f.cat['-', i] = 'top'
                for i in a: f.cat['+', i] = 'top'
            else:
                top = [i for i in a if DANGER.search(' '.join(f.b[i].toks)) or f.b[i].pp is not None or not f.b[i].toks or hides_code(f.b[i]) or '\\' in f.b[i].toks]
                s = set(top); run = []
                for i in a:
                    f.cat['+', i] = 'top' if i in s else 'added'
                    if i in s:
                        if run and run[-1][-1] == i - 1: run[-1].append(i)
                        else: run.append([i])
                for x in run: P1.append((f, [], x, hi))
                if len(top) < len(a): P3.append((f, [], a, hi))
        for (sg, i), c in f.cat.items():
            if c == 'comment' and sg == '+': comments.append((f, i, False))

    # ---------------------------------------------------------------- printing engine: a line equal to a printed one becomes a reference
    hist = []                      # printed lines: [sign, key, file, line, raw, block]
    one = defaultdict(list); tri = defaultdict(list); usedby = defaultdict(list); blockno = [0]; numof = {}
    def norm(L, code_only): return L.toks if code_only else L.key
    def emit_block(f, items, group, minrun, code_only=False, skip=()):
        """items: (sign, index). Returns text lines. `skip`: items that part 1 showed already (their number is given)."""
        res = []; n = len(items); i = 0; blockno[0] += 1; bl = blockno[0]; prev = None; prevlen = 0; pend = []; fresh = []
        ks = [None if sg == '.' else norm((f.a if sg == '-' else f.b)[x], code_only) for sg, x in items]
        def raw(sg, x): return (f.A if sg == '-' else f.B)[x].rstrip()
        while i < n:
            sg, x = items[i]
            if sg == '.': res.append('       . ' + x); i += 1; prev = None; pend = []; continue
            if (sg, x) in skip:
                res.append('    see %d' % numof.get((f.rel, sg, x), 0)); i += 1; prev = None; continue
            best = None
            for c in (tri.get(tuple(ks[i:i + 3]), ()) if i + 2 < n else ())[:400] or one.get(ks[i], ())[:100]:
                k = 0; b0, s0 = hist[c][5], hist[c][0]
                while i + k < n and c + k < len(hist) and hist[c + k][5] == b0 and hist[c + k][0] == s0 and hist[c + k][1] == ks[i + k] and items[i + k] not in skip and items[i + k][0] == sg: k += 1
                if s0 != sg and k < 3: continue
                sc = (k, s0 == sg, prev is not None and 0 <= c - prev <= 4)
                if best is None or sc > best[0]: best = (sc, c)
            k = best[0][0] if best else 0
            if k and k < 3 and sum(len(raw(*items[i + q]).strip()) for q in range(k)) < 14: k = 0
            if k >= minrun:
                c = best[1]
                if prev is not None and k >= 3 and prevlen >= 3 and hist[c][5] == hist[prev][5]:
                    gap = c - prev - 1
                    if gap in (1, 2, 3) and not pend and any(set(hist[g][1] if code_only else hist[g][1][0]) - {'{', '}', ';'} for g in range(prev + 1, c)):
                        t = ' | '.join(hist[g][4].strip() for g in range(prev + 1, c)); r = 'LEFT OUT here, but in %s (%s): %s' % (rng(prev + 1, c - 1), hist[c][2].s, t)
                        res.append('    !! ' + r); marks.append(('LEFTOUT', '%s:%d %s' % (f.s, items[i][1] + 1, r)))
                    elif gap == len(pend) and 1 < gap <= 6 and Counter(hist[g][1] for g in range(prev + 1, c)) == Counter(ks[i - gap:i]):
                        marks.append(('ORDER', '%s:%d the lines %s stand in another order than in %s (%s)' % (f.s, pend[0][1] + 1, rng(pend[0][2] - 1, pend[-1][2] - 1), rng(prev + 1, c - 1), hist[c][2].s)))
                    elif gap == len(pend) and gap <= 3:
                        for g, (msg, mx, num) in zip(range(prev + 1, c), pend):
                            u, v = hist[g][1] if code_only else hist[g][1][0], (f.a if msg == '-' else f.b)[mx].toks
                            e = onetoken(u, v)
                            if e: odd1.append((f, num, mx, e, 'the block at %d (%s)' % (g + 1, hist[g][2].s), v))
                cross = hist[c][0] != sg
                res.append('    %s= %s%s  %s:%d%s' % (sg, rng(c, c + k - 1), ' (%d lines)' % k if k > 1 else '', f.s, x + 1,
                           ('   (MOVED: taken out here, put in at %s)' if sg == '-' else '   (MOVED: put in here, taken out of %s)') % hist[c][2].s if cross else ''))
                for q in range(k):
                    if not cross and (k > 1 or group == '3'): usedby[c + q].append((f, items[i + q][1]))
                    numof[f.rel, sg, items[i + q][1]] = c + q + 1; take(f, sg, items[i + q][1], group)
                prev = c + k - 1; prevlen = k; pend = []; i += k; continue
            hist.append([sg, ks[i], f, x, raw(sg, x), bl]); num = len(hist); fresh.append(num - 1); numof[f.rel, sg, x] = num
            res.append((num - 1, '%5d%s %s' % (num, sg, raw(sg, x)))); take(f, sg, x, group)
            pend.append((sg, x, num)); i += 1
        for h in fresh:
            one[hist[h][1]].append(h)
            if h + 2 < len(hist) and hist[h + 2][5] == bl: tri[tuple(hist[h + q][1] for q in range(3))].append(h)
        return res
    def rng(a, b): return '%d' % (a + 1) if a == b else '%d-%d' % (a + 1, b + 1)
    def onetoken(u, v):
        """(word in u, word in v) when the lines differ in one word (or one word more or less), else None"""
        if u == v or min(len(u), len(v)) < 3: return None
        if len(u) == len(v):
            d = [k for k in range(len(u)) if u[k] != v[k]]
            if len(d) != 1: return None
            x, y = u[d[0]], v[d[0]]
            if u[0] == '#' and x[0] == '"':      # a linker line: only when one part of the symbol differs by a letter or two
                px, py = re.split(r'([@?=:,])', x), re.split(r'([@?=:,])', y)
                e = [k for k in range(len(px)) if px[k] != py[k]] if len(px) == len(py) else []
                if len(e) != 1 or abs(len(px[e[0]]) - len(py[e[0]])) > 1 or SequenceMatcher(None, px[e[0]], py[e[0]]).ratio() < (0.6 if len(px[e[0]]) < 5 else 0.75): return None
            return x, y
        if abs(len(u) - len(v)) == 1:
            s, l = (u, v) if len(u) < len(v) else (v, u)
            for k in range(len(l)):
                if l[:k] + l[k + 1:] == s: return ('(nothing)', l[k]) if l is v else (l[k], '(nothing)')
        return None
    sets = {}
    allsrc = frozenset(f.s for f in FS if not f.test and not f.header); alltest = frozenset(f.s for f in FS if f.test)
    def rows(l):
        """list of (file, line) or files -> text; a set of more than 8 rows gets a name, explained at the end"""
        fs = {}; 
        for x in l:
            f, i = x if isinstance(x, tuple) else (x, None); fs.setdefault(f.s, []).append(i)
        k = frozenset(fs)
        if len(k) > 8:
            if k == allsrc: return 'ALL source rows'
            if k == alltest: return 'ALL tests'
            for w, al in (('sources', allsrc), ('tests', alltest)):
                if k < al and len(al - k) <= 6: return 'ALL %s but %s' % (w, ' '.join(sorted(al - k)))
            return sets.setdefault(k, 'SET%d' % (len(sets) + 1)) + ' (%d rows)' % len(k)
        return ' '.join(s + (':' + ','.join(str(i + 1) for i in v) if v[0] is not None and len(v) < 5 else ' x%d' % len(v) if v[0] is not None else '') for s, v in fs.items())
    def near(f, hi, first, last, lines, step):
        i = first
        while 0 <= i < len(lines):
            if lines[i].toks: return ' '.join(lines[i].raw.split())
            i += step
        return ''
    def finish(res, group):
        """turn the entries into text, with the rows that use a printed line again"""
        k = 0; t = []; seg = []
        def flush():
            if seg and seg[1]: t.append('      ^ %s x%d, also in %s' % (rng(seg[0][0], seg[0][-1]), 1 + len(usedby[seg[0][0]]), rows(list(seg[1]))))
            seg.clear()
        for r in res:
            if isinstance(r, tuple):
                key = tuple(x[0] for x in usedby.get(r[0], ()))
                cur = tuple(usedby.get(r[0], ()))
                if seg and seg[2] == key and seg[0][-1] + 1 == r[0]: seg[0].append(r[0])
                else: flush(); seg.extend([[r[0]], cur, key])
                t.append(r[1])
            else: flush(); t.append(r)
        flush()
        return t

    # part 1: equal hunks once
    order = {}; doc1 = []; seen_hunk = {}
    def withdots(f, r, a):
        """the lines of the hunk in order; what stands between them and is told elsewhere (part 2, 4, 5, 6) as a line with a dot"""
        items = []
        for sg, l, ls in (('-', r, f.a), ('+', a, f.b)):
            s = set(l); inc = 0; cls = None
            for i in range(l[0], l[-1] + 1) if l else ():
                c = f.cat.get((sg, i))
                if c == 'include': inc += 1; continue
                if inc: items.append(('.', '(include / switch lines: %d, part 5)' % inc)); inc = 0
                if i in s: items.append((sg, i)); cls = None
                elif c == 'class':
                    if f.gone[i][0] != cls:
                        cls = f.gone[i][0]
                        if items and items[-1][0] == '.' and items[-1][1].startswith('(local class ') and len(items[-1][1]) < 150: items[-1] = ('.', items[-1][1].replace(', part 4)', '; %s, part 4)' % cls))
                        else: items.append(('.', '(local class %s, part 4)' % cls))
                elif sg == '+' and (c in ('layout', 'swap', 'forward', 'top', 'added') or c is None and ls[i].toks): items.append(('.', ls[i].raw.strip() + {'swap': '   (names only, part 2)', 'layout': '   (same code in the old hunk)', 'forward': '   (part 4)'}.get(c, '')))
        return items
    def ctx(f, r, a):
        if a: return near(f, 0, a[0] - 1, 0, f.b, -1), near(f, 0, a[-1] + 1, 0, f.b, 1)
        return near(f, 0, r[0] - 1, 0, f.a, -1), near(f, 0, r[-1] + 1, 0, f.a, 1)
    for f, r, a, hi in P1:
        key = (f.rel if f.header else '',) + tuple(x if x[0] == '.' else (x[0], (f.a if x[0] == '-' else f.b)[x[1]].key) for x in withdots(f, r, a))
        seen_hunk.setdefault(key, []).append((f, r, a, hi))
    for key, hs in seen_hunk.items():
        f, r, a, hi = hs[0]; where = 'new file' if f.isnew else 'line'
        c0 = ctx(f, r, a)
        cut = lambda t: '(file edge)' if not t else t if len(t) < 90 else t[:87] + '...'
        head = '@ %s %s%s   after `%s` before `%s`' % (f.s, 'old %d ' % (r[0] + 1) if r else '', 'new %d' % (a[0] + 1) if a else '(removed)', cut(c0[0]), cut(c0[1]))
        if len(hs) > 1:
            head += '  x%d: also %s' % (len(hs), rows([(h[0], (h[2] or h[1])[0]) for h in hs[1:]]))
        body = emit_block(f, withdots(f, r, a), '1', 3)
        for h in hs[1:]:
            for sg, l in (('-', h[1]), ('+', h[2])):
                l0 = r if sg == '-' else a
                for i, i0 in zip(l, l0): take(h[0], sg, i, '1'); numof[h[0].rel, sg, i] = numof.get((f.rel, sg, i0), 0)
        oc = {}
        for h in hs[1:]:
            c = ctx(h[0], h[1], h[2])
            if c != c0: oc.setdefault(c, []).append(h[0])
        doc1.append((f, head, body, [(rows(v), cut(k[0]), cut(k[1])) for k, v in oc.items()]))
        # changed in one word only
        if r and a and not f.header:
            for i in r:
                for j in a:
                    if f.a[i].pp != f.b[j].pp: continue
                    e = onetoken(f.a[i].toks, f.b[j].toks) if len(f.a[i].toks) > 3 else None
                    if e and not (is_ident(e[0]) and is_ident(e[1]) and len(r) * len(a) > 30):
                        marks.append(('ONEWORD', '%d %s:%d `%s` -> `%s` (old line %d)%s: %s' % (numof.get((f.rel, '+', j), 0), f.s, j + 1, e[0], e[1], i + 1, '' if len(hs) == 1 else ' x%d' % len(hs), f.b[j].raw.strip())))
    # part 3
    doc3 = []
    for f, _, a, hi in P3:
        skip = {('+', i) for i in a if f.cat['+', i] == 'top'}
        doc3.append((f, a, emit_block(f, [('+', i) for i in a], '3', 1, skip=skip)))
    # an added line that is one word away from a line that three or more other files have
    wh = defaultdict(set)
    for f in FS:
        for (sg, i), c in f.cat.items():
            if sg == '+' and c in ('added', 'top', 'swap') and len(f.b[i].toks) >= 4: wh[f.b[i].toks].add(f.s)
    sub = defaultdict(set)
    for t, s in wh.items():
        if len(s) >= 3:
            for k in range(len(t)): sub[t[:k] + ('\0',) + t[k + 1:]].add(t); sub[t[:k] + t[k + 1:]].add(t)
            sub[t].add(t)
    present = {f.s: {L.toks for L in f.b} for f in FS}
    for f in FS:
        for (sg, i), c in sorted(f.cat.items()):
            t = f.b[i].toks if sg == '+' else ()
            if c not in ('added', 'top', 'swap') or len(t) < 4 or sg == '-': continue
            hits = set(sub.get(t, ()))
            for k in range(len(t)): hits |= sub.get(t[:k] + ('\0',) + t[k + 1:], set()); hits |= {x for x in sub.get(t[:k] + t[k + 1:], ()) if len(x) == len(t) - 1}
            for x in sorted(hits):
                if x != t and x not in present[f.s] and len(wh[t]) * 3 <= len(wh[x]):
                    e = onetoken(x, t)
                    if e: odd1.append((f, numof.get((f.rel, '+', i)) or 'swap', i, e, 'a line that %d files have' % len(wh[x]), t)); break
    def window(t, w):
        x = ' '.join(t); k = max(x.find(w), 0)
        return x if len(x) < 130 else ('...' if k > 60 else '') + x[max(0, k - 60):k + 70] + '...'
    og = {}
    seen_odd = set()
    for f, num, i, e, what, t in odd1:
        if (f.s, i, e) in seen_odd: continue
        seen_odd.add((f.s, i, e))
        kind = 'ODDNAME' if (is_ident(e[0]) and is_ident(e[1]) and i not in cast_positions(t) and min(t.count(e[1]), 1) and not any(t[q] == e[1] for q in cast_positions(t))) else 'ODD'
        og.setdefault((kind, f.s, e, what), []).append((num, i, t))
    for (kind, s0, e, what), l in og.items():
        nums = []
        for n0, i, t in l:
            x = '%s(line %d)' % (n0, i + 1)
            if x not in nums: nums.append(x)
        marks.append((kind, '%s %s: `%s` where %s has `%s`: %s' % (' '.join(nums), s0, e[1], what, e[0], window(l[0][2], e[1]))))
    # neighbours: a line missing between two lines, or two lines in the other order, against three or more files of the kit
    nxt = defaultdict(lambda: defaultdict(set)); seqs = {}
    for f in FS:
        seqs[f.s] = q = [(i, L.toks) for i, L in enumerate(f.b) if L.toks]
        for (i, t), (j, u) in zip(q, q[1:]): nxt[t][u].add(f.s)
    told = {m.split(' ')[0] for k, m in marks if k == 'LEFTOUT'}
    for f in FS:
        for (i, t), (j, u) in zip(seqs[f.s], seqs[f.s][1:]):
            if ('+', i) not in f.cat and ('+', j) not in f.cat: continue
            n = len(nxt[t][u])
            if len(t) > 2 and len(u) > 2 and t != u and n * 3 <= len(nxt[u][t]) and len(nxt[u][t]) > 2:
                marks.append(('ORDER', '%s:%d-%d two lines in the other order than in %d files: %s' % (f.s, i + 1, j + 1, len(nxt[u][t]), window(t + ('|',) + u, '|'))))
            for m, fs in nxt[t].items():
                if len(m) > 1 and m not in present[f.s] and len(fs & nxt[m][u]) > 1 and (n == 1 or n * 3 <= len(fs & nxt[m][u])) and '%s:%d' % (f.s, j + 1) not in told:
                    marks.append(('LEFTOUT', '%s:%d %d files have a line more before this one: %s' % (f.s, j + 1, len(fs & nxt[m][u]), ' '.join(m))))
    for f in FS:
        rm = Counter(f.a[i].toks for (sg, i), c in f.cat.items() if sg == '-' and c == 'top' and len(f.a[i].toks) > 3)
        ad = {}
        for (sg, i), c in f.cat.items():
            if sg == '+' and c in ('top', 'added'): ad.setdefault(f.b[i].toks, i)
        f.moved = [(t, ad[t]) for t in rm if t in ad]

    # ---------------------------------------------------------------- output
    try: head = subprocess.run(['git', '-C', base, 'rev-parse', '--short', 'HEAD'], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL).stdout.decode().strip()
    except OSError: head = '?'
    P('READAID %s' % stage); P('base %s (%s); files %d: changed %d (headers %d, sources %d, tests %d), new %d, equal to the base %d' % (base, head, len(files), len(FS), sum(f.header for f in FS), sum(not f.header and not f.test for f in FS), sum(f.test for f in FS), sum(f.isnew for f in FS), len(equal)))
    P('Rows by address (t = its test). `120- text` old line, `120+ text` new line, 120 = number in this output; `-= 120-134` / `+= 120-134` = old / new lines equal to those (word for word; in part 4 but for the comments behind them); `^` = rows that have these lines too. SETn: at the end.')
    if equal and not FS: P('!! NOTHING DIFFERS: the kit stands in the base already (landed?); give an older tree as BASE_TREE')
    elif equal: P('equal to the base: ' + ' '.join(equal))
    if any(f.isnew for f in FS): P('new files: ' + ' '.join(f.rel for f in FS if f.isnew))
    for w in sorted({w for r, w in odd}): P('!! %s: %s' % (w, rows([f for f in FS if (f.rel, w) in odd])))
    P(''); P('== 0. MARKS (read first; each points to a full line below)')
    names = {'HIDDEN': 'code hidden or joined by a line above', 'COND': 'unchanged code under other #if conditions', 'ORDER': 'equal lines in another order', 'COMMENT': 'comment that holds code or flags', 'ODD': 'odd one out: one value, sign, keyword or cast away from the same line elsewhere', 'ODDNAME': 'the same with another name in one place', 'LEFTOUT': 'line left out of a block that is otherwise equal', 'ONEWORD': 'one word changed in a line'}
    for kind in ('HIDDEN', 'COND', 'COMMENT', 'ORDER', 'ODD', 'LEFTOUT', 'ONEWORD', 'ODDNAME'):
        l = []
        for k, m in marks:
            if k != kind: continue
            if not isinstance(m, str): f, sg, i, why = m; m = '%s%s %s:%d %s' % (numof.get((f.rel, sg, i), 0), sg, f.s, i + 1, why)
            if m not in l: l.append(m)
        if l: P('-- %s: %d' % (names[kind], len(l))); out.extend('  ' + x for x in l)
    dang = defaultdict(list)
    for f in FS:
        for sg, idx, ls in (('-', [i for h in f.hunks for i in h[0]], f.a), ('+', [i for h in f.hunks for i in h[1]], f.b)):
            for i in idx:
                L = ls[i]
                for w in set(DANGER.findall(' '.join(L.toks))) | ({'#' + L.pp} if L.pp and L.pp not in ('include', 'define', 'undef') and not L.ppcont else set()): dang[w, sg].append((f, i))
    if dang:
        P('-- words to look at, all changed lines (old: in groups 1, 2, 4; new: in 1, 2)')
        for w in sorted({k[0] for k in dang}): P('  %s: %s' % (w, '; '.join('%s%d %s' % (sg, len(dang[w, sg]), rows([x[0] for x in dang[w, sg]])) for sg in '-+' if dang[w, sg])))
    mv = [f for f in FS if f.moved]
    if mv:
        P('-- old lines of part 1 that stand elsewhere in the new file too (moved): ' + ' '.join('%s x%d' % (f.s, len(f.moved)) for f in mv))
    P(''); P('== 1. ON TOP: changed code in full')
    lastf = None
    part = lambda f: 'headers (all of it, nothing grouped)' if f.header else 'tests' if f.test else 'sources'
    for f, head, body, oc in doc1:
        if lastf is None or part(lastf) != part(f): P('=== 1, ' + part(f))
        if f is not lastf: P('--- %s%s' % (f.rel, ' (NEW FILE)' if f.isnew else '')); lastf = f
        P(head); out.extend(finish(body, '1'))
        for v in oc: P('      other place in %s: after `%s` before `%s`' % v)
    P(''); P('== 2. NAME SWAPS (whole lines equal but for one-to-one names; old name gone from the file, new one not there before)')
    sw = defaultdict(list)
    for f in FS:
        for i, j, m in f.pairs:
            take(f, '-', i, '2'); take(f, '+', j, '2')
            for s, t in m.items(): sw[s, t].append((f, j))
    fro = defaultdict(set); to = defaultdict(set)
    for s, t in sw: fro[s].add(t); to[t].add(s)
    for (s, t), l in sorted(sw.items()):
        P('  %s -> %s  x%d  %s%s%s' % (s, t, len(l), rows(l), '  !! ALSO -> ' + ', '.join(sorted(fro[s] - {t})) + ' in other files' if len(fro[s]) > 1 else '', '  (%s also becomes this)' % ', '.join(sorted(to[t] - {s})) if len(to[t]) > 1 else ''))
    P(''); P('== 3. ADDED CODE (each text once; `^` = rows that have the same lines)')
    lastf = None
    for f, a, body in doc3:
        if f is not lastf: P('--- %s%s' % (f.rel, ' (NEW FILE)' if f.isnew else '')); lastf = f
        P('@ new %d%s' % (a[0] + 1, '' if f.isnew else '   after `%s`' % (near(f, 0, a[0] - 1, 0, f.b, -1)[:90] or '(file edge)'))); out.extend(finish(body, '3'))
    # part 4
    P(''); P('== 4. LOCAL CLASSES REMOVED (members once per different body) and forward declarations')
    cache = {}
    def ctext(rel):
        for root in (stage, base):
            p = os.path.join(root, rel)
            if os.path.isfile(p): return p
        return None
    def info(rel):
        if rel not in cache:
            p = ctext(rel); inc = []; cl = set()
            if p:
                ls = lex(read(p)[0])
                for L in ls:
                    if L.pp == 'include':
                        m = re.search(r'["<]([^">]+)[">]', L.raw); m and inc.append(m[1])
                t = ' '.join(x for L in ls if L.pp is None for x in L.toks)
                cl = set(re.findall(r'\b(?:class|struct|union|enum) (?:__declspec \( [^)]*\) )?([A-Za-z_]\w*)(?: < [^;{}]*?>)?(?: : [^;{}()]*)? \{', t)) | set(re.findall(r'\btypedef [^;{}]*?([A-Za-z_]\w*) ;', t))
            cache[rel] = (inc, cl)
        return cache[rel]
    def home(rel, name):
        """first included file (breadth first) that defines the class; switches are not evaluated"""
        q = [(rel, None)]; seen = {rel}
        while q:
            r, top = q.pop(0); inc, cl = info(r)
            if r != rel and name in cl: return r.replace('rebuild/include/', '') + (' (through %s)' % top if top and not r.endswith(top) else '')
            for x in inc:
                for c in (os.path.normpath(os.path.join(os.path.dirname(r), x)), 'rebuild/include/' + x, os.path.normpath('rebuild/include/' + x)):
                    if c not in seen and ctext(c): seen.add(c); q.append((c, top or x)); break
        return None
    for istest in (False, True):
        names4 = [n for n in sorted(classes) if any(x[0].test == istest for x in classes[n])]
        if names4: P('=== 4, ' + ('tests' if istest else 'sources'))
        for name in names4:
            l = [x for x in classes[name] if x[0].test == istest]
            hh = defaultdict(list)
            for f in {x[0].rel: x[0] for x in l}.values():
                h = home(f.rel, name)
                if h: h = 'now ' + h
                elif f.ib[name]: h = '!! NAME STILL USED, no definition in the included files (switches not evaluated)'
                else: h = 'name no longer used in the file'
                hh[h].append(f)
            P('class %s: ' % name + '; '.join('%s [%s]' % (h, rows(v)) for h, v in hh.items()))
            bodies = {}
            for f, c, ls in l: bodies.setdefault((c[0], tuple(f.a[i].toks for i in ls)), []).append((f, c, ls))
            for k, v in bodies.items():
                f, c, ls = v[0]
                P(' body%s of %s:' % ('' if c[0] == name else ' of the form `%s`' % c[0], rows([(x[0], x[2][0]) for x in v])))
                body = emit_block(f, [('-', i) for i in ls], '4', 2, code_only=True)
                for x in v[1:]:
                    for i in x[2]: take(x[0], '-', i, '4')
                out.append((body,))
    for sg, w in (('-', 'removed'), ('+', 'added')):
        g = defaultdict(list)
        for t, l in fwd[sg].items():
            for f, i in l: take(f, sg, i, '4')
            g[rows([x[0] for x in l])].append(t + (' x%d' % len(l) if len(l) > 1 else ''))
        if g: P('forward declarations %s:' % w); out.extend('  %s  [%s]' % (' '.join(v), k) for k, v in g.items())
    for w in ('NEW', 'altered'):
        l = [(f, i - 1, n) for f, k, n, i in localnew if k == w]
        if l:
            g = defaultdict(list)
            for f, i, n in l: g[n].append((f, i))
            P('local classes %s (text in part 1 or 3): %s' % (w, '; '.join('%s [%s]' % (n, rows(v)) for n, v in sorted(g.items()))))
    # part 5
    P(''); P('== 5. INCLUDES AND SWITCHES')
    for sg, w in (('-', 'removed'), ('+', 'added')):
        g = defaultdict(list)
        for t, l in incs[sg].items():
            for f, i in l: take(f, sg, i, '5')
            g[tuple(sorted({x[0].s for x in l}))].append((t, l))
        for k, v in sorted(g.items(), key=lambda kv: (-len(kv[0]), kv[0])):
            fs = [f for f in FS if f.s in k]; P('%s in %d: %s' % (w, len(k), rows(fs)))
            out.extend('  %s %s%s' % (sg, t, '  x%d (more than once in a file)' % len(l) if len(l) > len(k) else '') for t, l in v)
    mvd = []
    for t in incs['-']:
        b = {x[0].s for x in incs['-'][t]} & {x[0].s for x in incs['+'].get(t, ())}
        if b: mvd.append('%s [%s]' % (t, rows([f for f in FS if f.s in b])))
    if mvd: P('only MOVED in the file (order counts for a switch): ' + '; '.join(mvd))
    late = []
    for t, l in incs['+'].items():
        if t.startswith('#define'):
            for f, i in l:
                after = [L for L in f.b[i + 1:] if L.pp == 'include' or L.pp in ('if', 'ifdef', 'ifndef')]
                if not after: late.append('%s %s:%d' % (t.split()[1], f.s, i + 1))
    if late: P('!! switch with no include behind it: ' + '; '.join(late))
    # part 6
    P(''); P('== 6. COMMENTS, BLANK LINES, LAYOUT')
    cnt = defaultdict(Counter)
    for f in FS:
        for (sg, i), c in f.cat.items():
            if c in ('comment', 'blank', 'layout'): take(f, sg, i, '6'); cnt[f.s][c + sg] += 1
    g = defaultdict(list)
    for s, c in cnt.items(): g[' '.join('%s %s' % (k, v) for k, v in sorted(c.items()))].append(s)
    byc = {f.s: f for f in FS}
    P('per file (layout = same code, other blanks, line breaks or comment behind it): ' + '; '.join('%s: %s' % (rows([byc[s] for s in v]), k) for k, v in g.items()))
    txt = {}; other = 0
    for f, i, oncode in comments:
        c = f.b[i].comment
        if HOLDS.search(c): txt.setdefault(('[on code] ' if oncode else '') + c, []).append((f, i))
        else: other += 1
    P('new comment lines without an address, size or name: %d (not shown). With one, each text once: %d' % (other, len(txt)))
    lastk = None
    for c, l in txt.items():
        k = rows([x[0] for x in l])
        if k != lastk: P(' [%s]' % k); lastk = k
        P('  ' + c)
    # part 7
    P(''); P('== 7. TESTS')
    base_src = {}
    def leaf(f):
        rel = f.rel.replace('/tests/', '/src/compiled/').replace('_test.', '.'); p = ctext(rel); stem = os.path.basename(rel)
        if not p:
            d = os.path.dirname(rel)
            for root in (stage, base):
                q = os.path.join(root, d)
                if os.path.isdir(q):
                    for x in sorted(os.listdir(q)):
                        if f.addr and x.endswith('_%s.cpp' % f.addr): p = p or os.path.join(q, x)
        if not p: return None, None, None
        t = '\n'.join(read(p)[0]); m = re.search(r'^//\s*Leaf:\s*(\S+)', t, re.M)
        return p, (m[1] if m else None), os.path.basename(p)
    kinds = defaultdict(list); chk = []
    for f in FS:
        if not f.test: continue
        p, sym, stem = leaf(f); code = '\n'.join(' '.join(L.toks) if L.pp is None else L.raw for L in f.b if L.toks); tags = []
        if any(L.pp == 'include' and re.search(r'compiled/|\.cpp', L.raw) for L in f.b): tags.append('INCLUDES A SOURCE')
        links = False
        if sym and sym.startswith('?') and re.search(re.escape(sym) + r'(?![\w@?$])', code): links = True; tags.append('links by symbol' + (' (/alternatename)' if re.search(r'alternatename:[^"]*' + re.escape(sym), code) else ''))
        cn = None
        if sym:
            m = re.match(r'\?\?([01])(\w+)@|\?(?:\?\$)?(\w+)@(\w+)?@', sym)
            if m: cn = ('%s :: %s%s' % (m[2], '~ ' if m[1] == '1' else '', m[2])) if m[1] else ('%s :: %s' % (m[4], m[3]) if m[4] else m[3])
            elif re.match(r'\w+$', sym): cn = sym
        if cn:
            if re.search(r'(?<!\w)' + re.escape(cn) + r'(?: <[^;{}]*?>)? \([^;{}]*\)(?: const)?(?: :[^;{}]*)?\s*\{', code.replace('\n', ' ')): tags.append('DEFINES A COPY of ' + cn.replace(' ', ''))
            elif not links and re.search(r'(?<!\w)' + re.escape(cn.split(' ')[-1]) + r' \(', code): links = True; tags.append('calls it by its C++ name (extern)')
        if not links and not tags: tags.append('!! NO LINK to the row found' + ('' if sym else ' (no Leaf line)'))
        cats = {c for c in f.cat.values()}
        tags.append('new' if f.isnew else 'only names, includes, comments changed' if not cats & {'top', 'added'} else 'code changed')
        kinds[', '.join(tags)].append(f)
        a = [i for i, L in enumerate(f.a) if L.pp is None and CHECKWORD.search(L.raw.split('//')[0])]; b = [i for i, L in enumerate(f.b) if L.pp is None and CHECKWORD.search(L.raw.split('//')[0])]
        ta, tb = Counter(f.a[i].toks for i in a), Counter(f.b[i].toks for i in b)
        if ta != tb: chk.append('%s %d->%d (gone %d, new %d)' % (f.s, len(a), len(b), sum((ta - tb).values()), sum((tb - ta).values())))
    for k, v in kinds.items(): P('  %s: %s' % (k, rows(v)))
    have = {f.addr for f in FS if f.test}; no = [f for f in FS if not f.test and not f.header and f.addr and f.addr not in have]
    if no: P('  source changed, test not in the stage: ' + rows(no))
    if chk: P('  lines with a check (old->new; gone and new ones are in full in 1 or 3): ' + '; '.join(chk))
    if sets:
        P(''); P('== SETS')
    fin = []
    for x in out:
        if isinstance(x, tuple): fin.extend(finish(x[0], '4'))
        else: fin.append(x)
    for k, v in sorted(sets.items(), key=lambda kv: int(kv[1][3:])): fin.append('%s: %s' % (v, ' '.join(sorted(k))))
    # ---------------------------------------------------------------- account
    ok = not double
    perfile = Counter((r, sg) for r, sg, i in done)
    for f in FS:
        if perfile[f.rel, '-'] != f.cm or perfile[f.rel, '+'] != f.cp: ok = False; fin.append('STOP %s: shown -%d +%d, plain diff -%d +%d' % (f.rel, perfile[f.rel, '-'], perfile[f.rel, '+'], f.cm, f.cp))
    if double: fin.append('STOP counted twice: %s' % double[:5])
    def acc(sg):
        nonlocal ok
        s = sum(SUM[sg].values()); ok = ok and s == IND[sg]
        return '%d %s %d (%s)' % (IND[sg], '=' if s == IND[sg] else '!=', s, ' + '.join('part %s: %d' % (g, SUM[sg][g]) for g in '123456' if SUM[sg][g]) or '0')
    a, b = acc('-'), acc('+')
    fin.append('ACCOUNT removed %s, added %s' % (a, b))
    if not ok: fin.append('STOP the account does not match: do not trust this output')
    fin.append('END' if ok else 'STOP')
    sys.stdout.reconfigure(encoding='utf-8', errors='backslashreplace', newline='\n')
    sys.stdout.write('\n'.join(fin) + '\n')
    return 0 if ok else 1
if __name__ == '__main__':
    try: rc = main()
    except (Exception, SystemExit) as e:
        if isinstance(e, SystemExit) and str(e).startswith('readaid.py'): raise
        import traceback
        traceback.print_exc(); print('STOP the tool failed, no result: %s' % e); rc = 1
    sys.exit(rc)
