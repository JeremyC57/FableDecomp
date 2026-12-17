# Agent C (PLAN5 lane C) pause state, round 5, 2026-12-17

Round-4 note: PAUSE_STATE_round4.md (earlier: _round3.._round1). Owner rule: agents never commit or push; kits go to $S/p4c/kits/<KIT>/ + SendMessage "main".
Round-5 scripts: gate5.sh / dry5.sh / dry_check5.sh / reset5.sh (fixed to call the *5 scripts; worktree $S/wt_p4c5, removed at pause;
recreate: `git -C /home/user/FableDecomp worktree add --detach $S/wt_p4c5 origin/FullDecomp`). Run under $S/gate_slot.sh, in background.
Round-5 work dir: $S/p4c/r5 (edit.py token renamer for the CTCAIScratchpad family, C3.tsv, DECISIONS.tsv, build.sh, edits.patch, logs).

## Round 5 kits
| kit | base gated | rows | moves | status |
|---|---|---|---|---|
| P5C_C3_2 | 12f5afaa90 | 14 | 5 split_unknown -> agree_pdb (013bae18/19/1a, 013833d0, 013bae25: CTCAIScratchpad::<Name> Ego_d statics) | handed to coordinator |

## Lessons (round 5)
- CGameScriptInterface Set/Get flag bytes are Ego_d CTCAIScratchpad public statics (?<Name>@CTCAIScratchpad@@2_NA); header switch
  FABLE_RETAIL_CTCAISCRATCHPAD_SCRIPT_FLAGS (P5C_C3_2) declares 8 of them. Row preamble: #define FABLE_RETAIL_DEF_CLASS_BASE,
  #define the switch, #include engine/ETCInterfaceType.h, engine/CTCAIScratchpad.h.
- cl under wine SPINS (no exit) on #error: a small file timing out = probably a missing FABLE_RETAIL_* guard define (CDefPointer.h).
- Pre-check compiles: tools/.../c32x/fx/cc.py with C32X_CC_TIMEOUT=400, xargs -P3, in background; box load can be 10+.
- uchar-param stand-in Set rows keep the byte store as *(unsigned char*)&Class::X = val (bool assignment normalises).
- Other CTCAIScratchpad Ego_d statics exist: BettingAccept/Active/Amount, CountBetMoneyDown, GlobalTargetingDistanceOffset, TradingPriceMult, gossip maps.

## Queue (next)
1. C3 identifier records left ($S/p4c/r4/c3id.tsv). T3 now: 013bae1b, 013bae1c, 013833d8 (header has the names; respell when binders
   use shared headers). Other clean-lane candidates seen, not done: 01399d44 (PDB `ZBUFFER_PARTITION_MAIN_SCENE_START` const float, header
   const with per-TU dynamic initializers; binder 00b314e0 g_DefaultZBufferStart MA: type change), 013d2890 (PDB ?Identity@CMatrix4x4@@2V1@B
   const; binders 01224340 (A spelling) and 00adf300), 013b8a2c (PDB ?GeneralAttitudeToAnimName@CConversationAttitude@@0V.. PRIVATE; binders
   use public 2V / g_AttitudeAnimNames: needs header access), no-PDB ties: 01382998, 0137cdf0/fc/08, 013984d0, 013ca868, 013ca8a0, 013ca9f8,
   013d2e08, 013b8b04, 0129ba48 (most-binders or behaviour basis + descriptive line).
2. ??_G/??_E item (brief 2), findings so far (no kit yet): the home rows 00af8a40/8a70/8ca0 already spell ??_G (leaf lines), and the
   43-byte scalar-only retail body (flag&1 test, no array branch) confirms ??_G is retail's vftable target. The ??_E bindings come from the
   constructor rows 00af8700/89f0/8b40 (reloc_bindings: ??_E.. bound by them): their local class model declares the virtual destructor out
   of line, so VC7.1 references ??_E in their vftable. Fix route: move the ctor rows onto engine/CDynamicObjectHeap.h with
   FABLE_RETAIL_CDYNAMICOBJECTHEAP_DTOR_INLINE (retail's inline dtor) so their vftable takes ??_G; their objects then gain ??_G COMDAT
   copies (whole-object objeq will not pass, needs the gate's pick-any copy booking or leafeq; check how the gate books "no-home pick-any
   copies"). Then the thin rows 0122ac70/ac90/acb0 can be built (their ??_G copies would agree with the home). Ask main if the extra-COMDAT
   proof is acceptable before building.
3. Header rounds by unit (CDefinitionManager 69 first), Phase P per closed unit; brief item 4 open addresses.

## Coordinator ruling on item 2 (received at pause, 2026-12-17)
P5C_C3_2 committed 40db61ae61 and queued; the cl-#error gotcha is in GOTCHAS (c72458a062). Item 2 finding confirmed: fix the constructor
rows 00af8700 / 00af89f0 / 00af8b40 (drop each local model for engine/CDynamicObjectHeap.h, or declare the destructor as retail's class
did: inline) so the vftable slot binds ??_G, and build the three ClearCachedDefs thin rows 0122ac70/ac90/acb0 in the SAME kit if the
??_G copies line up (~6 moves, one kit, name P5C_HEAP_2). If a constructor row's leaf moves, T3 it with that reason. This is the next item.
