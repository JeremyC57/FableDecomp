#!/usr/bin/env python3
# portev.py WT ADDR NEWSYM OUTDIR : move a GetEvent row from CTCEntityEventsMethods onto CTCEntityEvents's const member template
import re, sys, os, glob
WT, A, NEW, OUT = sys.argv[1:5]
src = glob.glob(f'{WT}/rebuild/src/compiled/00/{A[2:4]}/*_{A}.cpp')[0]
t = open(src, newline='').read(); nl = '\r\n' if '\r\n' in t else '\n'
L = t.split(nl)
ss = [i for i, l in enumerate(L) if l.startswith('struct CTCEntityEventsMethods')]; assert len(ss) == 1
se = ss[0]
while L[se] != '};': se += 1
body = '\n'.join(L[ss[0]:se+1]); assert 'GetEvents() const { return *(const CEventList*)Events; }' in body, body
assert body.count('\n') == 3, body   # GetEvents + GetEvent only
helper = ['// the event list over the flattened layout',
          'static inline const CEventList& GetEventList(const CTCEntityEvents& events) { return *(const CEventList*)events.Events; }']
out = L[:ss[0]] + helper + L[se+1:]
r = []
for l in out:
    if l.startswith('#include "engine/CTCEntityEvents.h"'): r.append('#define FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL')
    l = l.replace('CTCEntityEventsMethods::GetEvent', 'CTCEntityEvents::GetEvent')
    l = l.replace('GetEvents().rbegin()', 'GetEventList(*this).rbegin()').replace('GetEvents().rend()', 'GetEventList(*this).rend()')
    if re.match(r'template bool CTCEntityEvents::GetEvent<', l):
        assert l.rstrip().endswith(') const;') or l.rstrip().endswith(');'), l
        if not l.rstrip().endswith(') const;'): l = l.rstrip()[:-1] + ' const;'
    r.append(l)
t2 = nl.join(r)
assert 'CTCEntityEventsMethods' not in re.sub(r'//.*', '', t2)
assert 'GetEvents()' not in re.sub(r'//.*', '', t2)
note = ('// Name fix (P4A round 23, GetEvent unit): the member template is CTCEntityEvents\'s own (header opt-in' + nl +
        '//   FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL, the agentNF5 route of 0x0096BAC0), was the derived stand-in CTCEntityEventsMethods; the event' + nl +
        '//   list is read through the same file-local GetEventList helper.')
lines = t2.split(nl)
li = [i for i, l in enumerate(lines) if l.startswith('// Leaf:')]
if li: lines[li[0]] = '// Leaf: ' + NEW; lines.insert(li[0] + 1, note)
else: lines.insert(1, '// Leaf: ' + NEW); lines.insert(2, note)
open(os.path.join(OUT, os.path.basename(src)), 'w', newline='').write(nl.join(lines))
print(A, os.path.basename(src))
