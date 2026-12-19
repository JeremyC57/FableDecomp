# MC2_SFWE_1: the CScriptThing::SetFriendsWithEverythingFlag home 0x004AB060 emits pick-any (S2_SUBDEF-4 home fix for MC2_WA_1)

Gate (origin/FullDecomp cd3365ecef, 2026-12-19): KIT_MC2_SFWE_1_GATES_PASS. 0 new rows, 4 owners: regrade 4/4 MATCH / RELOCATION_MATCH with PASS
(strict headers + strict leaf; HDR_AS_HEAD 004ab060 and 00d55e90 keep HEAD's local models); pk_all NEQ 0 (owners' NEQ copies their HEAD
objects already have: 10, unchanged); vtgate2 3 OK; strong-definition pre-check 0 clashes; owner link (7b, 4 new owner objects + definer
0x00D4EFE0) 0 LNK2005 lines against HEAD's 5 (SetFriendsWithEverythingFlag defined by 00D3E2E0 / 00D4A270 / 00D4EFE0 / 00D55E90 and
already in 004AB060.obj), 0 gained; moves 0.

## The change
- The selection fix that EXTRA_RULES "A caller copy identical to a NODUPLICATES home" requires as the next kit after MC2_WA_1 (whose
  HOME_FIX_NEXT.txt lists 0x004AB060; main accepted that path on 2026-12-19, commit 7c7f6031df).
- One landed row changes, source only (OWNERS.tsv): 0x004AB060 ?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z. It was an
  out-of-line definition, a plain strong section. The callers that inline it (CCombatApprentice::Main 0x00D4A270, CWillApprentice::Main
  0x00D4EFE0, the melee / hanging-tree / hero-souls Mains) also emit it pick-any, from the ??_7CScriptThing their inline copy
  constructors build, so any link of the home with them gives LNK2005.
- The definition is now `inline`, with the body in the shape of MC2_WA_1's identical copy (`CScriptThing* imp = PImp.Data; if (imp)
  imp->...`, same 18 bytes as before). A scaffolding caller in an anonymous namespace (EmitPickAnyCopy) (`Fidelity: scaffolding, not retail`, never called)
  makes the object emit it, now pick-any (selection 1 -> 2). r16's address-taking form cannot do it here: the address of a virtual
  member is a vcall thunk (`??_9@$BBAM@AE`), not the function (tried: the object then has no copy). So the helper makes a qualified,
  non-virtual call, and a scoped `#pragma inline_depth(0)` round that helper alone keeps the call (marked as Inline-budget on the line after the new `// Leaf:` line, which strict-leaf grading needs: the catalog leaf was the bare name, which both functions contain).
- The test is unchanged. The local CCountedPointer model is HEAD's (HDR_AS_HEAD.txt).
- The three other callers whose TUs define the inline body (CApprenticeSpeedTest::Main 0x00D3E2E0, CCombatApprentice::Main 0x00D4A270,
  CQ_GuildTrainingMeleeScript::Main 0x00D55E90) emitted a 20-byte `if (PImp.Data) PImp.Data->...` copy, comdat_cmp DIFFERENT from the
  home. Now that the home is pick-any the linker could pick one of those for 0x004AB060, so each is respelled in place to the home's
  shape (one line plus a provenance comment): rows unchanged (RELOCATION_MATCH 9440 / 9388 / 1820 B), copies now IDENTICAL.
  MC2_WA_1's 0x00D4EFE0 already carries it. All five copies are identical (logs/CALLER_COPIES.txt).

## Proof
- Regrade MATCH (18 B); comdat_cmp of the new home copy against the four caller copies: IDENTICAL (selection, size, bytes, relocations).
- The owner link loses the 5 LNK2005 lines on the symbol (logs/land_check.log).

## Landing
- Queue subject: `land: MC2_SFWE_1, SetFriendsWithEverythingFlag's home emits pick-any like its callers, 0 rows, 4 respelt (missing-code kit MC2_SFWE_1)`
- Body: `The S2_SUBDEF-4 home fix after MC2_WA_1: CScriptThing::SetFriendsWithEverythingFlag 0x004AB060 becomes an inline definition emitted pick-any through a never-called scaffolding caller, so it links with the identical copies its inlining callers emit instead of giving LNK2005. The three caller TUs that emitted a different 20-byte copy (0x00D3E2E0, 0x00D4A270, 0x00D55E90) are respelled to the identical body, with the rows unchanged. The owner link drops its 5 LNK2005 lines on the symbol. Bytes and relocations are unchanged (MATCH, 18 B).`
