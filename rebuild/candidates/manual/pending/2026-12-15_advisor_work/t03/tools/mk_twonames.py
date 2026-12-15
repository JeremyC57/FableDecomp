#!/usr/bin/env python3
"""mk_twonames.py <t01 HELD.tsv> <out TWO_NAMES_ONE_ADDRESS.tsv> : the verdict of every never-recorded line t01 holds as
`two_names_one_address` (the added symbol and a spelling the target already carries are both PDB names, or both made-up members of one
class: retail has no ICF, so one of them names the wrong function). Run from the repo root. Each verdict cites two sources; the
retail-body facts were read from Fable.exe with llvm-objdump (the exe is never committed).
Columns: symbol target witness names_at_target verdict fix evidence."""
import sys
HELD, OUT = sys.argv[1:3]
V = {
 '?SetLoopEnd@CSoundPlayParameters@@QAEXI@Z': ('WITNESS_WRONG', 'kit t07 (respell 0x00C2E2B0 onto libpk/CSoundPlayParameters.h + CBankProcessor.h: SetMaxDist(float))',
   'retail 0x00C1BBA0 passes its argument to 0x00C1BA20, which loads it with `fld dword ptr [esp+4]`, scales it and calls _ftol into the word +0x12 (a float, M not I); the landed CSoundPlayParameterOverride::ApplyTo 0x00C20580 calls it SetMaxDist(GetMaxDist()) and CSoundTemplateRecord::FillPlayParameters 0x00C35770 SetMaxDist(float MaxDist); 0x00C2E2B0 pushes the record dword +0x28 raw, which is VC7.1\'s float pass (t07 byte-equal under the rename); no PDB set names either spelling'),
 '?SetLoopStart@CSoundPlayParameters@@QAEXI@Z': ('WITNESS_WRONG', 'kit t07 (as SetLoopEnd: SetMinDist(float))', 'as SetLoopEnd: 0x00C1BB80 -> 0x00C1BA20 float, word +0x10; ApplyTo / FillPlayParameters call it SetMinDist; 0x00C2E2B0 pushes the record dword +0x24'),
 '??0CCreatureAction_AlertToPlayer@@QAE@AAVCThingAICreature@@@Z': ('WITNESS_WRONG', 'respell 0x009363D0 to call ??0CCreatureAction_ShowFear@@QAE@AAVCThingAICreature@@@Z (not built)',
   'retail 0x00842270 stores vftable 0x0127344C, which retail RTTI (rtti-vtables.tsv) gives to CCreatureAction_ShowFear (AlertToPlayer is 0x0127357C), and pushes the action name "STANDARD_SCARED"; the table\'s ShowFear line (witness 0x009810B0) agrees; both names are Ego_r + FableWin'),
 '??0CCreatureAction_PickUpJug@@QAE@ABV0@@Z': ('WITNESS_WRONG', 'respell 0x00923BB0 to call ??0CCreatureAction_PickUpThingAtTable@@QAE@ABV0@@Z (not built)',
   'retail 0x0084C9A0 stores vftable 0x012753E4 = CCreatureAction_PickUpThingAtTable by retail RTTI (PickUpJug is 0x012963A4); the landed self of 0x0084C9A0 (FableWin name) and the table line (witness 0x009680D0) agree'),
 '?CopyCtor@CCharString@@QAEXABV1@@Z': ('STANDIN', 'respell 0x005E0F40 to call ??0CCharString@@QAE@ABV0@@Z (not built)',
   'a made-up member spelling of the PDB copy constructor: 0x0099EC30\'s landed self is ??0CCharString@@QAE@ABV0@@Z (Ego_r + FableWin) and the table line (witness 0x0046381B) agrees; the other made-up CCharString spellings there (copy / CopyFrom) are older table lines'),
 '?CopyFrom@CCharString@@QAEXPAV1@@Z': ('STANDIN', 'respell 0x00A48650 to call ??0CCharString@@QAE@ABV0@@Z (not built)', 'as CopyCtor (pointer spelling of the same copy constructor)'),
 '?IsPlayerExtendedLineOfSight@CTCPerceiveThing@@QBE_NXZ': ('WITNESS_WRONG', 'respell 0x008D0BA0 to call ?IsPlayerLineOfSight@CTCPerceiveThing@@QBE_NXZ (not built)',
   'Ego_r and FableWin order IsPlayerLineOfSight before IsPlayerExtendedLineOfSight (Ego_r 0x007572F0 / 0x00757330); retail\'s landed selves are 0x00744830 IsPlayerLineOfSight and 0x00744870 IsPlayerExtendedLineOfSight (both graded); the table line (witness 0x00939ED0) agrees'),
 '?GetNoMaps@CWorldMap@@QBEJXZ': ('WITNESS_WRONG', 'respell 0x00602E30 to call ?GetRegionCount@CWorldMap@@QBEJXZ (not built)',
   'retail 0x004FB470 is (end - begin) / 0x58 over +0x2C/+0x30 (imul 0x2E8BA2E9, sar 4): sizeof(CRegion) = 0x58, the stride GetRegion 0x004FC180 uses; engine/CWorldMap.h already declares it GetRegionCount (Ego_r + FableWin) with GetNoMaps inline (Maps.size()); the table line (witness 0x0060C900) agrees'),
 '?GetClassInfo@CDefinitionManager@@QAEPAUCDefClassInfo@@ABVCCharString@@@Z': ('SELF_AND_WITNESS_WRONG', 'respell the self of 0x009AD2E0 and witnesses 0x009B0AC0 / 0x009AD6E0 onto ?GetPDefClassInfo@CDefinitionManager@@IBEPBVCDefClassInfo@1@ABVCCharString@@@Z (not built)',
   'retail 0x009AD2E0 hashes the name (0x004014A0) and finds it in the CDefinitionManager map at +0x78; Ego_r orders GetPDefClassInfo(const CCharString&) const, (unsigned long), (const CCharString&) at 0x00B05200 / 0x00B05540 / 0x00B058E0, retail has 0x009AD2E0, 0x009AD350 (the +0x78 lookup by K) and the landed 0x009AD580 GetPDefClassInfo IAE CCharString: same order; the table line of witness 0x009AD390 already binds the PDB name; the landed self FindFactionBySymbolName@CFactionDatabase and FindClassInfo (witness 0x009AD6E0) are made up'),
 '?PeekPSimDefinition@CThingBuilding@@QBE?AV?$CDefPointer@VCSimBuildingDef@@@@XZ': ('WITNESS_WRONG', 'respell 0x00942A00 to the PDB spelling ?PeekPSimDefinition@CThingBuilding@@QBE?AV?$CDefPointer@$$CBVCSimBuildingDef@@@@XZ (not built)',
   'Ego_r and FableWin spell only the const instance (CDefPointer<const CSimBuildingDef>); the table line of witness 0x005003E0 binds that spelling at 0x0082D2D0; the two other names there (GetPBuildingDef, PeekPMaterial) are older made-up table lines left for the address\'s own row'),
 '?Find@CSoundEventSet@@QAEPAUCObserver@@PAX@Z': ('WITNESS_WRONG', 'respell 0x00C115D0 to call FindInChildThenSelf(long) (not built); the class (CSoundEventSet v the self\'s CLookupOwner_00c21e20) stays OPEN',
   'retail 0x00C21E20 looks the key (passed by value, address taken) up in the child at +0xD8 through vslot 0x44, then in itself: the landed self (FindInChildThenSelf, J) and witness 0x00C11520 (FindInChildThenSelf@CSoundEventSet, J) agree on member and argument; no PDB covers libpk'),
 '?GetEmbeddedEventNames@C3DAnimationStats@@QBEXPAX@Z': ('OPEN', 'candidate ?GetAllEventNames@C3DAnimationStats@@QBEXAAV?$vector@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@@Z for both binders',
   'retail 0x00A4EF90 (no landed row) takes one vector-like argument, sizes it from +0x24 (0x004BA7A0) and fills it from the list at +0x20; Ego_r has one C3DAnimationStats const member taking vector<CCharString>& (GetAllEventNames 0x00BA6820); one source only (signature): needs the class proven (caller 0x006F9240 / 0x006F9820 `this`)'),
 '?TransferBinary@CPersistContext@@QAEXPAM@Z': ('OPEN', 'decide TransferBinary(float*) v Transfer(float&) / ??$Transfer@M from the bodies',
   'retail 0x00431061 is a frame-pointer body (push ebp; mov ebp,esp) pushing a type-name string 0x0122D70E before 0x00404500; no PDB set names any of the three spellings; not decided'),
}
rows = [l.split('\t') for l in open(HELD).read().splitlines()[1:] if l.startswith('two_names_one_address')]
out = ['symbol\ttarget\twitness\tnames_at_target\tverdict\tfix\tevidence']; seen = set(); miss = []
for q in rows:
    s, t, w, why = q[1], q[2], q[3], q[4]
    if (s, t) in seen: continue
    seen.add((s, t)); v = V.get(s)
    if not v: miss.append(s); v = ('OPEN', '-', 'not examined')
    out.append('\t'.join([s, t, w, why.replace('the address already carries ', ''), v[0], v[1], v[2]]))
open(OUT, 'w').write('\n'.join(out) + '\n')
import collections; c = collections.Counter(l.split('\t')[4] for l in out[1:])
print(len(out) - 1, 'lines', dict(c), 'unexamined', miss)
