#!/usr/bin/env python3
"""assemble.py: the hand-back tables from tmp/ROWPLAN, batch (my compiles), A_ONLY / COMPARE_A / COPIES (account A's texts compiled by me), RENAMES, BLOCKS. Every input table gets one disposition;
the totals are asserted. --check: only the assertions (exit 1 with the reason)."""
import collections, csv, os, re, shutil, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from lists import *
import lists, compare_a as CA, newlocal as NL
RS3 = "A's RS3 for_c (EDITS.tsv, C.diff)"; rows_ = lambda f: [l.rstrip('\n').split('\t') for l in open(T + '/' + f)]
AO = {q[0]: q for q in rows_('A_ONLY.tsv')}; CMP = {q[0]: q for q in rows_('COMPARE_A.tsv')}; CP = {q[0]: q for q in rows_('COPIES.tsv')}; CO = {q[0]: q for q in rows_('COPIES_OURS.tsv')}; LEAF = {q[0]: q[2] for q in rows_('LEAF.tsv')}
VTL = collections.defaultdict(list); [VTL[r['row']].append(r) for r in rd(O + '/VT_ACCEPT_LINES.tsv')]
provA = lambda a: a in CA.A and CA.A[a]['verdict'].startswith('proven')
# stand-in or RTTI-renamed tables that A's text closes under the real name (A's PROVEN.tsv: tables right; read in the object by a_only.py)
ALIAS = {'CAllocator@@6B@': '00a3e290', 'CFile@@6B@': '00add0e0', 'CMeshData@@6B@': '00a2aa80', 'CPhysicsFacesSegmentLeaf_Retail@@6B@': '00a87140', 'CCompressedMemoryDataInputStream_Retail@@6B@': '00996990'}
def tabs(q, i): return dict(x.rsplit(' ', 1) for x in q[i].split(' ; ') if ' ' in x)
def acloses(a, t):
    if a in AO: return any(z.startswith(t + ' right') for z in AO[a][2].split(' ; ')) or ALIAS.get(t[4:]) == a
    return a in CMP and len(CMP[a]) > 9 and tabs(CMP[a], 9).get(t) == 'right'
SRC = {}
def source(a):
    """(ours | A | none, reason) for one row"""
    st = DO[a][5] if a in DO else 'no'; pa = provA(a)
    if claims.holder(a): return 'none', 'row held by ' + claims.holder(a)
    if st == 'no': return ('A', 'mine failed or closes nothing; A proven' + (', copy differs' if CA.A[a]['copies'] else '')) if pa else ('none', 'not proven by either')
    if not pa: return 'ours', 'A has no proof (%s)' % (CA.A[a]['verdict'] if a in CA.A else 'not in its list')
    q = CMP[a]
    if len(q) < 10: return 'none', "A changed the shared header (B's, plan K1_20)"
    t1, t2 = tabs(q, 8), tabs(q, 9); w = [t[4:] for t in t1 if t1[t] == 'right' and t2.get(t) not in ('right', None)]; miss = [t[4:] for t in t1 if t1[t] == 'right' and t not in t2]; c = CP.get(a, ['', '', '', '']); shader = ' slot 1: ours ?GetDebugName@CShaderBase' in q[3]
    cp = 'neither avoids the copy ' + c[2] if c[1] and c[2] else "avoids A's copy " + c[2] if c[2] else 'mine emits the copy ' + c[1] if c[1] else 'no differing copy in either'
    if w: return 'ours', "A's text leaves %s wrong; %s" % (' '.join(w), cp)
    if st == 'OKL': return 'A', 'same tables; mine adds class models to the row (%s); %s%s' % (DO[a][4].replace('new local models: ', ''), cp, '; add FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE' if shader else '')
    if c[1] and not c[2]: return 'A', 'same tables; ' + cp
    return 'ours', ('slot 1 of CPixelShader / CVertexShader is right only here; ' if shader else 'same tables; ' if q[3].endswith('equal') else 'tables of the list right in both; ') + ("A's object does not hold %s; " % ' '.join(miss) if miss else '') + 'shared header first; ' + cp
for a in list(DO) + [a for a in AO if a not in DO]: SRC[a] = source(a)
E = []; G = collections.defaultdict(lambda: collections.defaultdict(list)); disp = {}; fo = []; best = {}; who = {}
def copies(a, s):
    c = CP.get(a) or CO.get(a)
    if s == 'A': return CA.A[a]['copies']
    return (CP[a][1] if a in CP else CO[a][2] if a in CO else '')
def ev(a, s):
    c = copies(a, s); v = VTL.get(a); x = 'form %s, function bytes kept, table right' % DO[a][1] if s == 'ours' else 'compiled: function bytes kept, table right (%s)' % CA.A[a]['verdict']
    if s == 'ours' and a in LEAF: x += '; Leaf line -> ' + LEAF[a]
    if s == 'ours' and v: x += '; vtgate2: %d lines of VT_ACCEPT_LINES.tsv' % len(v)
    return x + ('; COPY DIFFERS: ' + c if c else '')
text = lambda a, s: 'rows/%s.cpp' % a if s == 'ours' else RS3 + ' row ' + a
for r in TAB:
    t = r['table']; s = t[4:]; g = fam(t)
    if s in OTH:
        disp[t] = 'for_others'; h = [x['row'] for x in PL[t] if x['held']]; fo.append((r['closest_object'] or '-', 'B', '%s: %s%s' % (t, OTH[s], '; rows held: ' + ' '.join(h) if h else ''))); continue
    cand = [(SRC[x['row']][0] == 'A', bool(copies(x['row'], SRC[x['row']][0])), 'closest' not in x['how'], x['row']) for x in PL[t] if x['row'] in SRC and (SRC[x['row']][0] == 'ours' and DO[x['row']][5] == 'OK' and closes(x['row'], t) or SRC[x['row']][0] == 'A' and acloses(x['row'], t))]
    if s in HAND and s in ('CMemoryBlock@@6B@',): cand = []
    if cand:
        a = min(cand)[-1]; disp[t] = 'auto'; best[t] = a; w = SRC[a][0]; who[t] = w; G[g]['auto'].append(t); G[g]['row'].append(a)
        E.append((g, 'auto_text', a, 'incomplete class of %s' % s.split('@@')[0], text(a, w), r['retail_address'], ev(a, w), t)); continue
    lo = [x['row'] for x in PL[t] if x['row'] in DO and not x['held'] and DO[x['row']][5] == 'OKL' and closes(x['row'], t)]
    disp[t] = 'hand'; G[g]['hand'].append(t)
    if lo: G[g]['okl'].append(t); why = 'rows/local_bases/%s.cpp is right (bytes, table) but writes class models into the row (%s): header rule; replace them by the shared headers' % (lo[0], DO[lo[0]][4].replace('new local models: ', '')); a = lo[0]
    else: assert s in HAND, 'no disposition for ' + t; why = HAND[s]; a = next((x for x in r['closest_object'].split() + [x['row'] for x in PL[t]] if not claims.holder(x)), '-')
    E.append((g, 'hand', a, '', why, r['retail_address'], 'compiled: ' + '; '.join('%s %s %s' % (x['row'], DO[x['row']][2], next((z.split(' ', 1)[1] for z in DO[x['row']][3].split('; ') if z.startswith(t + ' ')), 'no such table')) for x in PL[t] if x['row'] in DO and not x['held'])[:420], t))
rl = collections.defaultdict(set)
for t in PL:
    if disp.get(t) == 'for_others': continue
    for x in PL[t]:
        a = x['row']
        if x['held']: fo.append((a, x['held'][0], '%s: this copy of the table is wrong too' % t))
        elif a != best.get(t) and a not in best.values(): rl[a].add(t)
for a, v in sorted(rl.items()):
    s, why = SRC.get(a, ('none', '')); g = fam(sorted(v)[0])
    if s == 'ours' and DO[a][5] == 'OK' or s == 'A': E.append((g, 'auto_text', a, 'further copy of ' + ' '.join(sorted(x[4:] for x in v)), text(a, s), '', ev(a, s), '')); G[g]['copies'].append(a)
    elif s == 'ours': E.append((g, 'hand', a, 'further copy of ' + ' '.join(sorted(x[4:] for x in v)), 'rows/local_bases/%s.cpp: %s' % (a, DO[a][4]), '', ev(a, s), '')); G[g]['copies'].append(a)
    elif a in DO and DO[a][3]: E.append((g, 'hand', a, 'further copy of ' + ' '.join(sorted(x[4:] for x in v)), 'as the line that closes the table', '', 'compiled: %s %s' % (DO[a][2], DO[a][3][:240]), '')); G[g]['copies'].append(a)
for c, b in blk.items():
    h = 'rebuild/include/' + b[1]; ho = claims.header(h); g = 'SOUND' if 'Sound' in c else fam(k('@'.join(reversed(re.sub('<.*', '', c).split('::'))) + '@@6B@'))
    if ho or c in ('C3DAnimation2', 'CASoundBank', 'CEnginePrimitiveRenderer') or c in PMANB: fo.append((h, 'B', 'shared header of %s: the switch %s would complete its table; trial text in tmp/held_by_B/' % (c, b[2]))); continue
    if b[3] == 'present': E.append((g, 'auto_header', h, '', 'present switches: ' + b[2], '', 'no edit: the header is complete with these; probe ' + prob.get(c, 'RIGHT'), '')); continue
    E.append((g, 'auto_header', h, '', 'blocks/%s.diff (switch %s; %s)' % (re.sub(r'\W+', '_', c.split('<')[0]), b[2].split()[0], b[3]), '', 'both PDBs; probe unit: table %s' % ('right but for the 13 rows to rename' if c == 'CSoundManagerLH' else 'right but for slot 20 (0x00AF1200)' if c.endswith('CParticleDataBank') else "right only when B's CPSCSplineBase.h (plan K3_10) is complete" if c.endswith('CPSCSingleSprite') else prob.get(c, 'not graded: no table of its own in the input')), '')); G[g]['hdr'].append(b[1])
for c in ('CPixelShader', 'CVertexShader'): E.append(('SHADER', 'auto_header', 'rebuild/include/engine/%s.h' % c, '', 'blocks/%s.diff (switch FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE)' % c, '0x00987CF0', 'slot 1 is CShaderBase\'s function; the override is in FableWin.pdb only; 22 rows compiled with it', '')); G['SHADER']['hdr'].append(c)
def short(o, n):
    p = re.match(r'\?(\w+)@([\w@]+?)@@([A-Z])([A-Z])([A-Z])(.*)', o); q = re.match(r'\?(\w+)@([\w@]+?)@@([A-Z])([A-Z])([A-Z])(.*)', n); return bool(p and q and p[1] == q[1] and p[2] == q[2] and p[6] == q[6] and p[3] in 'AEIMQU')
nr = collections.Counter(); AN = {r['retail_address'].lower()[2:]: r['new'] for r in rd(os.path.dirname(CA.P) + '/NAMES.tsv')}; ge = lambda s: s.replace('??_E', '??_G')
REN = rd(T + '/RENAMES.tsv') + [dict(address=a, old=o, new=n, tables=k('CSoundManagerLH@@6B@'), sets='engine/CASoundManager.h', held=claims.holder(a)) for a, o, n in rows_('RENAMES_SOUND.tsv')]
for r in REN:
    t = r['tables'].split()[0]; g = 'SOUND' if 'Sound' in t else 'SHADER' if 'CShaderBase' in t else fam(t); ev_ = 'only in slot of %s; %s' % (' '.join(x[4:] for x in r['tables'].split()[:2]), r['sets']); a = r['address']
    if r['held'] or g == 'CHUNK': fo.append((a, (r['held'] or 'B')[0], 'rename %s -> %s (%s)' % (r['old'], r['new'], ev_))); nr['held or CHUNK'] += 1; continue
    ev_ += '; A has the same name' if ge(AN.get(a, '')) == ge(r['new']) else "; A proposes %s: the function stands only in CSoundManagerLH's table, CASoundManager's own is 0x009936C0" % AN[a] if a in AN else '; not in A\'s list'
    m = 'auto_respell' if short(r['old'], r['new']) else 'hand'; nr[m + (' ??_G' if r['new'][:4] in ('??_G', '??_E') else '')] += 1
    E.append((g, m, a, r['old'], r['new'], a, ev_ + ('' if m == 'auto_respell' else '; ??_G row: thin-row ruling of 2026-12-23' if r['new'][:4] in ('??_G', '??_E') else '; definition must become the member'), '')); G[g]['ren'].append(a)
E.append(('IPRIM', 'auto_header', '00b9c6f0', '', '#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_SETCHILDPRIMITIVE_ORDER above the first include', '', 'its object holds OcclusionBase / MeshBase / StaticMesh tables with the two SetChildPrimitive overloads swapped; compiled with the switch: function bytes kept, order right', ''))
DN = rd(O + '/DESCRIPTIVE_NAMES.tsv')
for r in DN: E.append(('SOUND', 'hand', r['address'], r['old'], r['symbol'], r['address'], 'descriptive (style): ' + r['note'], '')); G['SOUND']['ren'].append(r['address'])
E.append(('SOUND', 'hand', '00aab7d0', '?CreateFile0@CLHFileManager@@UAEPAVCLHFile@@PBG@Z', '?CreateFileObject@CLHFileManager@@UAEPAVCFile@LHA@@PBG@Z', '00aab7d0', 'both PDBs: LHA::CFileManager slot 0, LHA::CFile* CreateFileObject(const unsigned short*); A has the same name; its line in descriptive_names.tsv goes', ''))
cnt = collections.Counter(disp.values()); assert sum(cnt.values()) == len(TAB) == 211 and set(disp) == names, 'tables do not close: %s' % cnt
cl = [e[7] for e in E if e[7]]; assert sorted(cl) == sorted(t for t in names if disp[t] in ('auto', 'hand')), 'closes column differs from the dispositions'
assert all(os.path.exists(T + '/done/%s.cpp' % e[2]) for e in E if e[4].startswith('rows/')), 'a row text is missing'
bad = [e[2] for e in E if re.match(r'[0-9a-f]{8}$', e[2]) and e[1] != 'x' and claims.holder(e[2])]; assert not bad, 'edit on a row held by others: %s' % bad
if '--check' in sys.argv: print('checks hold', dict(cnt)); sys.exit(0)
for d in ('rows', 'rows/local_bases'): shutil.rmtree(O + '/' + d, ignore_errors=True); os.makedirs(O + '/' + d)
for a in DO:
    if DO[a][5] != 'no' and SRC[a][0] == 'ours': shutil.copy(T + '/done/%s.cpp' % a, O + '/rows/' + ('' if DO[a][5] == 'OK' else 'local_bases/') + a + '.cpp')
WISH = 'IPRIM COMP PMAN RES PSC BANK CLOTH STREAM VSCONST NAV POOL OTHER SHADER SOUND'.split(); order = sorted(G, key=WISH.index); idx = {g: i for i, g in enumerate(order)}; E.sort(key=lambda e: (idx[e[0]], not e[7], e[1], e[2]))
w = lambda f, h, R: open(O + '/' + f, 'w').write('\t'.join(h) + '\n' + ''.join('\t'.join(str(c).replace('\t', ' ').replace('\n', ' ') for c in x) + '\n' for x in R))
w('EDITS.tsv', 'group method file_or_row old new retail_address evidence closes'.split(), E); w('OPEN.tsv', ('table', 'reason', 'what_would_settle_it'), []); w('FOR_OTHERS.tsv', ('row', 'account', 'finding'), sorted(set(fo)))
sr = [(a, SRC[a][0], SRC[a][1]) for a in sorted(SRC) if SRC[a][0] != 'none' or provA(a)]; w('SOURCE.tsv', ('row', 'take', 'reason'), sr)
RISK = {'IPRIM': '8 of 15 proven rows still emit a ??_G copy that is not retail\'s: CEngineInternalPrimitiveParticleGroup, Text, 2DViewport lack members with destructors, CEngineInternalPrimitiveBase\'s destructor is inline in retail', 'COMP': 'second-base tables: vt_mi_slots; slot names settled by the renames in VT_ACCEPT_LINES.tsv', 'PMAN': 'six headers are B\'s (FOR_OTHERS); CEnginePrimitiveManagerRepeatedStaticMeshes only with local bases', 'SHADER': 'CShaderDataBank: slots 6 and 19 are CBankFile\'s own (0x009CE5E0, 0x009CBD10): A declares overrides there, do not take them', 'SOUND': '13 rows of CSoundManagerLH disagree with the interface; receiver names are descriptive', 'PSC': 'CPSCSplineBase.h is B\'s (plan K3_10)'}
cum = 0; Q = []
for i, g in enumerate(order, 1):
    d = G[g]; a, h = len(d['auto']), len(d['hand']); cum += a + h; tb = d['auto'] + d['hand']
    Q.append((i, g, '%d auto (%d mine, %d A) + %d hand' % (a, sum(who[t] == 'ours' for t in d['auto']), sum(who[t] == 'A' for t in d['auto']), h), sum(SL[t] for t in tb), '%d (%.0f%%)' % (cum, 100 * cum / 211), len(set(d['hdr'])), len(set(d['row'])), len(set(d['copies'])), len(set(d['ren'])), RISK.get(g, 'extra pick-any ??_G / ??_7 copies of inserted bases (gate 6b)'), 'nothing on held rows (FOR_OTHERS)', 'blocks/ first, then the rows, then the renames' + ('; bases shared with A\'s RS1 script tables' if g in ('RES', 'OTHER') else '')))
w('GROUPS.tsv', 'order group closes slot_entries cumulative headers rows_to_recompile further_copies renames risk claims first'.split(), Q)
print(dict(cnt), 'auto by', collections.Counter(who.values()), 'hand with a right text', sum(len(G[g]['okl']) for g in G)); print('edit lines', collections.Counter(e[1] for e in E)); print('renames', dict(nr)); print('SOURCE', collections.Counter(x[1] for x in sr), 'both proven', sum(provA(a) and DO.get(a, [0] * 6)[5] not in ('no', 0) for a in SRC))
print('auto tables whose row emits a differing copy', sum(bool(copies(best[t], who[t])) for t in best)); print('slot entries: auto', sum(SL[t] for t in names if disp[t] == 'auto'), 'hand', sum(SL[t] for t in names if disp[t] == 'hand'), 'others', sum(SL[t] for t in names if disp[t] == 'for_others')); print('further copies', collections.Counter(e[1] for e in E if e[3].startswith('further')))
for q in Q: print(q[:9])
