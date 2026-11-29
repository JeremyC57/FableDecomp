#!/usr/bin/env python3
"""health.py <alone vc.tsv> <out.tsv>: classify each FAIL of alone.py by its first error (reason), and print the counts.
Reasons: CONTRACT_OPTIN (the header's own `#error`: an opt-in or prerequisite macro it states, or an opt-in that needs another),
MISSING_INCLUDE (C1083 / file not found), UNDECLARED_TYPE (a type / identifier the header uses but neither declares nor includes:
C2146 C2501 C2061 C2065 C2143 C2062 C2059 C2504 C2027 C2079 C2039 C2653 C2988 C2955 C2440...), STATIC_ASSERT (a FABLE_STATIC_ASSERT
typedef with a negative size, C2118 / C2148), REDEFINITION (C2011 C2084 C2371 C2086), TIMEOUT, OTHER. Pure text; python3 -I -B."""
import sys, re, collections
rows = [l.rstrip('\n').split('\t') for l in open(sys.argv[1])][1:]
def reason(e):
    if e.startswith('CPP_ERROR'):
        return 'MISSING_INCLUDE' if 'file not found' in e else 'CONTRACT_OPTIN'
    if 'TIMEOUT' in e: return 'TIMEOUT'
    m = re.search(r'error (C\d+)', e); c = m.group(1) if m else '?'
    if c in ('C1083',): return 'MISSING_INCLUDE'
    if c in ('C1189',): return 'CONTRACT_OPTIN'
    if c in ('C2118', 'C2148') or 'fable_static_assert' in e: return 'STATIC_ASSERT'
    if c in ('C2011', 'C2084', 'C2371', 'C2086', 'C2556', 'C2373'): return 'REDEFINITION'
    if c in ('C2146', 'C2501', 'C2061', 'C2065', 'C2143', 'C2062', 'C2059', 'C2504', 'C2027', 'C2079', 'C2039', 'C2653', 'C2988',
             'C2955', 'C2027', 'C2071', 'C2238', 'C2068', 'C2433', 'C2228', 'C2512', 'C2903', 'C2899', 'C2917', 'C2913', 'C2989',
             'C2265', 'C2275', 'C3861', 'C2602', 'C2614', 'C2758', 'C2500', 'C2036', 'C2037', 'C2440', 'C2664', 'C2660', 'C2662', 'C2248'):
        return 'UNDECLARED_TYPE'
    return 'OTHER:' + c
cnt = collections.Counter(); out = open(sys.argv[2], 'w'); out.write('header\treason\tfirst_error\n')
for r in rows:
    if r[1] != 'FAIL': continue
    e = re.sub(r'^.*?[\\/]include[\\/]', '', r[3].split(' || ')[0])
    k = reason(r[3].split(' || ')[0]); cnt[k] += 1; out.write(f'{r[0]}\t{k}\t{e[:240]}\n')
print('total', len(rows), 'fail', sum(cnt.values()))
for k, v in cnt.most_common(): print(f'{v}\t{k}')
