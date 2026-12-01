#!/usr/bin/env python3
"""draft568.py <out dir> <addr...>: the F567-4 PlayAnimation unit drafts (NF568).
Binder rows: inside the row-local `class CCreatureAction_PlayAnimation` body, the 0x008424F0 constructor's first parameter
`CThingCreatureBase* x` (or `CThing* x`) becomes `CThingCreatureBase& x` (the Ego_r / FableWin spelling
??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N33JJ@Z), and every construction of the
class (`CCreatureAction_PlayAnimation(` / `CCreatureAction_PlayAnimation name(`) passes `*<first argument>` (PAV rows) or
`*reinterpret_cast<CThingCreatureBase*>(<first argument>)` (PAVCThing rows). A `// Naming (NF568, F567-4)` note goes after the header
comment block. Prints each edit; refuses a row where the counts are not as expected."""
import sys, re, os, glob
sys.path.insert(0, '/home/user/FableDecomp/tools/decomp_pipeline'); os.chdir('/home/user/FableDecomp')
import naming_status as ns
ent = ns.landed_rows(); out = sys.argv[1]; os.makedirs(out, exist_ok=True)
CLS = 'CCreatureAction_PlayAnimation'
def first_arg_span(t, i):
    """t[i] is just after '('; return (start, end) of the first top-level argument."""
    depth = 0; j = i; ins = None
    while j < len(t):
        c = t[j]
        if ins:
            if c == '\\': j += 2; continue
            if c == ins: ins = None
        elif c in '"\'': ins = c
        elif c in '([{': depth += 1
        elif c in ')]}':
            if depth == 0: return i, j
            depth -= 1
        elif c == ',' and depth == 0: return i, j
        j += 1
    raise SystemExit('unterminated')
for a in sys.argv[2:]:
    src = 'rebuild/src/compiled/' + ent[a]['Source']; t = open(src, encoding='utf-8').read(); log = []
    m = re.search(r'class CCreatureAction_PlayAnimation\s*:\s*public CCreatureActionBase\s*\{', t)
    body_end = t.index('};', m.end())
    body = t[m.end():body_end]
    dm = list(re.finditer(r'CCreatureAction_PlayAnimation\(\s*(CThingCreatureBase|CThing)\s*\*\s*(\w+)\s*,\s*const CCharString&', body))
    assert len(dm) == 1, (a, 'decl', len(dm))
    kind = 'PAVCThing' if dm[0].group(1) == 'CThing' else 'PAV'
    s, e = m.end() + dm[0].start(1), m.end() + dm[0].end(2)
    newdecl = 'CThingCreatureBase& ' + dm[0].group(2)
    log.append('decl: %r -> %r' % (t[s:e], newdecl))
    t = t[:s] + newdecl + t[e:]
    # constructions after the class body
    pos = t.index('};', m.end()) ; edits = []
    for c in re.finditer(r'\bCCreatureAction_PlayAnimation(\s+\w+)?\(', t):
        if c.start() < pos: continue
        pre = t[max(0, c.start() - 2):c.start()]
        if '::' in pre: continue
        fs, fe = first_arg_span(t, c.end())
        arg = t[fs:fe]
        if 'const CCharString' in t[c.end():c.end() + 200].split(')')[0]: continue   # a declaration, not a construction
        edits.append((fs, fe, arg))
    for fs, fe, arg in reversed(edits):
        a2 = arg.strip()
        new = ('*' + a2) if kind == 'PAV' else ('*reinterpret_cast<CThingCreatureBase*>(%s)' % a2)
        log.append('call: %r -> %r' % (arg, new))
        t = t[:fs] + t[fs:fe].replace(a2, new, 1) + t[fe:]
    if kind == 'PAVCThing' and not re.search(r'^class CThingCreatureBase\b', t, re.M):
        k = t.index('class CCreatureAction_PlayAnimation')
        t = t[:k] + 'class CThingCreatureBase;\n' + t[k:]; log.append('fwd: class CThingCreatureBase;')
    note = ('// Naming (NF568, F567-4): the PlayAnimation constructor 0x008424F0 binds its PDB spelling (Ego_r 0x0051CA00 + FableWin 0x01DDEED0)\n'
            '//   ??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N33JJ@Z (was the %s stand-in); the\n'
            '//   creature goes by reference as the PDB declares (R489-3).\n' % ('CThing*' if kind == 'PAVCThing' else 'pointer'))
    if kind == 'PAVCThing':
        note = note[:-1] + ' The argument is the brain\'s creature (Ego_r CAIBrain +0x18 `CThingAICreature* Creature`; FableWin\n' \
               '//   ?GetCreature@CAIStateGroupBase@@IBEAAVCThingAICreature@@XZ), a CThingCreatureBase: the row-local CThing* view is cast (R499-4 debt).\n'
    L = t.split('\n'); k = 0
    while k < len(L) and L[k].startswith('//'): k += 1
    t = '\n'.join(L[:k]) + '\n' + note + '\n'.join(L[k:])
    open('%s/%s.cpp' % (out, a), 'w', encoding='utf-8').write(t)
    print('##', a, kind, len(edits), 'constructions'); print('\n'.join('   ' + x for x in log))
