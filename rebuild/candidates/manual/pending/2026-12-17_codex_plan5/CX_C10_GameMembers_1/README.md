# CX_C10_GameMembers_1

Base: 2b7d5c4d69d6b49373c2856480e080ddb9114359

The seven existing stand-ins now use the shared class declarations and the CODEX MAP_LEADS names. Each moves from standin to agree_pdb. The table lists the exact spelling, tier and evidence families. The P1 virtual methods use slot and cross-reference evidence, the rendering helper uses control-flow and reference evidence, and the P2 sorting helper uses bytes and control flow. The original spellings and per-row gate checks are in PROOF.tsv.

| Address | New self | Map evidence |
|---|---|---|
| 0067f6e0 | `?GetToken@CPhysicalPrimitiveSphere@NHitLocations@@UBE?AVCCharString@@XZ` | P1: vt,cdx |
| 00b0a110 | `?GetGUIName@CPSCSingleSprite@NParticleEngine@@UBE?AVCCharString@@XZ` | P1: vt,cdx |
| 00b0f8c0 | `?GetGUIName@CPSCUpdateNormal@NParticleEngine@@UBE?AVCCharString@@XZ` | P1: vt,cdx |
| 00b15ad0 | `?GetGUIName@CPSCEmitterGeneric@NParticleEngine@@UBE?AVCCharString@@XZ` | P1: vt,cdx |
| 00b1ff50 | `?GetGUIName@CPSCDecalRenderer@NParticleEngine@@UBE?AVCCharString@@XZ` | P1: vt,cdx |
| 00bb8090 | `?RenderMeshDecalStencilClear@CEnginePrimitiveManagerParticleDecalGroup@@AAEXABVC3DVector@@0@Z` | P1: cf,cdxr |
| 00be5d20 | `?RegisterForZSorting@CLandscapeBackgroundPatch@@QAEXXZ` | P2: byt,cf |

## Ownership and headers

The seven sources use their shared headers. The two opt-ins add nonvirtual declarations under guards that default to off. The enabled and disabled sizes agree for CEnginePrimitiveManagerParticleDecalGroup at 292 bytes and CLandscapeBackgroundPatch at 284 bytes. Only 00bb8090 and 00be5d20 changed among 134 includers. Both have the existing HDR_AS_HEAD allowance. No new warnings, placeholder identifiers or vftable objects were found. See logs/autoport and logs/EQUIV.tsv.

## Proof

The pipeline built this set with respell_batch and autoport. The seven owners passed RELOCATION_MATCH and their behaviour tests. Six objects passed rename equality and 00b0a110 passed leaf equality. The strict logs retain five STANDIN_LEAF diagnostics for existing catalog names. The gate accepted the new self spellings. No catalog edit is claimed. The old-name search and residual binder check were clear. No multi-target binding was added. The pick-any comparison found one equal copy and three without an address, with no differing copy. No additional LNK2005 symbol or definer appeared and no address outside the seven expected moves gained a spelling.

The pipeline's larger first trial excluded 19 entries after tracker discrepancies. See CXD_C10_MemberSplits_1 for their evidence and LEFT records. This seven-row kit has no further LEFT entries.

## Local landing gate

The strong definition check read 327 candidate objects and found no clashes or unavailable candidates. No external object defined one of the seven new selves. The owner link passed without a duplicate symbol. Full trace in logs/gate.log.

```
steps (s): 0=76 0b=11 0e=3 1=16 1e=3 1b=2 2=6 3=12 3d=68 3b=25 4=42 4b=34 4w=1 4p=0 5=91 6=2 6b=961 7=0 7c=14 7d=5 7b=5 8=135 9=0 10=0 total=1523
KIT_CX_C10_GAMEMEMBERS_1_GATES_PASS
```

## Landing

- Queue subject: `land: Use the shared declarations for seven particle, hit-location and landscape methods (Codex kit CX_C10_GameMembers_1)`
- Body: `Adopt the seven PDB member names in DECISIONS.tsv. Two guarded nonvirtual declarations keep class sizes and external includers unchanged. Move seven stand-ins to agree_pdb. All seven owners passed relocation and behaviour checks, six by object equality and one by leaf equality.`
