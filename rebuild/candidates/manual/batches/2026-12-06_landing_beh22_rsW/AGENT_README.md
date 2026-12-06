# runs/rsW (agent BEH22, 2026-12-06): the 0x00838BA0 CThingGameObject::WorldUpdate group (T3 nf315 line 1280 + nf386 line 2872, port)

PRIORITY beh22 item 2. This run is the port for two T3 lines, both naming 0x00838BA0:
- nf315 line 1280: "all three bind a byte-returning GetState ...".
- nf386 line 2872: the 0x00838BA0 -> 0x00838AA0 binder, held on a local base.
It is independent of held_rsVd (no shared address, header or table line; trksim alone and stacked give the same 6 moves), so either order. HEADERS/ holds four headers, each copied from HEAD and
add-only (`logs/HEADERS.diff`: 29 added, 0 removed).

| address | old self | new self (Ego_r + FableWin) | grade (strict headers + strict leaf) | test (registered pattern) |
|---|---|---|---|---|
| 0x00838BA0 | `?EditWorldUpdate@CThingCreatureBase@@QAE_NXZ` | `?WorldUpdate@CThingGameObject@@UAE_NXZ` | RELOCATION_MATCH | PASS `EDITWORLDUPDATE_OK` |
| 0x0083B9E0 | `?WorldUpdate@CThingHolySite@@QAEEXZ` | `?WorldUpdate@CThingHolySite@@UAE_NXZ` | RELOCATION_MATCH | PASS `0083b9e0_TEST PASS` |
| 0x0083D060 | `?WorldUpdate@CThingMarker@@QAEEXZ` | `?WorldUpdate@CThingMarker@@UAE_NXZ` | RELOCATION_MATCH | PASS `0083d060_TEST PASS` |
| 0x0083D700 | `?WorldUpdate@CThingPhysicalSwitch@@QAEEXZ` | `?WorldUpdate@CThingPhysicalSwitch@@UAE_NXZ` | RELOCATION_MATCH | PASS `0083d700_TEST PASS` |

## Identity (retail)
- Retail vftable slot 19 is 0x0083B9E0 in ??_7CThingHolySite 0x012452DC, 0x0083D060 in ??_7CThingMarker 0x01245524 and 0x0083D700 in
  ??_7CThingPhysicalSwitch 0x01245644. It is 0x00838BA0 in ??_7CThingGameObject 0x01244F7C and ??_7CThingVillage 0x012451BC.
- Slots 8 and 37 cross-check the classes against the landed rsG / rsV owners: slot 8 is 0x0083BA20 / 0x00838A40 / 0x0083D6F0, slot 37 is
  0x005298E0.
- Every spelling is public virtual `UAE_NXZ` in both Ego_r and FableWin (addresses in each row).
- 0x00838BA0 is `call 0x006A6880 (CThingPhysical::WorldUpdate) ; test al,al ; je ; mov al,1 ; ... ; call 0x00838AA0 (UpdateStandingOnThing,
  protected, Ego_r + FableWin IAE) ; xor al,al`, 27 bytes.
- **The three `== 1` binders** are each `call 0x00838BA0 ; dec al ; neg al ; sbb al,al ; inc al ; ret` (14 bytes). They are
  `if (CThingGameObject::WorldUpdate() == true) return true; return false;`. Probes measured on VC7.1:
  - this spelling gives exactly those bytes;
  - `return CThingGameObject::WorldUpdate() == true;` (and `bool r = ...; return r == 1;`) gives `sbb eax,eax ; inc eax`, 13 bytes;
  - `return CThingGameObject::WorldUpdate();` gives a tail `jmp`.

  The old rows' "byte GetState" model was a stand-in for this bool compare.

## Headers (add-only opt-ins, declarations only, no layout change)
- CThingGameObject.h `FABLE_RETAIL_CTHINGGAMEOBJECT_UPDATESTANDINGONTHING`: `protected: void UpdateStandingOnThing();` (0x00838AA0). WorldUpdate
  itself comes from the landed `_OVERRIDES` (slot 19).
- CThingHolySite.h / CThingMarker.h / CThingPhysicalSwitch.h `FABLE_RETAIL_<CLASS>_WORLDUPDATE`: `public: virtual bool WorldUpdate();` (slot 19).
  Each sits before the class's closing brace; the static asserts there are already pinned (`FABLE_STATIC_ASSERT_AT`).
- None of the four is in BRIEF_DEF18.md's set, which is engine/COpinionReactionManager.h and stlport/fable_containers.h.
- hdrcheck2 (`logs/hdrcheck2.txt`): every pre-existing macro is `=same`, including `default=same` for each header. DIFF appears only on the
  three new `_WORLDUPDATE` macros. `_UPDATESTANDINGONTHING` reads `=same` because it sits inside the FABLE_RETAIL_CTHINGGAMEOBJECT branch.
- Includer proof (`logs/incproof.txt`, ppid.py over the four headers): 1,762 includers (11 level-1 headers), 0 differ, 0 overlay pp errors.

## Checks
- vland strict headers + strict leaf, `--recheck-landed`: 4 RELOCATION_MATCH + PASS, no WARN, no RELOC_IDENTITY (`logs/vland_new.log`).
- pk_all: 0 EQ / 0 NEQ / 0 NOADDR on every object, since none emits a COMDAT copy.
- vtgate2: GATE2 OK on all four objects. They store no vptr, so they emit no vftable and there are no derived slot lines.
- Relocation pairs (`logs/pairs.txt`) and TABLE_CHANGES.tsv:
  - 2 replaces: 006a6880 `?Helper1@CThingCreatureBase@@QAE_NXZ` -> `?WorldUpdate@CThingPhysical@@UAE_NXZ`, and 00838aa0
    `?Helper2@CThingCreatureBase@@QAEXXZ` -> `?UpdateStandingOnThing@CThingGameObject@@IAEXXZ`. Each new spelling is its target's own self.
  - 3 deletes: the made-up `?GetState@<Class>@@QAEEXZ` lines at 00838ba0. `?WorldUpdate@CThingGameObject@@UAE_NXZ` is already tabled
    there with witness 006666a0, so an add would be a dup.
  - apply_table on a copy after held_rsVd's: 0 misses, multi-target 22 -> 22.
- NF532-4 identity: none of the four new selves is bound at another address or is another landed row's `// Leaf:`.
  `?WorldUpdate@CThingGameObject@@UAE_NXZ` is tabled only at 00838ba0, which is its own address.
- Tracker (trksim on rsW alone, and stacked on held_rsVd with the same result, with SELF_SYMBOLS + TABLE_CHANGES; no relabel, since the manifest already names all four
  WorldUpdate): EXPECTED_MOVES.tsv lists 6 moves.
  - 0x006A6880, 0x00838AA0 and 0x00838BA0 go from split_fixable to agree_pdb. So 0x006A6880's binder spelling (PRIORITY beh21 item 4)
    and nf386's 0x00838AA0 binder close here.
  - 0x0083B9E0, 0x0083D060 and 0x0083D700 go from agree_unverified to agree_pdb.
- land_check pre:
  - The no-claim copy stops only on this run's own T3 lines (`00838ba0 T3 nf315,nf386`).
  - The port copy with `T3PORT="nf315 nf386"` gives PASS: screen, holds, results, stale and the HEAD grade + pk
    (`logs/land_check_pre_port.log`).
- ppcheck: not applicable (no Alloc row).
- Tests: new behaviour tests on retail member names (test-local models). The binder tests include a base byte of 2, which reads false, so they check the `== 1` compare. Each prints the row's registered PassPattern; for 0x00838BA0
  that is `EDITWORLDUPDATE_OK`.
- T3 lines this run closes: nf315 line 1280 and nf386 line 2872 (both 0x00838BA0). nf303 line 745 (0x006A6880, "every stand-in table line
  binds through a made-up scope") also has no stand-in binder left after this run's replace. The coordinator should check it.
