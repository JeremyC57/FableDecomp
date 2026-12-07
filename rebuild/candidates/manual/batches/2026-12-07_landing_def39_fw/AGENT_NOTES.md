# Agent DEF39 (2026-12-07): the def lane after DEF38 (worktree wt_DEF39)

## Status (runs/, land_scripted format; land_check pre run by me on each: PASS after the claim check)
| run | rows | what | state |
|---|---|---|---|
| runs/fw | 6 | F38-2: the outside binders of 0x005BC66F / 0x005BF4ED / 0x005BFB01. Full ports of the five witnesses 0x005FD0B0, 0x0061B5F0, 0x00576C39, 0x005C2E82, 0x005C99FD onto their shared headers (four add-only opt-ins), + 0x005CBDFA respelt to FableWin operator==<CThing> | READY (R39-2); relabel |
| runs/qa | 3 | the skipped global respells: 0x0068E3C0 / 0x0068E450 / 0x0068E4D0 read ?ItemIndex@ / ?ButtonIndex@CInputProcessQuickAccessItems@@0JA (Ego_d PUB32, one PDB) | READY |
| runs/gn | 1 | the skipped respell 0x005BFA44 GetAllNonEmptyInventoryItems (narrow) | READY (R39-1); relabel; HAND line (0x005BFD5E, R39-4) |
| runs/ie4 | 2 | F38-3 first half (0x0057832D's CBase table 4 slots, narrow) + 0x005792BF list<CSliderAnimator> ctor (new add-only fable_containers.h opt-in) with 0x0057832D's Animators typed | READY (R39-1); relabel |
| runs/ad | 4 | scope 2: the dtor 0x005F3CFE (full port, vtmi GATE2 OK) with its three member-dtor selves 0x00579616 / 0x005F8FE6 / 0x005FA0E7 respelt | READY, `--release-t3 nf334,nf399`, T3_PULL.tsv; relabel; DEBT.tsv (R39-3) |
| runs/mc | 1 | R38-5: 0x0072DB90 declares the CTCInventoryMagic dtor (existing opt-in), the 97-byte NEQ copy is gone; link proof | READY |
| held | | F38-3 second half (primary table), 0x005BFA44's outside binders, the clear() selves, nf308 primary bases, narrow rows' header ports, campaign runs 4-5 | HELD.tsv |

## Landing order
The six runs are mutually independent (no shared row; the header changes are in different files: fw changes CTCInventoryQuests.h /
CTCInventoryExperience.h / CTCInventoryMap.h / CTCInventoryWeapons.h, ie4 stlport/fable_containers.h; no row of one run includes another
run's changed header under a changed macro). Suggested: fw, qa, gn, ie4, ad (`--release-t3 nf334,nf399`), mc. Relabels (fw, gn, ie4, ad:
headerless `address class name`) after `pre`. HAND_TABLE_CHANGES: gn's one line, after land (R39-4). (fw / qa first carried hand lines for pairs their own TABLE_CHANGES already add;
apply_table refuses a duplicate (symbol, target) pair, so they were dropped and qa's adds deduplicated: one line per pair. apply_table --dry:
0 misses on every run's TABLE_CHANGES and on gn's hand line.) T3_PULL: ad's two lines.
No DESCRIPTIVE_NAMES lines (every name is a PDB or std:: spelling; one-PDB names: 0x005CBDFA FableWin, the globals Ego_d, 0x005FA0E7 FableWin).
No HEADER_REQUESTS.

## Moves (each run measured with trkrun; all six together give exactly the sum, 16: runs/EXPECTED_MOVES_ALL.tsv)
fw 9 (0x005BC66F / 0x005BF4ED / 0x005BFB01 / 0x00576C0B -> agree_pdb, the four witness selves -> agree_pdb, 0x005CBDFA -> agree_pdb), qa 2
(the globals -> agree_pdb), gn 1 (0x005BFA44 -> split_fixable), ie4 1 (0x005792BF -> agree_std), ad 3 (0x00579616 / 0x005F8FE6 -> agree_std,
0x005FA0E7 -> agree_pdb), mc 0.

## Headers (all in runs/<run>/HEADERS with .diff; bases equal the repo's headers)
- fw: add-only, declarations only: CTCInventoryQuests.h `_PROCESSBUTTONBRELEASED`, CTCInventoryExperience.h `_PROCESSBUTTONBRELEASED`,
  CTCInventoryMap.h `_PROCESSBUTTONBRELEASED`, CTCInventoryWeapons.h `_ONITEMRETURNED` / `_CONFISCATEITEMS`. None is in BRIEF_BEH47's set
  (CTCInventoryExperience.h is in my set; the other three are claimed by no lane brief). hdrcheck2 default + every pre-existing macro =same;
  preprocess compare of all 240 landed includers (direct + via CTCInventoryClothing.h): same x240.
- ie4: stlport/fable_containers.h, a new `FABLE_RETAIL_STLP_LIST_BASE_CTOR_FORCEINLINE` branch only (my set: new #ifdefs). hdrcheck2 default +
  255 macros =same; preprocess compare of all 3,659 direct includers: same x3659.
- CWorld.h / CThingManager.h untouched.

## Carrier census (gen/census.py, 204 candidate rows, the new template / one-PDB selves 0x005CBDFA, 0x005F8FE6, 0x005FA0E7, 0x005792BF)
Two carriers: 0x005F9452 (map ctor) defines the ~_Rb_tree<EUISpellCategory> copy symeq-identical to the new 0x005F8FE6 (EQ); 0x005F3BCF (ab
ctor) defines a different ~vector<pair<long, CDefPointer<const CHeroAbilityDef> > > copy (cdecl __destroy_aux, /O2 cleanup) that will read NEQ
at 0x005FA0E7: runs/ad/DEBT.tsv, R39-3. No carrier of operator==<CThing> or list<CSliderAnimator>::list.

## Findings / recipe
- A qualified base call needs the base under FABLE_RETAIL_CTCINVENTORYBASE_VTABLE: the override spelling is U(virtual), and with the slot
  declared the call is direct (no `call [eax+..]`).
- The derived overrides of a slot first declared in a secondary base (NHeroInformationScreens::CBase) take `this` = that subobject, so the
  secondary table entries are the functions themselves (no thunks): 0x0057832D's CBase table needs only the three declarations.
- Map member destructors: FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY makes an owner's dtor call ~_Rb_tree directly (retail), _MAP_DTOR_DECL_ONLY calls
  ~map (the 5-byte thunks like 0x0057985B).
- ~vector of a nontrivial element in a size TU: DESTROY_AUX_FASTCALL_DECL + DESTROY_DISPATCH_FORCEINLINE (else /Os calls _Destroy).
- A ctor TU whose class model has no user-declared dtor emits the implicit one as a select-any COMDAT; if the dtor row defines it
  (NODUPLICATES), VC7.1 link refuses both orders (LNK2005). Declare the dtor in every TU of that class (runs/mc; FLAGS F39-1).
- The table keeps one line per (symbol, target): a second witness of the same pair is not an add (apply_table: `dup`), so a hand
  line for a pair the run already adds, or two in-run witnesses of one pair, must be one line.
- The ab ctor's model is reusable for its dtor: same opt-ins + CBase `_PASS22_DTOR` (inline ~CBase) instead of `_ORIGINAL_MEMBERS_PASS22`.
- 0x005CBDFA (operator==<CThing>) had a stand-in self for weeks while 0x0095EF80's landed object already emitted the PDB symbol: look for
  landed objects that emit a symbol before inventing one (the 0x00933250 precedent made it a two-line respell).

## Process disclosures
No git (the no-op shim only inside gen/trkrun.sh / trk.py's PATH; land_check ran without it). Writes only under $A. Every grade, compile,
gates (relsym + pk_all), vt, linkord and land_check call polled $S/LANDING_IN_PROGRESS (I added the poll to gates.sh); hdrcheck2 was polled by
hand; the vtmi / comdat / kept calls on existing objects did not poll (read-only). hdrcheck2 creates its system-header stubs under
$S/stubinc. No pkill; no background job. Grade dirs, tracker sandboxes and lc work dirs deleted at hand-back; x/ keeps small probes.
