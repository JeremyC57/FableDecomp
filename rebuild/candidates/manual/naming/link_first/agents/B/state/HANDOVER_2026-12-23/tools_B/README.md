# B's own checks that ran before the gate (copies as they were, 2026-12-23)

They were written for B's machine: `<S>` stands for the lane root, `<S>/sr` for B's folder, `<S>/wt_coord` for a clean checkout of FullDecomp. Set the paths before use. None of them replaces a gate step.

| File | What it does (its own first line) |
|---|---|
| strongpre.py | Use: python3 strongpre.py TREE NEWOBJ_DIR HEADOBJ_DIR WORK_DIR [HAND.tsv]   (before a build; about 1 s per home it has to compile) |
| clash6b.py | clash6b.py NEWOBJ_DIR HEADOBJ_DIR WORK_DIR HAND.tsv : (env3) every definition in a kit object of a name that another row owns and whose home is strong. Two kinds stop gat |
| outdiff.py | Use: python3 outdiff.py TREE NEWOBJ_DIR HEADOBJ_DIR WORK_DIR HAND.tsv   (before a build; compiles each landed object that holds a copy once into WORK_DIR; needs LT set as |
| debtpre.py | debtpre.py KITFOLDER [NEWDIR HEADDIR] : gate step 5's "debt changed" before a build: copies whose bytes differ between HEAD's object and the new one and that |
| vtpre.sh | vtpre.sh KITFOLDER : gate step 6 (class tables: vtgate2.py + vtbetter.py) on the TRIAL objects, before a build. |
| lmpre.sh | lmpre.sh WORKDIR DRAFT.cpp... : local_models.py on drafts BEFORE a build (from B4's tools/lmpre.sh). Address = last 8 hex digits in the file name. |
| selpick.py | Use: python3 selpick.py TREE NEWOBJ_DIR HEADOBJ_DIR WORK_DIR   (before a build; same arguments as outdiff.py without HAND.tsv, the same WORK_DIR can be used; needs LT set |
| selpick.sh | selpick.sh KITFOLDER [TREE] : selection check over a WHOLE kit, before the build (program: sr/selpick.py = B6's tools/selpick.py, gate step 6b). |
| selfkeep.py | selfkeep.py KIT... : a TABLE_CHANGES delete/replace of a spelling that the target's own landed row has as its self at FullDecomp, while the kit does not edit that row |
| usedchg.py | usedchg.py 'NEW{}/out' 'HEAD{}/out' ADDR.. : used differing copies that a row's new object adds or changes against its HEAD object. |
| hdr_claims.py | headers edited by a kit against the newest claim of each header; list lines with commas are read too |
| claims_newest.py | newest claim line of each address / header path (docs/COORDINATION.md section 2: the newest line for an item wins) |
| kit_overlap.py | kit_overlap.py : rows and headers that stand in more than one waiting or open kit (FILES.tsv of built kits, KIT.tsv of drafts) |
| hdrreach.py | hdrreach.py KIT.. : before a build, which landed rows does the kit's headers.patch reach (preprocessed text differs from HEAD's)? Runs lane_merge/equiv_check.py on the in |
| inert_check.py | inert_check.py : with every opt-in that is new in the merged headers undefined, is each changed header the same code as before? Comments and blank lines are ignored. |
| precheck_7b.py | usage: precheck_7b.py PF_FOLDER [KIT_FOLDER]   (PF_FOLDER holds lv/ and own_head/ of a pre-check or gate run; reads only; exit 1 when a clash is gained) |
| callers.py | callers.py exe target_hex... : every E8/E9 rel32 to the target inside executable sections, with the catalog function that holds it |
| hidden_binders.py | hidden_binders.py : for every STRONG_LIST address, landed objects that reference or define a wrong spelling of it but that the binder index and ROUTE_ROWS do not list. |
| review_kit.sh | review_kit.sh KIT : coordinator's review - logs, freshness, hygiene, separate regrade of every staged row source with the kit's own headers |
| orph.sh | orph.sh ENV KIT : steps 0 to 3d (orphaned spellings) of the tree's own land_check.sh, which the pre-check (LAND_PRE=1) leaves out; then it stops. |
| locindex.py | locindex.py : one compile-free index of every landed object's symbols, from the shared orphan cache (newest entry per row): loc/defs.tsv and loc/refs.tsv (symbol <tab> ro |
| locations.py | locations.py LIST OUT [--rebind] : every place a rename or home change touches, from tables only (nothing is compiled, nothing in a repository is written). |
| samemodel.py | class/struct bodies defined in 2+ staged sources of a kit and absent from the HEAD version of that source |
| union_blocks.py | union_blocks.py BASE OUT LANE... : lanes that only insert whole blocks into BASE: put every distinct block at its place, in lane order. Prints a line for anything that is |
| right_copies.py | right_copies.py : for every STRONG_LIST address, landed objects that DEFINE a copy of it under its right (proposed, else current) spelling. |
| bind_index.py | bind_index.py ROOT CACHE OUT : (symbol, target, binder rows) at the tree's HEAD from the census cache; plus self per row. |
| needs_header.py | needs_header.py : preprocess every recipe against the clean and the merged headers; equal text = the recipe needs no header edit. -> NEEDS_HEADER.tsv; joined to KIT_GROUP |
| headneq.sh | headneq.sh KIT addr... : differing copies (NEQ) of a row at HEAD (wt_coord) against the kit's reviewed object; prints only what the kit gains or loses |
| census_fill.sh | one low-priority worker that fills the shared residual census cache for landed rows without an entry |
| labelcmp.py | labelcmp.py <symbol> a.obj b.obj : compare a COMDAT section; $L labels by (own section?, offset, class), all other relocation targets by name |
