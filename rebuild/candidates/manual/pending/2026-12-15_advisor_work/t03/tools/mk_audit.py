#!/usr/bin/env python3
"""mk_audit.py <t02 AUDIT.tsv> <rtti_bases.tsv> <out CALLEE_IDENTITY_AUDIT.tsv> : the callee-identity verdict of every never-recorded
line whose symbol is bound at another retail address (RULINGS A3.3). Run from the repo root. Rules, in order (each needs two sources):
  HAND           a line decided by hand in this kit (HAND below: retail bodies, PDB neighbour order, RTTI), with its evidence
  WITNESS_WRONG_SELF   the bound target is a landed row whose own graded self is a PDB name other than the symbol, and the table's
                 target carries the symbol (its self row or its table line): the witness row's model names the wrong callee.
                 Sources: the target's landed self (a graded row, PDB set) + the table line / self at the other address.
  WITNESS_WRONG_RTTI   a `??_7X@@6B@` of a PDB / RTTI class bound at an address whose RTTI class is another (or none) while retail
                 RTTI places X's vftable at the table's target. Sources: retail RTTI (complete object locator) + the table line.
  DUPLICATE_SELF two landed rows grade the symbol as their own self (one is misnamed): decided by HAND where PDB order settles it,
                 else OPEN with that note
  STANDIN        a made-up / stand-in spelling (no PDB set has it) reused for two functions: placeholder queue, added as batch B
                 only after the rename (no identity question)
  OPEN           undecided: what was checked is in the evidence column
Verdict columns: symbol target witness binders table_targets verdict fix evidence."""
import sys, csv, re, collections
AU, RB, OUT = sys.argv[1:4]
pdb = {}
for f, c, k in (('ghidra_out/egor_pdb_names.tsv', 1, 'egor'), ('ghidra_out/fablewin_pdb_names.tsv', 1, 'fablewin'), ('ghidra_out/egod_carved_names.tsv', 0, 'egod')):
    for l in open(f, errors='replace'):
        q = l.rstrip('\n').split('\t')
        if len(q) > c and not l.startswith('#'): pdb.setdefault(q[c], set()).add(k)
selfs = {}
for l in open('rebuild/oracles/self_symbols.tsv'):
    q = l.rstrip('\n').split('\t')
    if len(q) > 1: selfs[q[0]] = q[1]
tb = collections.defaultdict(set); tbw = {}
for l in open('rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]:
    s, t, w = l.split('\t'); tb[t].add(s); tbw[(s, t)] = w
rtti = {}
for r in csv.DictReader(open('rebuild/manifest/rtti-vtables.tsv'), delimiter='\t'): rtti[r['vtable_va']] = r['class']
HAND = {
 ('?SetAsRightMouseButtonHeld@CInputEvent@@QAEXABVC2DVector@@ABVC3DVector@@NN@Z', '00a03dc0'): ('WITNESS_WRONG', 'kit t04 (respell 0x00A66C20)',
   'retail SetAs* bodies store types Left 4/5/6, Middle 7/8/9, Right 10/11/12 in address order 0x00A03C80..0x00A03EC0; 0x00A03DC0 stores 8 (MiddleHeld), 0x00A03E70 stores 0xB (RightHeld); Ego_r orders Left, Middle, Right (0x00B6E7E0 / 0x00B6E8A0 / 0x00B6E960); landed selves and table agree; witness 0x00A66C20 crossed the names'),
 ('?SetAsMiddleMouseButtonHeld@CInputEvent@@QAEXABVC2DVector@@ABVC3DVector@@NN@Z', '00a03e70'): ('WITNESS_WRONG', 'kit t04 (respell 0x00A66C20)', 'as SetAsRightMouseButtonHeld (one swap)'),
 ('?ClearAllDecals@CParticleEmitter@NParticleEngine@@QAEXPAVCIEngine@@@Z', '00aed140'): ('WITNESS_WRONG', 'kit t05 (respell 0x00AEB2D0)',
   'Ego_r and FableWin order ClearAllPrimitives, ClearAllParticles, ..., ClearAllDecals; retail 0x00AED140 sets flag 0x08 after CParticleSystem::ClearAllParticles 0x00AF58A0 (+0x1C list), 0x00AED1E0 sets 0x10 after ClearAllDecals 0x00AF58D0 (+0x20; both PDBs order that pair Particles, Decals); landed selves and table agree; witness 0x00AEB2D0 crossed the names'),
 ('?ClearAllParticles@CParticleEmitter@NParticleEngine@@QAEXPAVCIEngine@@@Z', '00aed1e0'): ('WITNESS_WRONG', 'kit t05 (respell 0x00AEB2D0)', 'as ClearAllDecals (one swap)'),
 ('??1CBaseClass@@UAE@XZ', '0099a300'): ('WITNESS_WRONG', 'kit t06 (port 0x00994780 onto engine/CBaseClassNonCopyable.h)',
   'retail RTTI: CDataStream : CBaseClassNonCopyable : CBaseClass (rtti_bases), so ~CDataStream tail-calls ~CBaseClassNonCopyable 0x0099A300 (landed self ??1CBaseClassNonCopyable@@MAE@XZ; Ego_r orders ??1CBaseClass then ??0 / ??1CBaseClassNonCopyable, retail 0x0099A2E0 then 0x0099A300); witness 0x00994780 derives its local CDataStream from CBaseClass'),
 ('??1CCharString@@QAE@XZ', '0099a2e0'): ('WITNESS_WRONG', 'placeholder-row rework of 0x00918150 (stand-in helper ?_Dest_val_CSymbolInfo___@@YIXPAUPair@@H@Z): its +0 subobject is a CBaseClass-derived object (0x0099A2E0 stores the CBaseClass vptr 0x01231710) and its +0x0C member is the CCharString (0x0099EAE0, landed self ??1CCharString@@QAE@XZ); the +0x14 member (0x00A01C10) stores the CBaseIntelligentPointer vptr 0x0129C95C',
   'landed selves: 0x0099A2E0 ??1CBaseClass@@UAE@XZ, 0x0099EAE0 ??1CCharString@@QAE@XZ (table witness 0x00A69590 / Ego_r pair); retail 0x00918150 calls 0x00A01C10, 0x0099EAE0, then jumps to 0x0099A2E0; the row names them ~SubA / ~SubB / ~CCharString'),
 ('__aulldiv', '00f3fc50'): ('WITNESS_WRONG', 'respell of 0x00C52E40 (signed 64-bit division: the operands are __int64, not unsigned __int64)',
   '0x00F3FC50 is __alldiv (oracle row, toolchain_library lib_verify proof; table witness 0x00C3FD20 binds __alldiv there), __aulldiv is 0x00BFEE00 (table witness 0x00A3ADD0); Ego_r orders __aullshr, __alloca_probe_16, __aulldiv'),
 ('__aullrem', '00bfec30'): ('WITNESS_WRONG', 'respell of 0x00785B40 (signed 64-bit remainder: __int64 operands)',
   '0x00BFEC30 is __allrem (oracle row, library proof; table witness 0x00937B10), __aullrem is 0x00BFEBB0 (table witness 0x00770E80); Ego_r orders __aullrem, __allrem'),
 ('?ProcessInput@CConsole@@QAE_NABVCInputEvent@@@Z', '009ea540'): ('OPEN', '-',
   'retail 0x009EA530 and 0x009EA540 are both the 5-byte stub `xor al,al; ret 4` (TLC stubs the console; Ego_r ProcessInput 0x00B41010 is 0x360 bytes, so body shape cannot decide); the landed self at 0x009EA530 is ProcessInput (pass 33 respell) and binder 0x00687F80 calls it; binder 0x00687FD0 calls 0x009EA540 (catalog ReturnFalse_ret4_009ea540). Needs the two callers read against Ego_r CConsole callers (which method each calls) before a verdict'),
}
def isstandin(s): return s not in pdb
out = ['symbol\ttarget\twitness\tbinders\ttable_targets\tverdict\tfix\tevidence']; cnt = collections.Counter()
for r in csv.DictReader(open(AU), delimiter='\t', quoting=csv.QUOTE_NONE):
    s, t, w = r['symbol'], r['target'], r['witness']; tt = [x for x in r['table_targets'].split(',') if x] + [x for x in r['list_targets'].split(',') if x]
    key = (s, t); v = fix = ev = None
    if HAND.get(key):
        v, fix, ev = HAND[key]
    elif s.startswith('??_7'):
        cls = rtti.get(t, '-'); cls_t = {x: rtti.get(x, '-') for x in tt}
        name = re.sub(r'^\?\?_7|@@6B@$', '', s)
        if isstandin(s) and not any(c != '-' for c in cls_t.values()):
            v, fix, ev = 'STANDIN', 'placeholder queue (stand-in vftable name reused across TUs)', f'no PDB set spells it; RTTI at {t}: {cls}'
        elif any(c != '-' for c in cls_t.values()) and cls != cls_t.get(tt[0], '-') or cls == '-':
            v, fix, ev = 'WITNESS_WRONG_RTTI', f'respell / port the witness {w} onto the class retail RTTI puts at {t} ({cls})', f'retail RTTI class at {t}: {cls}; at the table target(s): {cls_t}; the table line ({",".join(tt)}) is {pdb.get(s) or "a stand-in"}'
        else: v, fix, ev = 'OPEN', '-', f'RTTI at {t}: {cls}; at {cls_t}'
    else:
        st = selfs.get(t, '')
        tself = [x for x in tt if selfs.get(x) == s or s in tb.get(x, set())]
        if st and st != s and st in pdb and tself:
            v, fix, ev = 'WITNESS_WRONG_SELF', f'respell / port the witness {w}: its callee at {t} is {st}', f'landed self at {t}: {st} (PDB {"+".join(sorted(pdb[st]))}); the symbol is at {",".join(tself)} (self / table witness {tbw.get((s, tself[0]), "-")})'
        elif st == s and any(selfs.get(x) == s for x in tt):
            v, fix, ev = 'DUPLICATE_SELF', 'one of the two rows is misnamed: decide by PDB neighbour order, then respell that row and its binders', f'landed selves at {t} and {",".join(x for x in tt if selfs.get(x) == s)} both grade {s[:80]}'
        elif re.match(r'^\?g_[XYZ]Axis@@3VC3DVector@@B$', s):
            v, fix, ev = 'PER_TU', 'batch B once the definer object shows storage class 3 (a namespace-scope const has internal linkage; RULINGS Q3 (b))', f'the witness {w} declares it extern (a one-row TU), so its object cannot show the linkage; retail has per-TU copies at {t} and {",".join(tt)}'
        elif s == '@ilog2@4':
            v, fix, ev = 'OPEN', 'decide from the libvorbis 1.x source (ilog2 is a file static in several libvorbis files, which would make it PER_TU)', f'three byte-identical 24-byte bodies at {t} and {",".join(tt)} (catalog libvorbis::ilog2); the vendor tree is not on this lane (FABLE_THIRDPARTY has lzo only)'
        elif '@std@@' in s or s.startswith('??0CUnknown@@'):
            v, fix, ev = 'OPEN_STD', 'decide the instance from the callers\' element types (GOTCHAS R6: two retail call sites, or one plus the vendor signature), then respell the binder that names the wrong instance', f'an STLport / SDK instance name at two addresses (no ICF); selves: {t}={st[:70] or "-"}; ' + '; '.join(f'{x}={selfs.get(x, "-")[:70]}' for x in tt)
        elif isstandin(s):
            v, fix, ev = 'STANDIN', 'placeholder queue (stand-in spelling reused for two functions)', f'no PDB set spells it; selves: {t}={st[:70] or "-"}; ' + '; '.join(f'{x}={selfs.get(x, "-")[:70]}' for x in tt)
        else:
            v, fix, ev = 'OPEN', '-', f'PDB {"+".join(sorted(pdb.get(s, [])))}; selves: {t}={st[:70] or "-"}; ' + '; '.join(f'{x}={selfs.get(x, "-")[:70]}' for x in tt)
    cnt[v.split('_')[0] if v.startswith('WITNESS') else v] += 1
    out.append('\t'.join([s, t, w, r['binders'], ','.join(tt), v, fix, ev]))
open(OUT, 'w').write('\n'.join(out) + '\n'); print(dict(cnt), len(out) - 1)
