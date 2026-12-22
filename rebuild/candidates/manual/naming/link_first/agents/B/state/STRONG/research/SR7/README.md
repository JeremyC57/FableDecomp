# SR7: GetDef, GetSubDef, CCompositeBlendDesc, vector / list helpers (30 rows)

Counts: names 27 PROVEN (17 PDB, 10 STLport), 3 OPEN. Routes 48: OPTIN 41, HEADER 3, OWNER 2, DECL 1 (all TRIED_OK), OPEN 1.
Files: PROPOSALS.tsv, ROUTES.tsv, NAME_FIXES.tsv (26), recipes/<caller>.cpp, recipes/headers.patch (guarded, add-only), RECHECK.tsv.
Homes with a new source: try/<home>.cpp (0042aeda 0042b374 00450a3c 004858b7 004b96f0 00512e60 00513160 0056d0c0 00593666 005ba48a 005f89f2
00655cdc 006f0e10 006f0ef0 0071f930 00721060 00a6b620).

## Recipes that generalise
- GetDef caller: FABLE_RETAIL_ CCHARSTRING, CDEFSTRINGTABLE, DEF_CLASS_BASE, CRESOURCELIST, CDEFINITIONMANAGER,
  CDEFPOINTER_SETDYNAMICCAST_REREAD and one body opt-in (GETDEF_GLOBAL_BODY for GetDef(long)). Drop the local CDefPointer,
  CDefPointeeBase, CDefinitionManager and T; the other local models of the row can stay (0089f4a0, 00836260, 004fe7f0).
- GetSubDef<T> caller: CDEFCLASSBASE_GETSUBDEF_BODY, CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY, T with an inline StatGetTypeName.
- vector<Def>::operator= in a size TU: only `#pragma optimize("s", on)`, STLP_FALSE_TAG_POD, visible noinline __destroy_aux
  (without the visible body the tag's zero store stays), STLP_UNINIT_COPY_FORCEINLINE. See 0047832d; variants 0046ed15, 004788ca.
- vector copy constructor called: STLP_VECTOR_COPY_OUTOFLINE. Fill constructor called: STLP_VECTOR_FILL_NOINLINE. Size
  constructor called: STLP_VECTOR_SIZECTOR_VISIBLE_NOINLINE. Two-argument sort called: STLP_SORT2_FASTCALL.
- An empty tag that retail homes in a dead argument slot (`lea eax,[ebp+0xf]`) needs the callee's body visible (find 00655cdc).
- _Rb_global increment / decrement copies: RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27 + RB_GLOBAL_DECREMENT_SIZE_BODY.
- Speed TUs call ~list, size TUs call ~_List_base.
- Put every define before the first include: CVectorMap.h already pulls in fable_containers.h.
- A size pragma goes after the headers when a non-template inline (such as _List_iterator_base::operator!=) must keep its speed body.
- GOTCHA: `#error` in a header hangs cl under wine (CDefString.h without CDEFSTRINGTABLE). Try new sources with a short limit first.

## OPEN names
- 004b96f0: it is ~list<CIntelligentPointer<CThing> >, but 004b8940 holds that name and is ~_List_base. Needs the swap.
- 009d2a40: the present name vector<unsigned char>(n, val, a) is right, but 00567560 holds it too; 00567560 is the vector<char> one.
- 00c37bd0: visitor class of the sound library; no name in any PDB, RTTI, string or SDK. Its caller 00c37c40 is the only OPEN route.

## Rulings needed
1. Swap: 004b96f0 -> ~list, 004b8940 -> ~_List_base (edits 004b8940 and binders 004e0080 004e0122 004e1437 004e1856 0065b598
   004e74f8 004e1261). 00944730 waits for it.
2. FableTextureLayerRecord in CTCHeroMorph.h (guarded): a scaffolding record that gives the uninitialized copies 00720270 and
   00720310 their plain dword moves. Accept, or leave those two copies of 00721a50 declared only.
3. The CTCHeroMorph unit (recipes/0071de80.cpp) holds five functions; 0071d3b0 0071dbd0 0071cf70 0071c120 would become thin
   Option S rows that include it.
4. A descriptive class name for 00c37bd0, if one is wanted.

## Landing order
1. Alone and clean: GETDEF_* , GETSUBDEF_CCREATURESTATSDEF, COMBATMANAGER, COMPONENTVECTOR_COPY, COPYBACKWARD_CSI,
   PERCEIVERS_FIND, TEXTUREMANAGER_INIT, THINGLIST_00944E80, VECTOR_ASSIGN_DEFS (with the self respellings of NAME_FIXES).
   In GETDEF_CEXPRESSIONDEF, 008954a0 waits for 0084b010 (held by A).
2. BYTEVECTOR_FILL with 00567560 respelt.
3. CTCHEROMORPH as one kit, with recipes/0071fcf0.cpp and recipes/00beeda0.cpp (their unused copy of 005ba48a differs today).
4. THINGLIST_004B96F0 after ruling 1.
