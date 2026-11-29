#!/usr/bin/env python3
"""r1reason484.py <batch>: after pending484.py, rewrite finalize484's B-nobase clause in each pending row's reason to what the row really
did (R484-2 empty model: sizeof 1 -> sizeof(base), no field dropped; R484-3 / R484-4: which extra drop), so a flipped verdict carries a
true statement. Run once (the clause is matched verbatim)."""
import csv, sys, os
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); B = A + '/batches/' + sys.argv[1] + '/'
OLD = "route B-nobase (R483-1: the row's local model had no base and modelled the base's bytes itself; it now derives from the shared base header under a landed opt-in and drops exactly those fields, clang record layout equal for every kept field and sizeof equal;"
cat = {r['address']: r for r in csv.DictReader(open(B + 'CATEGORY.tsv'), delimiter='\t')}
def txt(a):
    c = cat[a]; d = c['detail']
    if c['verdict'] == 'EMPTY_MODEL_OK':
        return "route B-nobase, R484-2 variant (the row's HEAD local model is an EMPTY class, sizeof 1, modelling no bytes; it now derives from the shared base header under a landed opt-in, sizeof becomes sizeof(base); no field dropped; no new vftable slot, the override at the retail slot;"
    parts = []
    if 'placeholder-virtuals-dropped' in d: parts.append("its stand-in placeholder virtual(s) giving it the vfptr are dropped (R484-4, named nowhere else in the row)")
    if 'unused-pad-straddle-split' in d: parts.append("an unused pad array that straddled sizeof(base) is dropped and the model re-padded from sizeof(base) to its first kept field (R484-3)")
    return ("route B-nobase (R483-1 with %s: the row's local model had no base and modelled the base's bytes itself; it now derives from the shared base header under a landed opt-in and drops the fields below sizeof(base); clang record layout equal for every kept field and sizeof equal; no new vftable slot;" % '; '.join(parts))
L = [l.rstrip('\n').split('\t') for l in open(B + 'RESULTS.tsv')]; n = 0
for r in L[1:]:
    if OLD in r[4]: r[4] = r[4].replace(OLD, txt(r[0])); n += 1
open(B + 'RESULTS.tsv', 'w').write('\n'.join('\t'.join(x) for x in L) + '\n'); print('rewritten', n)
