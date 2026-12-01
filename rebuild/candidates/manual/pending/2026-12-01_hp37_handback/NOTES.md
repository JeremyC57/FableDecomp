# HP37 notes (2026-12-01; header round continued from HP36)

HEAD history this round: 5c6c15eccf -> 2d04a754c2 (NF566) -> 9e5f3ba28b (HP36 u1) -> 24020883b3 (hp37_u2) -> 6a897337fb (hp37_u3).
Units u4 / u5 are graded at 6a897337fb against the coordinator's base lhp37b/post_trk/trk/after.json. My sandbox re-run of that base differs from it in 0 records.

## Units
| unit | item | rows | status | headers |
|---|---|---|---|---|
| hp37_u2 | 1 RHP34-3 | 9 | landed 24020883b3 | none |
| hp37_u3 | 2 F567-1 / -1b | 2 | landed 6a897337fb | CThingCompare_..., CAIStateGroup_EnemyCreatureBase (in the repo now) |
| hp37_u4 | 3 F567-2 | 3 | landed 4595ddac5e | engine/CDriveManager.h (FABLE_RETAIL_CDRIVEMANAGER_INITIALISE) |
| hp37_u5 | 4b F-HP36-1 | 3 | landed 4c160a44af | CStreamingFontBankStateBlock.h, CFontBankStateBlock.h (new opt-ins), CShaderBankStateBlock.h (NEW) |

| hp37_u6 | 4 F564-4 | 2 | handed back | engine/CIntelligentPointer.h (FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW_ITEM_FIRST / _BODY) |

HEADERS/ and HEADERS.diff now hold only u6's CIntelligentPointer.h hunk. The u4 / u5 headers landed; copies are in landed_headers/u4u5.

## RHP37-3 (ruled): a new header flips strict on same-named row-local classes
- u5's CShaderBankStateBlock.h adds a SHARED_HEADER_AVAILABLE warn to 6 landed rows; 0x00B50C60 flipped to strict HEADER_POLICY.
- Ruled DEBT. 0x00B50C60 is an identity HOLD.
- The other five are HEADER_QUEUE's 'RHP37-3 CShaderBankStateBlock users'. They are NOT include-only: they read State.ShaderTarget /
  EnableShaderOptimisation, so the port needs a typed CStateBlock State under a new opt-in (RN567-1 shape).

## Process slip (u6)
- The first u6 link-extras compile (work/cen_u6) and definer link ran while LANDING_IN_PROGRESS was up. My check printed the marker but
  did not gate the command.
- Both results are void and are re-run after 'HEAD moved' (LOCKS.txt note).

## Method notes
- Layout gate: repo tools/decomp_pipeline/linux_lane/lane_tools/layout/laymove.py (RHP37-2, accepted and committed 748dcd5d96).
  My copy is tools/laymove_hp37.py (r2, identical logic).
  - u5: the HEAD rows used 8-byte local views. Class sizeof is not a gate pair there: no row uses it, and the State length is an immediate in the raw-equal leaf.
  - That sizeof comparison is kept as information only, in LAYMOVE_u5_sizeof_info.tsv.
- MakeOne: 0x009A6E80's construction helper is `MakeOne_009a6e80()`. A plain `MakeOne()` would add one more strong ?MakeOne@@YAPAXXZ to the
  539-row debt (BRIEF line 185). The suffixed form is the landed precedent (about 45 rows) and links with 0 added duplicates.
- u5 DEPARTURE: EXPECT.txt was written after the tracker run. It quotes my pre-run expectation and labels it as such. The run matched it.
- Tracker sandbox: tools/trkdry.sh. tools/trkcmp.py compares against the coordinator base and lists NEW_SPLIT.
- Disk was tight (about 1.8 GB free). Old sandboxes (trk_u2 / trk_u3 / eq3, and the equiv trees) were removed with clean.py.

## Not done (time / budget), in scope order
- Item 4 remainder:
  - F564-4 (0x00932990 + 0x00933250): HP35's held drafts (held/rows, held/HEADERS) were in the lost scratchpad. A port must be redrafted from
    scratch: engine/CThing.h with fable_string.h under FABLE_RETAIL_CCHARSTRING, plus the CIntelligentPointer.h raw-item-first operator==
    opt-in from NF564 FOLLOWUPS F564-4.
  - F564-2 / F564-3.
  - RHP34-4.
  - F565-1..5.
- Item 5: HEADER_QUEUE.
