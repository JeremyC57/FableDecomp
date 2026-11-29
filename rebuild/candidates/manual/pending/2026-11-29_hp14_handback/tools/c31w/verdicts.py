#!/usr/bin/env python3
"""verdicts.py: VERDICTS.tsv from the grade logs (work/g, g3, g_slow, g_info) and the per-row gate findings below (C31L)."""
import csv, re, glob, os
W = '/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/w22/agentC31W'
st = list(csv.DictReader(open(W + '/pkg/STATUS.tsv'), delimiter='\t'))
grade = {}
for d in ('g', 'g3', 'g_slow'):
    for f in glob.glob(f'{W}/work/{d}/done_*.txt'):
        for l in open(f):
            m = re.match(r'([0-9a-f]{8}) rc=(\d+) \1\s+(\S+)\s+(\S+)?', l)
            if m: grade[m.group(1)] = (m.group(3) + ' ' + (m.group(4) or '')).strip()
            elif re.match(r'[0-9a-f]{8} rc=', l): grade.setdefault(l.split()[0], 'NO_VERDICT rc=' + l.split()[1].split('=')[1])
info = {}
for f in glob.glob(f'{W}/work/g_info/done_*.txt'):
    for l in open(f):
        m = re.match(r'([0-9a-f]{8}) rc=\d+ \1\s+(\S+)\s+(\S+)', l)
        if m: info[m.group(1)] = m.group(2) + ' ' + m.group(3)
LAND = {
 '009fdba0': 'all gates; its Codex companion 009CC210 (volume, not granted) is not needed: the row binds the spelling already in the table at 009CC210 (?GetEntryDataType@CBankFile), the companion only fixes that address\'s existing split', '00a475c0': 'all gates', '00b2fd60': 'all gates (weather-vane unit 00732d00 is independent, granted, goes in too; T3_PORT_QUEUE nf418 line names 0x00732D00: land_scripted needs --release-t3 nf418)',
 '00bc9b30': 'all gates', '00be3970': 'all gates; its Codex companions 00B6D0B0 / 00B6D250 / 00BE4380 / 00BE4400 (not granted) are not needed: every spelling the row binds there is already the table / self spelling (no new split); they only fix existing stand-ins', '00be4660': 'all gates (stripifier unit 009b4a20+00f3b970 goes in; 00f3d830 held)',
 '00be4fe0': 'all gates (same stripifier unit)',
 '009bef80': 'all gates, as unit UNITS/viewport with its three caller companions (009c1220, 00a0aac0, 00b869a0): without 009c1220 / 00a0aac0 it adds 2 tracker splits; replaces the landed asm_bake source in place (catalog Grade line and PassPattern change)'}
HOLD = {
 '00b4d370': ('unit / grade', 'the selected source is a 4-line Option S thin row: `#include "../src/compiled/00b4b8b0.cpp"`, i.e. Codex\'s rewrite of the LANDED owner 0x00B4B8B0 (work/shadow/matched/src/compiled/00b4b8b0.cpp) in Codex\'s local layout. On the repo layout it does not compile (SRC_FAIL, 3rd attempt idle; attempts 1-2 under load hit cl TIMEOUT at 400 s / 840 s). Landing needs the 00B4B8B0 owner unit plus the two quarter binders (00788AEF, 00C0B130), none in the granted list'),
 '00509a20': ('pk_all', '8 NEQ copies (3 leaf-referenced: GetAllThings<CThingPhysical> 00516200, __uninitialized_copy 0051a810, vector::resize 0051d870) + 14 EQ_AMBIG'),
 '00642aa0': ('strong duplicate', 'LNK2005 v landed objects: ??0C2DBoxI(C2DCoordI const&,long) v 00434740, C2DBoxI::ClipTo v 0049c810 (R3 debt)'),
 '00931390': ('bounds', 'cut 0x009322A7..0x009322C3 holds uncatalogued code at 0x009322B0 (19 B, push esi .. ret): catalog addition for the owner; the 11 minion sort respell units (pkg/respell) are held with their consumer'),
 '00d01630': ('strong duplicate', 'LNK2005 v landed objects: ??0CScriptGameResourceObjectScriptedThingBase v 007e72a0, ??0CTimer v 00cd4450, Alloc v 00d014c0, CV_ParanoidWhispersScript::CheckForNecklaceAndQuit v 00ebf1e0, CQ_SecretPassageScript::PhaseOne v 00df06a0'),
 '00d09010': ('strong duplicate', 'LNK2005 v landed objects: CScriptGameResourceObjectScriptedThingBase ctor 007e72a0, CTimer ctor 00cd4450, Alloc 00d08e50, CheckForNecklaceAndQuit 00ebf1e0, PhaseOne 00df06a0'),
 '00d0c410': ('strong duplicate', 'LNK2005 v landed objects: CScriptGameResourceObjectScriptedThingBase ctor 007e72a0, CTimer ctor 00cd4450, Alloc 00d0c2c0, CheckForNecklaceAndQuit 00ebf1e0, PhaseOne 00df06a0'),
 '00d0d910': ('strong duplicate', 'LNK2005 v landed objects: CScriptGameResourceObjectScriptedThingBase ctor 007e72a0, CTimer ctor 00cd4450, Alloc 00d071f0 (still with the pass 31 00d071f0 respell unit), CheckForNecklaceAndQuit 00ebf1e0, PhaseOne 00df06a0; 00d071f0 unit held with it'),
 '00d21b40': ('strong duplicate', 'LNK2005 v landed objects: CScriptGameResourceObjectScriptedThingBase ctor 007e72a0, Alloc 00d1dcc0, CBasicString<char>::Compare 00411570'),
 '00dc93f0': ('pk_all', '3 NEQ copies: ??1CScriptGameResourceObjectMovieBase 006e7b80 (leaf-referenced, the order-dependent movie destructor), ??_GCBaseClass 0099a470, CSecretPassageSkeleton ctor 00dc3df0'),
 '00df5000': ('pk_all', '2 NEQ copies: ??1CScriptGameResourceObjectMovieBase 006e7b80, ??_GCBaseClass 0099a470 (the order-dependent movie destructors)'),
 '00e93eb0': ('pk_all', '1 NEQ copy: ??1CLevelScriptBase<CQ_SunnyvaleMasterData> (5 B) at its binding-table address 00cbd510 (catalog 148 B; table-only address, may be a mis-bound table line: ruling)'),
 '00ef5ff0': ('strong duplicate', 'LNK2005 v landed object: Alloc v 00ef1f90 (the cinema companion that would port it is not in the granted list)'),
 '0078fd60': ('pk_all', '4 NEQ leaf-referenced copies: map::operator[] 007934f0, GetAllThingsInRoughArea<CThingCreatureBase> 00792e50, <CThingObject> 007930b0, vector::push_back 007935d0'),
 '00795300': ('bounds', 'cut 0x00797734..0x0079775B holds uncatalogued code at 0x00797740 (14 B) and 0x00797750 (11 B): catalog additions for the owner; also pk_all 4 NEQ leaf-referenced copies (00798330, 00792e50, 007930b0, 00798410)'),
 '006e3b90': ('tracker', '2 new splits (006e4f30 agree_std -> split_unknown, 006e5390 standin -> split_unknown); its companions (recover/006e3b90) are not in the granted list'),
 '00ee91e0': ('reloc identity', 'RELOC_IDENTITY: ??1set<unsigned long> bound to 004d0740 and 004d0e20 (one compiled destructor, two retail cleanups)'),
 '00ef5840': ('strong duplicate', 'LNK2005 v landed object: Alloc v 00ef1b70 (companion not in the granted list)'),
 '006e5a00': ('purity', 'naked_asm: calls GFFloatToLongCeil / GFFloatToLongNear helpers but has no // Retail-asm: line (address + instruction); information grade with purity bypassed: ' + '{info}'),
 '008d5aa0': ('tracker', '3 new splits (007bed40, 008d5790, 008d62b0: the SetDecapitate / ReleaseMissile / push_back spellings); its companions (recover/008d5aa0, incl. the single ReleaseMissile owner) are not in the granted list'),
 '00988e80': ('purity', 'naked_asm: its // Retail-asm: line names no instruction of the called CMatrix4x4AlignedSSE / GFFloatToLongNear helpers (and no 0x address); information grade with purity bypassed: ' + '{info}'),
 '00850a80': ('tracker', '1 new split (008508b0 agree_unverified -> split_fixable); Codex itself holds it (stale-receiver allocation-failure path)'),
 '00879900': ('overlay', 'selected source needs the row-specific registered_camera overlay, not folded into the common header set; cl.exe TIMEOUT at 400 s and 840 s (ungraded)'),
 '00d07490': ('strong duplicate', 'LNK2005 v landed objects: CScriptGameResourceObjectScriptedThingBase ctor 007e72a0, CTimer ctor 00cd4450, Alloc 00d07340, CheckForNecklaceAndQuit 00ebf1e0, PhaseOne 00df06a0'),
 '00625160': ('strong duplicate', 'LNK2005 v landed objects: ??0CDefPointeeBase v 0042d910, ??0CParentDefClassBase v 00430370 (the row copies are COMDAT, the landed ones strong: R3 debt)'),
 '009a2000': ('tracker', '4 new splits at data globals 013c5a70, 013c5a74, 013c5a78, 013c82f8 (landed binders spell descriptive names)'),
 '009f57a0': ('tracker', '7 new splits (00a03cb0, 00a03ce0, 00a5fac0, 00a66850, 00a66b00, 00a66b70, 013cb2f8)'),
 '00a19430': ('tracker', '1 new split at 01397130 (landed binder spells a descriptive name)'),
 '00c461e0': ('tracker / name', '1 new split (00c461e0 split_unknown 2 -> 3: landed caller 00c36430 binds ?Init@CAmbientCube / ?Init@CParticleMorphs); the leaf is a made-up descriptive name, not registered in descriptive_names.tsv'),
 '00c6b260': ('purity', 'naked_asm by crawl/purity.py: engine/SalFrame.h (the new helper) fails the evidence rule (its Retail-asm line cites addresses without an instruction); ASM_RULES 3.2 also needs a dual-path test in rebuild/tests/portable/ (none) and >=10 intrinsic attempts (8 + 5 recorded, overlapping); leaf _salFrameFloatToInt not a PDB name, unregistered; information grade with purity bypassed: ' + '{info}'),
 '00b079b0': ('strong duplicate', 'LNK2005 v landed objects: CPersistContext::IsSaving v 004aef50, CPersistTraits<bool>::TransferBinaryIn v 00403eb0'),
 '00c72200': ('bounds', 'cut 0x00C724E5..0x00C72502 holds uncatalogued code at 0x00C724F0 (18 B): catalog addition for the owner; also CalcParams caller correction and the SetLocalDesc fixture still open (Codex), leaf CSalOpenALVoice::CalcLevelEnvelope not a PDB name, unregistered'),
}
o = open(W + '/VERDICTS.tsv', 'w'); o.write('address\tcodex_stage\tour_grade\tverdict\tgate\tdetail\n')
from collections import Counter; c = Counter()
for r in st:
    a = r['address']; g = grade.get(a, 'NOT_GRADED'); stg = r['stage']
    if stg == 'primary_differs':
        lg = ''.join(open(f).read() for f in glob.glob(f'{W}/work/g3/{a}/vland.log'))
        why = ('DIFFER confirmed' if g.startswith('DIFFER') else
               'ungraded: cl.exe TIMEOUT at 400 s under lane load, DIFFER not confirmed' if 'TIMEOUT' in lg else
               'SRC_FAIL: compile errors on repo + patched headers (needs its row-specific header set; first errors in work/clerr where run)' if g.startswith('SRC_FAIL') else
               'HEADER_POLICY: the strict shared-header policy rejects the draft' if g.startswith('HEADER_POLICY') else g)
        v, gate, det = 'HOLD', 'primary differs', 'stays reserved (Codex); ' + why
    elif a in LAND: v, gate, det = 'LAND', 'all gates', LAND[a]
    else: v, (gate, det) = 'HOLD', HOLD[a]; det = det.replace('{info}', info.get(a, '-'))
    c[(stg, v)] += 1
    o.write(f'{a}\t{stg}\t{g}\t{v}\t{gate}\t{det}\n')
print(dict(c))
