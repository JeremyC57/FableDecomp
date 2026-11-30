#!/usr/bin/env python3
"""mkunit14.py <unit> <paydir> <reason> <addr>=<new_src>=<old_self>=<new_self> ...: a land_scripted run dir UNITS/<unit>/ (rows/, orig/,
head/payload.json, rows.txt, RESULTS.tsv, UNITS.tsv, SELF_SYMBOLS.tsv). orig/ = the repo's landed source and test now (checked equal to
the HEAD payload's source); head/payload.json = the HEAD payloads. Tests unchanged (none written). No bytes. Repo root."""
import sys, os, json, shutil, re
A = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentNF524'
unit, P, reason = sys.argv[1:4]; D = f'{A}/UNITS/{unit}'
for s in ('rows', 'orig', 'head'): os.makedirs(f'{D}/{s}', exist_ok=True)
ps = open('rebuild/build_candidates.ps1', encoding='utf-8-sig').read(); ent = {}
for blk in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}", ps, re.S):
    kv = dict(re.findall(r"(\w+) = '([^']*)'", blk))
    if 'Address' in kv: ent[kv['Address'].lower()] = kv
heads, res, units, ss, rows = [], [], [], [], []
for arg in sys.argv[4:]:
    a, src, old, new = arg.split('=')
    e = ent[a]; s = 'rebuild/src/compiled/' + e['Source']
    h = json.load(open(f'{P}/head/{a}/payload.json'))['result']['authored'][0]
    assert h['source_cpp'] == open(s, encoding='utf-8').read(), 'stale ' + a
    shutil.copy(s, f'{D}/orig/{a}.cpp')
    if e.get('TestSource'): shutil.copy('rebuild/tests/' + e['TestSource'], f'{D}/orig/{a}_test.cpp')
    shutil.copy(src, f'{D}/rows/{a}.cpp'); heads.append(h); rows.append(a)
    res.append((a, 'ACCEPT', old, new, reason)); units.append((a, unit)); ss.append((a, new, 'RELOCATION_MATCH' if 'MATCH' not in a else '', new))
json.dump({'result': {'authored': heads}}, open(f'{D}/head/payload.json', 'w'))
open(f'{D}/rows.txt', 'w').write(''.join(r + '\n' for r in rows))
open(f'{D}/RESULTS.tsv', 'w').write('address\tverdict\told\tnew\treason\n' + ''.join('\t'.join(r) + '\n' for r in res))
open(f'{D}/UNITS.tsv', 'w').write('address\tunit\n' + ''.join('\t'.join(r) + '\n' for r in units))
open(f'{D}/SELF_SYMBOLS.tsv', 'w').write('address\tsymbol\tstatus\tleaf_given\n' + ''.join('\t'.join(r) + '\n' for r in ss))
print(D, len(rows))
