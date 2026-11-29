#!/usr/bin/env python3
"""status490b.py: STATUS.tsv for every entry NF490 touched (address, step, symbol, status, batch, reason) + ACCESS_TRIAGE.tsv carried forward
with an nf490_outcome column, + TRIAGE_GEN_SPLIT.tsv (NF488's) with the GEN_CRASH rows' nf490 outcome."""
import csv, os, re, glob, collections
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__))) + '/'
def rd(p, k='address'):
    return {r[k]: r for r in csv.DictReader(open(p), delimiter='\t')} if os.path.exists(p) else {}
st = collections.OrderedDict()
def put(a, step, sym, status, batch, reason): st.setdefault(a, [a, step, sym, status, batch, reason])
# batches
for B in sorted(glob.glob(A + 'batches/b*/')):
    b = os.path.basename(B.rstrip('/')); res = rd(B + 'RESULTS.tsv'); sr = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(B + 'selfren.tsv') if l.strip()}
    step = {'b1': '2 (R488-1)', 'b5': '6 (R486-3 inherited slot)'}.get(b, '5 (R488-3)')
    for a in open(B + 'rows.txt').read().split() + (open(B + 'rows_held.txt').read().split() if os.path.exists(B + 'rows_held.txt') else []):
        r = res.get(a, {}); v = r.get('verdict', 'PENDING')
        sym = (sr[a][1] + ' -> ' + sr[a][2]) if a in sr else (r.get('old', '') + ' -> ' + r.get('new', ''))
        put(a, step, sym, 'done' if v == 'ACCEPT' else 'skipped-hold', b, ('%s ACCEPT (batches/%s/RESULTS.tsv)' % (b, b)) if v == 'ACCEPT' else (r.get('reason', 'no RESULTS line')[:300]))
# step 1
for a, why in [('008c6b20', 'row code calls stand-in methods (GetCreature) once the stub base goes; chain redefinitions (CCharString, CBaseIntelligentPointer)'),
               ('008c0fb0', 'row code calls stand-in methods (GetCreature) once the stub base goes; chain redefinitions'),
               ('008c9f40', 'was scanned on an indirect base (re-parent); on the direct base CCombatAction_GenericStrikeResponseBase.h no landed define set supplies CSoundPair / CThingCreatureBase (header-chain gap)'),
               ('008ca310', 'was scanned on an indirect base; on CCombatAction_GenericStrikeResponseBase.h: CDefPointer.h needs FABLE_RETAIL_DEF_CLASS_BASE then chain redefinitions (no sizeof(base))'),
               ('008ec470', 'was scanned on an indirect base; on CCreatureAction_RiseUp.h: local CCombatActionBase redefinition / CSoundPair gap / incomplete member access'),
               ('00bc65d0', 'was scanned on an indirect base; on CEngineInternalPrimitiveOcclusionBase.h the row code still names the stub CEngineInternalPrimitiveBase and redefines CIVCountedPointeeBase')]:
    put(a, '1 (GEN_CRASH)', '', 'skipped-hold', '', 'generator fixed (port490 get_block: empty define block synthesized from landed opt-ins; no crash), rerun v0..v3 +/- CHAIN: ' + why + ' (work/port_g1*.tsv)')
# pilots
pil = rd(A + 'work/p2/PILOT.tsv'); pil.update(rd(A + 'work/p4/PILOT.tsv'))
for a, step, why in [('008db240', '3 (R488-2 pilot)', 'census only: dropping the stand-in _vptr leaves a non-polymorphic CModeBase, the derived vfptr goes to +0 and the base subobject to +4 (layout490); the qualified CModeBase::FrameUpdate call takes this+4 -> RULINGS R490-2'),
                     ('0075d8f0', '3 (R488-2 pilot)', 'census only: the +0 stand-in lives in the shared CTCBase.h flat branch (header edit barred); variant FABLE_RETAIL_CTCBASE opt-in -> RULINGS R490-1'),
                     ('004e0a4e', '4 (R488-4 pilot)', 'census only (field move, no flip): field28 -> CBoastingPodiumDef::HeroOnPodiumRadius float @0x28'),
                     ('005db3b0', '4 (R488-4 pilot)', 'census only (field move, no flip): f8 / f9 / fd -> CAnimComponentCombatFlourishTargetOffset::TargetOffset bool @8 / TargetOffsetVector C2DVector @9'),
                     ('004ebbf2', '4 (R488-4 pilot)', 'not run: the PDB type of CAnimatingObjectDef::Animation @0x28 is CAnimationSet (a header class); the row\'s stand-in SubMember::Copy callee would respell to CAnimationSet\'s member: a class-port step (r450b), hold')]:
    p = pil.get(a)
    put(a, step, '', 'skipped-hold', '', why + ('; objsec HEAD v pilot ' + p['objsec'] + ' (' + p['detail'][:160] + ')' if p else ''))
# access triage
tri = rd(A + 'input/ACCESS_TRIAGE.tsv'); res2 = rd(A + 'work/acc_n2/RESULTS.tsv'); why = rd(A + 'work/acc_n2/WIDE_WHY.tsv')
lay = {l.split('\t')[0]: l.rstrip('\n').split('\t') for l in open(A + 'work/lay_acc2.log') if l.strip()}
pre = set(open(A + 'work/acc_prefail.txt').read().split()); t3 = set(open(A + 'work/t3mention486.txt').read().split())
res_kind = {l.split('\t')[1]: l.split('\t')[4] for l in open(A + 'RESEARCH.tsv').read().splitlines()[1:]}
out = []
hdr = list(next(iter(tri.values())).keys()) + ['nf490_outcome']
for a, r in tri.items():
    if a in st: o = st[a][3] + ': ' + st[a][5][:120]
    elif a in pre: o = 'skipped-hold: precheck FAIL (const body calls a non-const member: R490-5) or HEAD source fails clang in its own file'
    elif a in lay and lay[a][2] != 'SAME_FIELDS': o = 'skipped-hold: layout490 FIELD_MOVED (%s) R490-6' % lay[a][3][:120]
    elif a in res2 and res2[a]['verdict'] == 'GENERATED' and a in t3: o = 'skipped-stayoff: T3_PORT_QUEUE mention'
    elif a in res2 and res2[a]['verdict'] == 'GENERATED': o = 'skipped-stayoff: NF489 batch row' if a == '00548790' else 'generated, not batched'
    elif a in res2: o = 'skip: ' + res2[a]['reason'][:150]
    elif a in why: o = 'skip (wide stage): ' + why[a]['wide_reason'][:150]
    else: o = 'not reached'
    if a in res_kind and not o.startswith('done'): o += ' | research: ' + res_kind[a]
    out.append([r[k] for k in hdr[:-1]] + [o])
    if a not in st:
        s0 = o.split(':')[0]
        s0 = 'skipped-stayoff' if ('T3_PORT_QUEUE' in o or 'NF489' in o or s0 == 'skipped-stayoff') else ('done' if s0 == 'done' else 'skipped-hold')
        put(a, '5 (access triage)', r['landed_self'] + ' -> ' + r['pdb_candidate'], s0, '', o)
open(A + 'ACCESS_TRIAGE.tsv', 'w').write('\t'.join(hdr) + '\n' + '\n'.join('\t'.join(x) for x in out) + '\n')
open(A + 'STATUS.tsv', 'w').write('address\tstep\tsymbol\tstatus\tbatch\treason\n' + '\n'.join('\t'.join(v) for v in st.values()) + '\n')
print(collections.Counter(v[3] for v in st.values()))
# TRIAGE.tsv (NF488's pool triage) and TRIAGE_GEN_SPLIT.tsv carried forward with an nf490 column for the rows NF490 touched
for fn, key in (('TRIAGE.tsv', 'nf490'), ('TRIAGE_GEN_SPLIT.tsv', 'nf490_outcome')):
    rows = list(csv.reader(open(A + 'input/' + fn), delimiter='\t'))
    o = ['\t'.join(rows[0] + [key])]
    for r in rows[1:]:
        a = r[0]; o.append('\t'.join(r + [(st[a][3] + ': ' + st[a][5][:200]) if a in st else '']))
    open(A + fn, 'w').write('\n'.join(o) + '\n')
