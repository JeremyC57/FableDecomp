"""cxx.py: a small reader for the row sources (stdlib only). It blanks comments, strings and preprocessor lines (same length, so offsets
stay valid) and returns every class body with its full scope path. Not a C++ front end: what it cannot place it does not return."""
import re

def blank(s, keep_pp=False):
    out = list(s); i = 0; n = len(s); bol = True
    def wipe(a, b):
        for k in range(a, b):
            if out[k] != '\n': out[k] = ' '
    while i < n:
        c = s[i]
        if s.startswith('//', i):
            j = i
            while True:
                j = s.find('\n', j); j = n if j < 0 else j
                if j < n and s[j-1] == '\\': j += 1; continue
                break
            wipe(i, j); i = j; continue
        if s.startswith('/*', i):
            j = s.find('*/', i + 2); j = n if j < 0 else j + 2; wipe(i, j); i = j; continue
        if c in '"\'':
            j = i + 1
            while j < n and s[j] != c and s[j] != '\n': j += 2 if s[j] == '\\' else 1
            j = min(n, j + 1); wipe(i + 1, max(i + 1, j - 1)); i = j; bol = False; continue
        if c == '#' and bol and not keep_pp:
            j = i
            while True:
                j = s.find('\n', j); j = n if j < 0 else j
                if j < n and (s[j-1] == '\\' or s[j-2:j] == '\\\r'): j += 1; continue
                break
            wipe(i, j); i = j; continue
        if c == '\n': bol = True
        elif not c.isspace(): bol = False
        i += 1
    return ''.join(out)

HEAD = re.compile(r'(template\s*<[^{};]*>\s*)?\b(class|struct|union)\b((?:\s+(?:__declspec\s*\([^)]*\)(?:\s*\))?|FABLE_\w+|_\w+_API))*)\s+((?:\w+\s*::\s*)*\w+(?:\s*<[^{};]*?>)?)\s*(?::(?!:)([^{};]*))?$')
NS = re.compile(r'\bnamespace(?:\s+(\w+))?\s*$')

def classes(b):
    """[dict(path, key, name, bases, open, close, start, tmpl)] of every class body in blanked text b"""
    out = []; stack = []; last = 0
    for m in re.finditer(r'[{};]', b):
        i = m.start(); c = b[i]
        if c == '{':
            h = b[last:i]
            x = NS.search(h)
            if x: stack.append(('ns', x.group(1) or '', None))
            elif re.search(r'\bextern\s*"[^"]*"\s*$', h): stack.append(('ns', None, None))
            else:
                h2 = re.sub(r'\b(public|private|protected)\s*:(?!:)', lambda q: ' ' * len(q.group(0)), h)
                y = HEAD.search(h2.rstrip())
                if y and '(' not in y.group(0).replace(y.group(3) or '', '').split(':')[0]:
                    nm = re.sub(r'\s+', '', y.group(4))
                    d = dict(name=nm, key=y.group(2), bases=(y.group(5) or '').strip(), open=i, close=None, start=last + y.start(),
                             tmpl=bool(y.group(1)) or bool(re.search(r'template\s*<[^{};]*>\s*$', h2[:y.start()])), up=[t[1] for t in stack if t[0] in ('ns', 'cl') and t[1]], infn=any(t[0] == 'x' for t in stack))
                    d['path'] = '::'.join(d['up'] + [nm]); out.append(d); stack.append(('cl', nm, d))
                else: stack.append(('x', None, None))
        elif c == '}':
            if stack:
                k = stack.pop()
                if k[2] is not None: k[2]['close'] = i
        last = i + 1
    return [d for d in out if d['close'] is not None]

def members(b, d):
    """member declarations of the class body, nested bodies skipped: [(start, end, text)] with end after the `;` or the body"""
    out = []; i = d['open'] + 1; st = i; dep = par = 0
    while i < d['close']:
        c = b[i]
        if c == '(': par += 1
        elif c == ')': par -= 1
        elif c == '{': dep += 1
        elif c == '}':
            dep -= 1
            if dep == 0 and par == 0:
                h = b[st:i]
                if not re.match(r'\s*(class|struct|union|enum|typedef)\b', re.sub(r'\b(public|private|protected)\s*:(?!:)', '', h)):
                    out.append((st, i + 1, b[st:i + 1])); st = i + 1
        elif c == ';' and dep == 0 and par == 0:
            out.append((st, i + 1, b[st:i + 1])); st = i + 1
        elif c == ':' and dep == 0 and par == 0 and re.search(r'\b(public|private|protected)\s*$', b[st:i]): st = i + 1
        i += 1
    res = []
    for a, e, t in out:
        k = len(t) - len(t.lstrip()); res.append((a + k, e, t[k:]))
    return res
