# SR11: CThingSearchTools, GetEvent, FindValueIndex and other game-class rows (28 rows)

Names: PROPOSALS.tsv (checker OK): 26 PROVEN, all in both Ego_r and FableWin; 2 DESCRIPTIVE (00c17740, 00c32160: libpk is in no PDB set and no SDK).
Routes: ROUTES.tsv (39 lines). HEADER TRIED_OK 3; OPTIN TRIED_DIFF 1; OPTIN TRIED_OK 18; OWNER TRIED_DIFF 1; OWNER TRIED_OK 16.
Every source in recipes/ has its Leaf line; RECHECK.tsv is the uniform check. recipes/homes/ = new pick-any homes (explicit instantiations).
recipes/headers.patch = guarded, add-only opt-ins and 11 new headers, against $T/rebuild/include.
It applies cleanly. One existing line changes: the #if above the CFilter_Bind3 operator gains `|| defined(FABLE_RETAIL_CFILTER_BIND3_INLINE)`.

## Recipes that generalise
1. CThingSearchTools templates: drop the row-local models, use the shared headers plus the matching body opt-in of engine/CThingSearchTools.h
   (LEAFBODY, ALLTHINGSBODY(+_EGOD), FIRSTTHING_BODY, BESTTHING_BODY(+_NULLTEST), ORIGINAL_ROUGHAREA set), filters by PDB name, empty filters with their
   std::unary_function base, bound filters as GFFilter_BindN temporaries. The caller matches and emits the identical pick-any copy.
2. Ordinary members whose caller holds a same-TU stand-in: a plain declaration always leaves a small register or slot difference (0058509f 66v64, 005eeee6 168v158,
   0095d590 514v501, 0056be00 574v574 ...), because VC7.1 uses the callee's summary. The route is an Option S unit: home + callers in one TU, home the lowest address.
   Eight units match (GETEVENT, PKCTR, ABIL, CARRY, FIREPT, MESH, CAMBLD, INVENT). If the callee passes the local on to another template, that body must be
   visible too (0095d590: GetAllThingsInRoughArea).
3. libpk holder templates: members defined after the class and not `inline` are pick-any, called and visible (libpk/PKCAutoDelete.h).
4. A size-mode home called by a /O2 row: per-T _SIZE_BODY block (HasTC AI creature 0065f744, CDefPointer<const CCreatureDef>, CDefPointer<const CExpressionDef>).
5. `if (a && b->f(Temp()))` makes a hidden flag slot; nest the ifs. An empty filter class WITHOUT a base stores a zero byte when written `X()` (retail does so for
   CEventFilter_HitEventWithNoWeapon), WITH a base it does not.
6. vector<long>::operator[] const in a size TU emits an unequal copy of 0040f220: use begin()[i].
7. `obj->ptr->Virtual()` through an inline accessor loads the pointer straight into ecx; through the raw member it goes by eax (0075daa0, 7 lines of difference).

8. Rule 3(b) for a small member (006e8520 GetRing): body in a guarded header opt-in, home = address-of helper, callers use the opt-in. The body also removed the
   137v139 residue of 006e93c0 that the declaration left. Check callers for a strong copy under the RIGHT name: bind.tsv and HIDDEN.tsv do not show those.

## Notes for builders
- Units (one TU, lowest address owns): ab_ (005edea3), ca_ (006a2220), cm_ (0075d940), ev_ (008d1130), fi_ (0095d4c0), in_ (00582027), me_ (00a9b030), pk_ (00c32160).
  The per-address files differ only in the Leaf line. ev_008d48f0 / ev_008d49b0 name the leaf by a fragment (the ?A0x hash depends on the path). ab_ and in_ carry optimize pragmas: home size mode, `y` off / on as in the file.
- engine/CThingSearchTools.h is also edited by SR6; my block (BESTTHING_HASTC_AICREATURE_SIZE_BODY) is separate and guarded, at the end of the file.
- PAUSE: 00c17850 (PKCAutoDelete Release) is in A_INFLIGHT.txt. 007fdb10 (stand-in kept by 007fd580) is a LANE_B5 row.
- Pending kits that already list my callers: 00502170 (P2_BF_1, CX1_PDBSELF_2), 0056be00 (P4A_R11B2, LF6_CPCALL_2), 00c322e0 / 00c32470 / 00c32cd0 (CX_D8_PKCTROperations_1),
  008d1130 (P4A_E3A).
- Outside rows EDITED, claims needed: RING 006e93c0 006e89b0 006f2c00 006f2de0; PKAUTO 00c16ce0 00c16d90 00c16f00 00c17640 00c17940; CAMFOCAL 00853ba0; GETEVENT 008d1130;
  ST_008e3eb0 0095b820 (unequal copy under the right name); ST_0056d050 00921630 and 0096c2e0 (UNTRIED). All but the last two have recipes.
- HIDDEN.tsv: my 7 lines (4 on 00c17740, 3 on 006e8520) are edited in their kits. The 3 GetRing lines carry the right name; the issue is their own inline copy. 005fbd90 uses one inline_depth(0) region.
- An earlier 00963640 trial hung cl.exe (missing FABLE_RETAIL_CDEFSTRINGTABLE, fatal error in CDefString.h; cause inferred). The recipe does not.

## Open
- 0056be00 (for 0056d050): caller matches; the inline clears emit 3 speed copies of size homes (004855a3, 00485aa7, 00485d25). Landed 00621720 emits the
  same three, so this needs the acceptance that row has, or a size-body form. FORCEINLINE does not stop the emission.
- 00502170 (for 00501d30): 404v383 in the unit. The vector address escapes through vector<CWideString>::resize 0x00412B70; its real body must be visible.

## Rulings needed
- GetEvent rows 008d48f0 / 008d49b0: the unit grades RELOCATION_MATCH with the PDB filter names; landing depends on the hash-stripped ?A0x compare (EXTRA_RULES GetEvent ruling, account A).
- Descriptive class PKCAutoDelete<T> with T = CBankData, and FindValueIndex / FindKeyIndex on PKCTRArray with CTypedListBase: accept as descriptive.
