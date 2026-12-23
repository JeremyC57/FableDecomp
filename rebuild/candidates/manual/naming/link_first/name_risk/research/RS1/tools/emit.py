"""emit.py: EDITS.tsv, GROUPS.tsv, OPEN.tsv, PROVEN.tsv, FOR_OTHERS.tsv, TABLE_STATE.tsv from the proof in the patched tree (work/prove_tree.pkl) and the packing. Stops when the
counts do not add up to 6,501 lines and 683 tables."""
import sys, os; sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from account import *; import claims, json
use, ns, inc, dep, grp, dropped, pol = pickle.load(open(ME + '/work/pack.pkl', 'rb')); B = pickle.load(open(ME + '/work/batches.pkl', 'rb')); TR = pickle.load(open(ME + '/work/prove_tree.pkl', 'rb'))
VAR = pickle.load(open(ME + '/work/variant.pkl', 'rb')); H = claims.held(); FX = [l.rstrip('\n').split('\t') for l in open(ME + '/work/rowfix.tsv')]; FA = {q[0]: q for q in FX}
rel = lambda o: os.path.relpath(src(o), W); grpof = {o: b for b, l in B.items() for o in l}; USE = set(use)
bad = {o: ('not compiled in the patched tree' if o not in TR else judge(o, TR[o])) for o in use}; bad = {o: x for o, x in bad.items() if x}; assert not bad, bad
wr = lambda n, h, L: open(f'{ME}/{n}', 'w').write('\t'.join(h) + '\n' + ''.join('\t'.join(re.sub(r'[\t\r\n]+', ' ', str(x)) for x in l) + '\n' for l in L))
hd = lambda c: os.path.exists(f'{ME}/tree/rebuild/include/engine/{c}.h')
# ---- what stays: one cause per row
CAUSE = [
 ('OPEN_NAMES', lambda o, t: o in ('0061a420', '0061a500'), 'open', 'CTCInventoryQuests: 5 slots (005be119, 0061a170, 0061a1a0, 0061a1d0, 0061a220) have no name in any PDB set', 'a name for the 5 rows (header engine/CTCInventoryQuests.h, sibling CTCInventory* classes)'),
 ('OPEN_NAMES', lambda o, t: o in ('0064a450', '00656b1b'), 'open', 'CQuestInfoElementBar: slot function 006463ff has no proven name (landed name disagrees with the class)', 'settle the name of 006463ff, then declare the slots of blocks/VIRTUALS.tsv'),
 ('OPEN_NAMES', lambda o, t: o in ('004dc953', '004db0fc'), 'open', 'CTCCarriedActionUseBase slot 32 = 007ece60 has only the stand-in name vfunc_32, declared non-virtual', 'a name for 007ece60; then use engine/CTCCarriedActionUseBase.h'),
 ('OPEN_TABLE', lambda o, t: o in ('00c331a0', '00cd3f00', '00cd4330'), 'open', 'CScriptDefinitionManager: the listed table 012b4f84 belongs to an audio class; the other address 012c2648 ends before the listed length (its slot 3 is text)', 'find the table the constructor 00c331a0 stores, then set the right length'),
 ('OPEN_CONSCIOUS', lambda o, t: o in ('00d1e3e0', '00d68810', '00dc7100', '00dc72a0', '00df4610', '00df4be0', '00e0cff0', '00e16a80', '00e16c40', '00e386e0'), 'open', 'CIsThingConscious in the row: with the right table the object gains a copy of ??1CIsThingConscious (or ??_G) that differs from 00ef7ab0 / 00cddb10, because retail expanded ~CScriptThing in one and called it in the other; own function and table are right with engine/CPredicateBase.h without NOVTABLE (all but 00e386e0)', 'question 3'),
 ('HAND_RUNTIME', lambda o, t: 'CScriptThingRuntime' in t, 'hand', 'CScriptThingRuntime is a second view of CScriptThing: rename it to CScriptThing (tools/pre.py RT does it, own function stays byte-equal) and give the slots by engine/CScriptThingSlots.h; left: the new ??_GCScriptThing copy calls ~CScriptThing where 004ab170 expands it, so the class needs the inline destructor of 004ab170 without expanding it in the row', ''),
 ('HAND_SCRIPTMETHODS', lambda o, t: 'ScriptMethods' in t, 'hand', 'struct ScriptMethods is a second, fully declared view of CScriptThing: replace it by engine/CScriptThing.h (FABLE_RETAIL_NSCRIPT) with the inline copy the row needs, or rename it to CScriptThing', ''),
 ('HAND_CAMERA', lambda o, t: 'NCameraModes' in t and 'CScriptModule' in t, 'hand', 'use engine/NCameraModes_CScriptModuleBase.h (and _CScriptModuleFOVZoom / OpenChest / OpenGate / UseLamp) with the inline ~CScriptModuleBase { POwner = 0; PCameraManager = 0; } of rows 005ed210 / 00854310, the derived destructor left implicit, and no `new` of the abstract base; a declared-only destructor makes the ??_G copy differ', ''),
 ('HAND_DTOR_VIEW', lambda o, t: 'BaseDtor' in t or 'CScriptGameResourceObjectMovieBase' in t and o in ('006e7630', '00d22880'), 'hand', 'destructor-only view (CScriptGameResourceObjectBaseDtor / CBaseObjectDtor beside CBaseObject::b000): slot 0 becomes right only with the real virtual destructor of engine/CBaseObject.h and engine/CScriptGameResourceObject*.h, which changes what the compiler destroys at scope ends: port the row to the shared headers and match again', ''),
 ('HAND_PREDICATE', lambda o, t: 'CPredicate_And' in t or 'CIsThingAlive' in t, 'hand', 'use engine/CPredicateBase.h, engine/CIsThingAlive.h and engine/CPredicate_And.h; calls to the stand-in IsTrue() become operator()()', ''),
 ('HAND_SPAWNED', lambda o, t: 'CSpawnedFunc' in t, 'hand', 'use engine/CSpawnedFunc1.h with engine/CSpawnedFuncBase.h: 7 slots, the row declares 2', ''),
 ('HAND_SCRIPT_BASE', lambda o, t: '@NScript@@' in t, 'hand', 'the row declares the script class without its base (or with a base that has one stand-in slot): derive from engine/CEntityScriptBase.h, engine/CScriptBase.h or engine/CLevelScriptBase.h and declare the class\'s own slots as in blocks/VIRTUALS.tsv; the destructor stays implicit or inline as in the ??_G row of the class', ''),
 ('HAND_VIEW', lambda o, t: 'CScriptThing' in t, 'hand', 'a view under another name (CScriptThingInline, CScriptThing_Retail, CScriptThingParam, CScriptThingConstructorView) or the destructor slot of a local CScriptThing: use engine/CScriptThing.h', ''),
 ('HAND_ENGINE', lambda o, t: True, 'hand', '', '')]
rem = collections.defaultdict(lambda: [0, set()]); T = tstate()
def shut(s): return closed(s) and s['object'] in USE
for s in SL:
    if not shut(s): rem[s['object']][0] += 1; rem[s['object']][1].add(s['table'])
tst = {}
for t, (a, g, l) in T.items():
    l = sorted(set(l) | {o for o in (c['object'] for c in CP if c['table'] == t) if o not in USE}); tst[t] = l
    for o in l: rem[o][1].add(t)
def cause(o):
    t = ' '.join(sorted(rem[o][1]))
    c = next(c for c in CAUSE if c[1](o, t)); txt = c[3]
    if c[0] == 'HAND_ENGINE':
        cl = sorted({scope('?x@' + x[4:]) or x[4:40] for x in rem[o][1]}); hs = [x for x in (y.replace('::', '_') for y in cl) if hd(x)] + [y.split('::')[-1] for y in cl if not hd(y.replace('::', '_')) and hd(y.split('::')[-1])]
        txt = 'row model of %s lacks its virtual functions: ' % ', '.join(cl) + ('use engine/%s.h' % ', engine/'.join(x + '.h' if i < len(hs) - 1 else x for i, x in enumerate(hs)) if hs else 'no shared header of that name; declare them') + ' with the slots of blocks/VIRTUALS.tsv' + (' (table name @@6B@ of the row is retail\'s class in another scope)' if 0 else '')
    return c[0], c[2], txt, c[4]
E, O, HL = [], [], collections.Counter(); FO = []
for b in sorted(f for f in os.listdir(ME + '/blocks') if f.endswith('.h')): E.append(['G00_HEADERS', 'auto_header', f'rebuild/include/engine/{b}', 'new file', f'blocks/{b}', {'CScriptThingSlots.h': '01238c8c', 'CScriptGameResourceObjectScriptedThingBaseSlots.h': '0127094c'}.get(b, ''), 'same declarations as the shared class header; every slot read from Fable.exe', 0])
need = set().union(*dep.values())
for q in FX:
    h = q[0] in H; row = ['G00_NAMES' + ('_HELD_B' if h else ''), 'auto_respell', rel(q[0]) if src(q[0]) else q[0], q[1], q[2], q[0], q[3] + ('; wanted by rows of ' + ','.join(sorted({grpof[o] for o in use if q[0] in dep[o]})) if q[0] in need else '; no table of the list waits for it'), 0]
    E.append(row)
    if h: FO.append([q[0], H[q[0]][0], 'proven name ' + q[2] + ' (was ' + q[1] + '; ' + q[3] + ')' + ('; rows waiting for it: ' + ' '.join(o for o in use if q[0] in dep[o]) if q[0] in need else '')])
ops = lambda o: ', '.join(dict.fromkeys(x[0] + (' ' + x[1].split('::')[-1] if x[0][0] in 'CF' else '') for x in P[o][0]))
SO = collections.defaultdict(list); [SO[s['object']].append(s) for s in SL if shut(s)]
for b, l in B.items():
    for o in l:
        s0 = SO[o]; tb = [t[4:-5] for t, st, *x in TR[o]['tables'] if st in ('right', 'not emitted', 'improved')]
        E.append([b, 'auto_patch', rel(o), s0[0]['name_used'] if s0 else 'table too short: ' + ', '.join(tb), f'patches/{b}/{o}.diff', ' '.join(dict.fromkeys(s['retail_address'] for s in s0)), 'cl 13.10.3077 in the patched tree: own function equal to Fable.exe, tables right: ' + ', '.join(tb) + '; edit: ' + ops(o), len(s0)])
        if o in H: FO.append([o, H[o][0], f'proven patch patches/{b}/{o}.diff closes {len(s0)} slots of ' + ', '.join(tb)])
for o in sorted(rem):
    c, m, txt, what = cause(o); n = rem[o][0]; ev = 'tables ' + ', '.join(sorted(x[4:-5] for x in rem[o][1])); HL[m] += n
    if o in H: FO.append([o, H[o][0], c + ': ' + txt])
    if R.get(o) and o not in USE and judge(o, R[o]): ev += '; the edit by script fails: ' + judge(o, R[o])[:200]
    if o in USE: ev += '; rest after the patch of ' + grpof[o]
    if m == 'open': O.append([o, rel(o), n, ev, txt, what])
    else: E.append([c, 'hand', rel(o), '', txt, '', ev, n])
auto = sum(x[7] for x in E if x[1] == 'auto_patch'); hand = sum(x[7] for x in E if x[1] == 'hand'); opn = sum(x[2] for x in O)
assert auto + hand + opn == 6501 == len(SL), (auto, hand, opn)
ts = []; tc = collections.Counter()
for t, l in sorted(tst.items()):
    st = 'auto' if not l and T[t][0] else 'open' if any(cause(o)[1] == 'open' for o in l) else 'hand' if l else 'no wrong copy'; tc[st] += 1; ts.append([t, st, T[t][0], len(l), ' '.join(l), ' '.join(sorted({cause(o)[0] for o in l}))])
assert sum(tc.values()) == 683, tc
wr('EDITS.tsv', ['group', 'method', 'file_or_row', 'old', 'new', 'retail_address', 'evidence', 'closes'], E)
wr('OPEN.tsv', ['row', 'file', 'closes', 'tables', 'reason', 'what_would_settle_it'], O)
wr('TABLE_STATE.tsv', ['table', 'state', 'rows_with_a_wrong_copy', 'rows_left', 'rows', 'cause'], ts)
wr('FOR_OTHERS.tsv', ['row', 'account', 'finding'], FO)
PV = []
G6 = pickle.load(open(ME + '/work/gate6_class.pkl', 'rb')) if os.path.exists(ME + '/work/gate6_class.pkl') else {}
for o in sorted(set(R) | {x for k, v in inc.items() if k in USE for x in v}):
    v = TR[o] if o in TR else R[o]; j = judge(o, v); u = o in USE; f = lambda k: ', '.join(t[4:-5] for t, st, *x in v['tables'] if st in k) if 'tables' in v else ''
    PV.append([o, rel(o), grpof.get(o, 'recompiled: includes ' + ','.join(k for k in inc if o in inc[k] and k in USE) if any(o in inc[k] for k in inc if k in USE) else 'no patch (closes nothing)' if not j else 'hand'), v['compiled'], v.get('code', v.get('why', '')), f(('right',)), f(('not emitted',)), '; '.join(f'{t[4:-5]} {st} {w}' for t, st, w, *x in v.get('tables', []) if st in ('unchanged', 'improved', 'wrong')),
        '; '.join(f'{n} {k}: {x}' for n, k, x in v.get('copies', [])), 'proven' if not j else 'fails: ' + j, len(SO[o]) if u else 0, ' '.join(sorted(dep.get(o, ()))), ':'.join(H[o][:1]) if o in H else '', G6.get(o, '') if u else ''])
wr('PROVEN.tsv', ['row', 'file', 'group', 'compiled', 'own_function_against_retail', 'tables_right', 'tables_gone_as_wanted', 'tables_left', 'function_copies_added_or_changed', 'verdict', 'closes', 'names_first', 'held_by', 'gate_step_6'], PV)
cum = 0; G = []; tot = 6501
RISK = {'RESLOT': 'own bytes proven; `typedef long E...` became the enum, so a call with a bare number needs the cast (done where cl asked)', 'PREDICATE': 'own bytes proven; NOVTABLE only where retail stores no base table (2 rows go without); the rows gain a 1-byte copy of ??1CPredicateBase@NScript@@UAE@XZ: gate step 5 refuses it until tools/land_check_two_emitters.diff is in; VT_GONE.tsv lines go into the kit (step6.sh write does it)', 'INSERT': 'none seen: a declaration at the end of the class body moves no slot and no member', 'FILL': 'whether the destructor is declared or implicit changes bytes: take the patch as it is', 'HELD_B': 'as the group of the same edit'}
nm = {q[0] for q in FX}; G.append([0, 'G00_HEADERS', 'auto_header', 0, '0.0', 3, 0, 'none: new files, nobody includes them yet', '', 'first of all'])
fr = [q for q in FX if q[0] not in H]; hl = [q for q in FX if q[0] in H]
G.append([1, 'G00_NAMES', 'auto_respell', 0, '0.0', len(fr), len(fr), 'name only; 75 of the 124 names stand in tables of the patches (EDITS says which groups wait for them)', '', 'before the rows that list them in PROVEN.names_first'])
G.append([2, 'G00_NAMES_HELD_B', 'auto_respell', 0, '0.0', len(hl), len(hl), 'name only', 'B: all', 'B lands them or releases them'])
for i, (b, l) in enumerate((b, l) for b, l in B.items() if l):
    n = sum(len(SO[o]) for o in l); cum += n; w = sorted(set().union(*(dep[o] for o in l)) if l else []); k = re.sub(r'G\d+_|ENGINE_|_\d+$', '', b).replace('INSERT_NAMED', 'INSERT')
    hd_ = b in B and any('#include "engine/' in x for x in ()); first = (['G00_HEADERS'] if k in ('RESLOT', 'HELD_B') else []) + ['respell_batch --model'] + (['land_check_two_emitters.diff'] if any(k_[0].startswith('??1CPredicateBase') for o in l for k_ in TR[o]['copies']) else []) + ([f'names of {len(w)} rows: ' + ' '.join(w)] if w else [])
    G.append([i + 3, b, 'auto_patch', n, '%.1f' % (100 * cum / tot), len(l), len(l) + sum(len(inc[o]) for o in l), RISK[k], 'B: all' if k == 'HELD_B' else '', '; '.join(first) or '-'])
hg = collections.defaultdict(list); [hg[x[0]].append(x) for x in E if x[1] == 'hand']
for c, l in sorted(hg.items(), key=lambda x: -sum(y[7] for y in x[1])):
    n = sum(y[7] for y in l); cum += n; rs = [re.search(r'_([0-9a-f]{8})\.cpp', y[2]).group(1) for y in l]; hb = [o for o in rs if o in H]; G.append([len(G), c, 'hand', n, '%.1f' % (100 * cum / tot), len(l), len(l), 'the row must be matched again', 'B: ' + ' '.join(hb) if hb else '', 'the patches of the same rows'])
wr('GROUPS.tsv', ['order', 'group', 'method', 'closes', 'cumulative_percent', 'files', 'rows_to_recompile', 'risk', 'claims', 'must_come_first'], G)
pt = sorted((len(SO[o]) for o in use), reverse=True); c = [sum(pt[:k]) for k in range(len(pt) + 1)]
print('auto', auto, 'hand', hand, 'open', opn, 'sum', auto + hand + opn); print('tables', tc, sum(tc.values())); print('edits', collections.Counter(x[1] for x in E), 'open rows', len(O), 'for others', len(FO))
print('curve', {k: '%.0f%%' % (100 * c[min(k, len(pt))] / tot) for k in (10, 25, 40, 60, 100, 200, 500, 1000, 1500, len(pt))})
