"""base.py: the inputs, once (paths by the scratchpad S)."""
import csv, collections, glob, os, re, functools, subprocess
S = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad'
W = S + '/wt_gen'; ME = S + '/research/RS1'; INC = W + '/rebuild/include'
rd = lambda p: list(csv.DictReader(open(p, encoding='utf-8'), delimiter='\t', quoting=3))
@functools.lru_cache(None)
def src(o):
    f = sorted(glob.glob(f'{W}/rebuild/src/compiled/{o[:2]}/{o[2:4]}/*_{o}.cpp'))
    f = [x for x in f if not x.endswith('_test.cpp')]
    return f[0] if f else None
def scope(n):
    """class path inside a mangled name, outermost first; None when it is no plain nested name"""
    m = re.match(r'\?\?_?[0-9A-Z]', n) or re.match(r'\?\w+@', n)
    if not m: return None
    r = n[m.end():].split('@@')[0]
    return '::'.join(reversed(r.split('@'))) if '$' not in r else None
def method(n):
    m = re.match(r'(\?\?_?[0-9A-Z])', n) or re.match(r'\?(\w+)@', n)
    return m.group(1) if m else n
def tail(n):
    """calling form after the class, without the access letter"""
    m = re.match(r'\?\??\w+?@.*?@@([A-Z])(.*)$', n)
    return m.group(2) if m else ''
_und = {}
def undname(names):
    todo = [n for n in names if n not in _und]
    if todo:
        r = subprocess.run(['llvm-undname'], input='\n'.join(todo) + '\n', capture_output=True, text=True).stdout.split('\n')
        r = [x for x in r if x]; it = iter(r)
        for a in it: _und[a] = next(it)
    return _und
