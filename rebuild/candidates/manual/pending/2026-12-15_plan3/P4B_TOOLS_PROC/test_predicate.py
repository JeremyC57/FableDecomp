#!/usr/bin/env python3
"""test_predicate.py LINES.tsv : naming_status's shared line and datum checks (proc_anchor_line, proc_anchor_datum), run from a tree root
with the patches applied. The positive is the generator's SClockTurnAnim line (0x0121ED40). Each negative changes exactly ONE condition of
it (a field of the line, or one entry of a copy of the PDB proc lists, marked synthetic) and must be rejected for that condition, printed.
Real negatives: REACTION_MANAGER_DEF_INSTANTIATION_NAME (X in 33 Ego_r objects), EASY_KEY's datum at the tip (the stand-in spelling still there).
Last line PREDICATE_PASS / PREDICATE_FAIL."""
import copy, sys, collections
sys.path.insert(0, 'tools/decomp_pipeline'); sys.dont_write_bytecode = True
import naming_status as NS
L = {l.split('\t')[0]: l.split('\t') for l in open(sys.argv[1], encoding='utf-8').read().splitlines()[1:] if l.strip()}
ent = NS.landed_rows(); procs = NS.init_procs()
by = NS.table_spellings(open('rebuild/oracles/reloc_bindings.tsv', encoding='utf-8', errors='replace').read())
bound = collections.defaultdict(set)
for t, sps in by.items():
    for s, cs in sps.items():
        if NS._DATA_SYM.match(s):
            for c in cs: bound[c].add(t)
fail = 0
def case(name, x, want, pr=None):
    global fail
    r, X, ds, why = NS.proc_anchor_line(x, ent, pr or procs)
    ok = (why == '') if want == '' else (want in why)
    print('%s  %-58s -> %s' % ('PASS' if ok else 'FAIL', name, why or 'accepted'))
    fail |= not ok
pos = L['0121ed40']
case('positive: SClockTurnAnim line (generator output)', pos, '')
def chg(i, v):
    y = list(pos); y[i] = v; return y
case('sha mismatch (row_sha1 field only)', chg(6, '0' * 40), 'row_sha1')
case('hash-stripped name differs (datum_symbol ?SClockTurnAnimX@?A0x@@..)', chg(5, pos[5].replace('?SClockTurnAnim@', '?SClockTurnAnimX@')), 'hash-stripped source name')
case('a hash in the datum symbol (not stripped)', chg(5, pos[5].replace('?A0x@', '?A0x8bfc7b6f@')), 'not a hash-stripped anonymous')
case('no anonymous scope in the datum symbol', chg(5, '?SClockTurnAnim@@3VCCharString@@A'), 'not a hash-stripped anonymous')
case('kind I (an old-style file-static line)', chg(1, 'I'), 'kind I is not P')
case('a row that is not landed', chg(0, '0121ed41'), 'not a landed row')
case('the line names another Ego_r object', chg(2, 'release\\tc_look.obj'), 'Ego_r object is')
# synthetic PDB fixtures: one entry changed in a copy of the proc lists
p2 = copy.deepcopy(procs); p2['egor']['SClockTurnAnim'] = p2['egor']['SClockTurnAnim'] + [('release\\tc_look.obj', "`anonymous namespace'::")]
case('X in two objects (synthetic: a 2nd Ego_r object)', pos, 'X in 2 Ego_r objects', p2)
p3 = copy.deepcopy(procs); p3['fablewin']['SClockTurnAnim'] = [('debug\\tc_clock2.obj', p3['fablewin']['SClockTurnAnim'][0][1])]
case('basename mismatch (synthetic: FableWin object renamed; line follows)', chg(4, 'debug\\tc_clock2.obj'), 'basename mismatch', p3)
p4 = copy.deepcopy(procs); p4['egor']['SClockTurnAnim'] = [(p4['egor']['SClockTurnAnim'][0][0], '')]
case('proc not in the anonymous namespace (synthetic)', pos, 'not the anonymous namespace', p4)
y = ['0121a050', 'P', 'release\\global_console.obj', 'REACTION_MANAGER_DEF_INSTANTIATION_NAME', 'debug\\global_console.obj',
     '?REACTION_MANAGER_DEF_INSTANTIATION_NAME@?A0x@@3VCCharString@@A', NS.row_sha1(ent['0121a050']['Source']), 'real negative']
case('X in two objects (real: REACTION_MANAGER_DEF_INSTANTIATION_NAME)', y, 'Ego_r objects')
# the datum-level check
def dcase(name, r, ds, b, want):
    global fail
    d, why = NS.proc_anchor_datum(r, ds, b, bound.get(r, set()))
    ok = (why == '' and d) if want == '' else (want in why)
    print('%s  %-58s -> %s' % ('PASS' if ok else 'FAIL', name, why or ('datum ' + d)))
    fail |= not ok
dcase('datum positive: SClockTurnAnim at the tip (0x013BAD3C)', '0121ed40', pos[5], by, '')
dcase('another spelling at the address (real: EASY_KEY at the tip)', '0121a790', L['0121a790'][5], by, 'another spelling at 013b8af8')
b2 = copy.deepcopy(by); b2['013bad3c']['?g_AutoTinyThunkObject_013bad3c@@3UAutoTinyThunkTarget@@A'].add('01229a00')
dcase('another spelling at the address (synthetic: SClockTurnAnim + a stand-in)', '0121ed40', pos[5], b2, 'another spelling at 013bad3c')
print('PREDICATE_PASS' if not fail else 'PREDICATE_FAIL')
sys.exit(1 if fail else 0)
