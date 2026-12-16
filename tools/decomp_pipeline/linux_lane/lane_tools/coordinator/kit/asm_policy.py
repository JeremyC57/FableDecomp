#!/usr/bin/env python3
"""asm_policy.py (N1_TOOLS4, FINDINGS 2026-12-16): the shared gate's step 1 test for `__asm` / `naked` / `_emit` in a staged file.

  asm_policy.py [--root DIR] PATH...     exit 0 when every PATH passes; otherwise print `PATH:LINE: reason` and exit 1

The rule is docs/pipeline/ASM_RULES.md:
  * A row source, a behaviour test, or any file outside rebuild/include/ (rule 5): the text `__asm`, `naked` or `_emit` anywhere,
    comments included, stops. This is the same `grep -nE '__asm|\\bnaked\\b|\\b_emit\\b'` step 1 always ran, unchanged.
  * A shared header (rebuild/include/**): comments are not code, so a comment-only mention passes (the S2_CPL case,
    engine/CEngineInternalPrimitiveBase.h). Code that spells `__asm` or `naked` passes only as an ASM_RULES helper header (rule 3.2 and
    "Whole-function asm helpers"):
      1. no `_emit` token anywhere in the file;
      2. a `// Retail-asm-helper: <Name>` line;
      3. the helper-header evidence rule of tools/decomp_pipeline/crawl/purity.py (`_retail_asm(text, helper_header=True)`): a
         `// Retail-asm:` line citing a retail address and naming one instruction the asm contains; no `naked` and no `ret` unless a
         `// Retail-asm-function:` line proves a whole-function helper;
      4. a FABLE_PORTABLE twin: a preprocessor branch on FABLE_PORTABLE;
      5. every code line that spells `__asm` or `naked` sits in a branch that FABLE_PORTABLE switches off (`#ifndef FABLE_PORTABLE`,
         `#if !defined(FABLE_PORTABLE)`, or the `#else` of `#ifdef FABLE_PORTABLE` / `#if defined(FABLE_PORTABLE)`), so the portable
         build never sees it;
      6. a dual-path test in rebuild/tests/portable/ that includes the header.
A header with banned code that fails any of these stops, as before."""
import os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__))
BANNED_TEXT = re.compile(r'__asm|\bnaked\b|\b_emit\b')            # step 1's original grep -E, for rows, tests and other files
EMIT = re.compile(r'(?<![A-Za-z0-9_])_emit(?![A-Za-z0-9_])')
CODE_ASM = re.compile(r'__asm|\bnaked\b')
PORT = r'FABLE_PORTABLE'


def _purity(root):
    sys.path.insert(0, os.path.join(root, 'tools', 'decomp_pipeline', 'crawl'))
    import purity   # noqa: E402
    return purity


def strip_comments(text):
    """Comments and string literals blanked, line structure kept (so line numbers survive)."""
    out, i, n = [], 0, len(text)
    while i < n:
        c = text[i]
        if text.startswith('//', i):
            j = text.find('\n', i); j = n if j < 0 else j; out.append(' ' * (j - i)); i = j
        elif text.startswith('/*', i):
            j = text.find('*/', i + 2); j = n if j < 0 else j + 2; out.append(re.sub(r'[^\n]', ' ', text[i:j])); i = j
        elif c in '"\'':
            j = i + 1
            while j < n and text[j] != c and text[j] != '\n':
                j += 2 if text[j] == '\\' else 1
            j = min(j + 1, n); out.append(c + ' ' * max(0, j - i - 2) + (c if j - i >= 2 else '')); i = j
        else:
            out.append(c); i += 1
    return ''.join(out)


def _frame(cond):
    """The frame of `#if cond`: a plain or OR-ed `defined(FABLE_PORTABLE)` selects the first branch under FABLE_PORTABLE (so its #else is
    off); a plain or AND-ed `!defined(FABLE_PORTABLE)` makes the first branch off; anything else is unknown (None)."""
    c = re.sub(r'\s+', '', cond)
    c = re.sub(r'defined\(?(\w+)\)?', r'defined(\1)', c)
    pos, neg = 'defined(%s)' % PORT, '!defined(%s)' % PORT
    if c in (pos, PORT) or ('&&' not in c and pos in c.split('||')):
        return ['off_if_true', False]
    if c in (neg, '!' + PORT) or ('||' not in c and neg in c.split('&&')):
        return ['off_if_false', False]
    return None


def portable_off_lines(code):
    """Line numbers (1-based) of the code lines FABLE_PORTABLE switches off, by a stack of conditional frames.
    A frame is ('off_if_true', in_else) for #ifdef FABLE_PORTABLE / #if defined(FABLE_PORTABLE) [|| ...] (_frame),
    ('off_if_false', in_else) for #ifndef FABLE_PORTABLE / #if !defined(FABLE_PORTABLE) [&& ...], or None for any other condition (it
    neither switches off nor on). An #elif keeps an 'off_if_true' frame off (FABLE_PORTABLE took the first branch) and makes any other
    frame unknown."""
    off, stack = set(), []
    lines = code.split('\n')
    k = 0
    while k < len(lines):
        ln = lines[k]
        m = re.match(r'\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)$', ln)
        if m:
            full = ln
            while full.rstrip().endswith('\\') and k + 1 < len(lines):   # a continued conditional directive (a #define body is code)
                k += 1; full = full.rstrip()[:-1] + ' ' + lines[k]
            m = re.match(r'\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b(.*)$', full)
            kw, cond = m.group(1), m.group(2).strip()
            if kw == 'ifdef':
                stack.append(['off_if_true', False] if cond == PORT else None)
            elif kw == 'ifndef':
                stack.append(['off_if_false', False] if cond == PORT else None)
            elif kw == 'if':
                stack.append(_frame(cond))
            elif kw == 'elif':
                # after a branch FABLE_PORTABLE selects, every later branch is off under FABLE_PORTABLE; otherwise unknown
                if stack: stack[-1] = ['off_if_true', True] if (stack[-1] is not None and stack[-1][0] == 'off_if_true') else None
            elif kw == 'else':
                if stack and stack[-1] is not None: stack[-1][1] = True
            elif kw == 'endif':
                if stack: stack.pop()
            k += 1
            continue
        for f in stack:
            if f is None:
                continue
            kind, in_else = f
            if (kind == 'off_if_true' and in_else) or (kind == 'off_if_false' and not in_else):
                off.add(k + 1); break
        k += 1
    return off


def has_portable_branch(code):
    return re.search(r'^\s*#\s*(ifdef|ifndef)\s+FABLE_PORTABLE\b|^\s*#\s*(el)?if\b[^\n]*\bdefined\s*\(?\s*FABLE_PORTABLE\b', code, re.M) is not None


def dual_path_test(root, rel):
    """A rebuild/tests/portable/*.cpp that #includes the header (by its include path or its basename)."""
    inc = rel.split('rebuild/include/', 1)[1] if 'rebuild/include/' in rel else os.path.basename(rel)
    base = os.path.basename(rel)
    tdir = os.path.join(root, 'rebuild', 'tests', 'portable')
    for dp, _, fs in os.walk(tdir):
        for f in fs:
            if not f.endswith(('.cpp', '.h')):
                continue
            try:
                t = open(os.path.join(dp, f), encoding='utf-8', errors='replace').read()
            except OSError:
                continue
            for m in re.finditer(r'#\s*include\s*["<]([^">]+)[">]', t):
                p = m.group(1)
                if p == inc or p.endswith('/' + inc) or os.path.basename(p) == base:
                    return os.path.join(dp, f)
    return None


def check(path, root, purity=None):
    """[] when the file passes, else a list of 'LINE: reason' strings."""
    rel = os.path.relpath(os.path.abspath(path), root).replace(os.sep, '/')
    text = open(path, encoding='utf-8', errors='replace').read()
    lines = text.split('\n')
    if not rel.startswith('rebuild/include/'):
        return ['%d: banned text (row source / test / non-header): %s' % (i + 1, l.strip()[:120])
                for i, l in enumerate(lines) if BANNED_TEXT.search(l)]
    code = strip_comments(text)
    hits = [i + 1 for i, l in enumerate(code.split('\n')) if CODE_ASM.search(l) or EMIT.search(l)]
    if not hits:
        return []                                                    # comment-only mention in a shared header
    bad = []
    if EMIT.search(text):
        bad.append('%d: _emit in a shared header (an oracle bake, never reconstruction)' % next(
            i + 1 for i, l in enumerate(lines) if EMIT.search(l)))
    if '// Retail-asm-helper:' not in text:
        bad.append('%d: asm code in a shared header with no `// Retail-asm-helper:` line' % hits[0])
    purity = purity or _purity(root)
    if not purity._retail_asm(text, helper_header=True):
        bad.append('%d: helper-header evidence rule fails (purity._retail_asm: `// Retail-asm:` address + instruction; no naked / ret '
                   'without `// Retail-asm-function:`)' % hits[0])
    if not has_portable_branch(code):
        bad.append('%d: no FABLE_PORTABLE twin (no preprocessor branch on FABLE_PORTABLE)' % hits[0])
    else:
        off = portable_off_lines(code)
        for h in hits:
            if h not in off:
                bad.append('%d: asm code outside the branch FABLE_PORTABLE switches off: %s' % (h, lines[h - 1].strip()[:120]))
    if not dual_path_test(root, rel):
        bad.append('%d: no dual-path test in rebuild/tests/portable/ includes this header' % hits[0])
    return bad


def main(argv):
    root = os.getcwd()
    if argv[:1] == ['--root']:
        root = os.path.abspath(argv[1]); argv = argv[2:]
    if not argv:
        print(__doc__); return 2
    fails = 0
    pur = None
    for p in argv:
        try:
            r = check(p, root, pur)
        except FileNotFoundError as e:
            print('%s: %s' % (p, e)); fails += 1; continue
        for x in r:
            print('%s:%s' % (p, x))
        fails += bool(r)
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
