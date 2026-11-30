import sys; sys.path.insert(0,__file__.rsplit('/',1)[0])
from common import *
I=tsv(W+'/INVENTORY.tsv')
# category -> (fix needed, package, end state, first-pass rate for agree_pdb, rate for agree_std/descriptive, basis)
M={
'A1a_caller_access':('respell the wrong caller(s): access / virtual letters in the caller\'s class model','P8','agree_pdb',.30,0,'guess; T1 gave 3 rename-only rows over two rounds (NF521 / NF522), ports 14 of 18 (NF524)'),
'A1c_caller_standin_class':('port the caller\'s stand-in class model onto the real class (header)','P8','agree_pdb',.50,0,'NF524 14 of 18 on screened rows, discounted for the unscreened census (571 needs_port)'),
'A1d_unlanded_fn_or_data_callers':('respell callers of a function / datum with no landed row','P8','agree_pdb',.30,0,'guess (no measured batch of this shape)'),
'A1o_caller_other':('port / respell the wrong caller(s); name or scope differs','P8','agree_pdb',.50,0,'as A1c'),
'A1s_caller_signature':('retype the callee declaration in the caller\'s model','P8','agree_pdb',.50,0,'as A1c; class-type retypes are ports (R491-4)'),
'A1v_vftable_binder_models':('port the vftable emitter (ctor / dtor row) so it emits the PDB `??_7`','P7','agree_pdb',.40,0,'guess; same edit as the emitter ports (HP25 / HP26 / HP28 units, 1-6 a round)'),
'A2_self_letters':('self access letters (Q/A/I, const) with every caller model','P9','agree_pdb',.10,0,'access route 0 of 64 (NF504); 25 of 27 behind T3 lines'),
'B1_emit_same_class_dtor':('emit `??_G` / `??_E` from the header class (HP29 / NF526 shape)','P1/P5','agree_pdb',.70,0,'HP29 15 of 15 where the header emits it; HP30 screen: 56 yes, 161 opt-in, 12 no of 240'),
'B1_emit_same_class_member':('respell the self as the RTTI-named virtual of its own class (port onto the header)','P2/P5','agree_pdb',.70,0,'NF524 14 of 18 (78%)'),
'B2_emit_class_move_dtor':('move the free-function / stand-in deleting destructor into the header class','P1/P5','agree_pdb',.60,0,'HP29 15 of 15 on already-emitting headers; HP30 opt-in share unmeasured'),
'B2_emit_class_move_member':('port the row from a stand-in class / free function onto the header class','P2/P4/P5','agree_pdb',.70,0,'NF524 14 of 18 (78%); generators 15 of 855 (HP6)'),
'C1_countedpointer_instance':('derive the pointee type, respell as CCountedPointer<T>::member','P11','agree_pdb (one-PDB) else descriptive',.25,.75,'guess; the drawer DeleteData / Reset rows (NF515-NF523) closed 2-4 a round by hand'),
'C2_stl_instance':('unify callers on the std instance (element type proof), self already std in 1,795','P10','agree_std',0,.50,'guess; no measured batch; binder edits are ports per the T1 census'),
'C2s_stl_standin':('replace the stand-in container (CRetailVector / list_T_ / CRetailTree) by the STLport instance','P10','agree_std',0,.35,'guess; HP19 / HP20 LowerBound copies EQ 1 per round'),
'C3_invented_template':('one identity ruling per shared made-up template, then a generated respell','P12','agree_pdb or descriptive',.20,.80,'guess; 645 share 6 names (NF498 SHARED_NAMES.md)'),
'C4_engine_fn_template':('template argument from the caller; self already `??$` in 187','P12','descriptive (PDB has no instance) or agree_pdb',.10,.90,'guess'),
'D0_unlanded_vftable_or_datum':('names follow the emitter row\'s class model (vftable / datum of a stand-in class)','P7/P13','descriptive; 21 have RTTI + PDB',.03,.97,'rtti-vtables-full join: 21 of 307 vftable targets carry an RTTI class with a PDB `??_7`'),
'D1a_static_initializer_E':('tracker anchor rules (R498-2, R501-1, R502-4/5); no row edit','P0','agree_std',0,.60,'R498-2 78 + R501-1 28 + R502-4 15 closed; NF501: 121 of 253 wait on their datum'),
'D1b_tail_thunk':('thunk rule anch_th (NF505) + thunk units','P0/P12','agree_std',0,.50,'NF503 5 units, NF504 +6, NF505 +15'),
'D1c_eh_unwind_funclet':('tracker rule: a funclet thin row has no name of its own; status follows the rule, not the parent\'s self','P0','agree_std (ruling RP-1)',0,1.0,'768 rows are `// EH unwind funclet @` thin rows of a parent TU (sampled); no PDB public symbol exists for a funclet'),
'D2_placeholder_class':('one research pass (object order / size, callers); else a registered best guess','P13','descriptive',.05,.95,'R497-1 / R502-4 object-order closes: 2-15 a round'),
'E1_self_rename_same_scope':('rename the self inside its class (+ callers as a unit)','P6','agree_pdb',.60,0,'NF505-style respell units; guess'),
'E1_self_retype_same_name':('retype the self\'s parameters / return to the PDB types (+ callers as a unit)','P6','agree_pdb',.40,0,'nf491 87 rows on the easy families; gen499 63 of 1,244 on the residue; class-type retypes are ports'),
'E2_self_class_move':('port the self from a stand-in class onto the header class','P4/P5','agree_pdb',.70,0,'NF524 14 of 18'),
'E3_self_template_instance':('respell the self as the PDB template instance (CCountedPointer / CArray / std / GetDef)','P11','agree_pdb',.40,0,'guess; drawer DeleteData rows 2-4 a round; GetSubDef pilot 1'),
'F_libpk_coda':('match CODAApi.lib members by order and size; else registered','P14','descriptive',.03,.97,'SDK matched 79 names (R498-6); 2,583 identity'),
'G1_pdb_multi_ruling':('compile both PDB-named bodies; equal -> fold_list.tsv (R498-5), else identity','P3','agree_pdb',.55,0,'NF498 MULTI_PDB.md: 26 plausible folds of 43; one landed (0x00A01C10)'),
'G2_rtti_conflict_fold_proof':('prove the derived `??_G` folds onto the base body (both PDB names) -> fold_list.tsv','P3','agree_pdb',.50,0,'guess; fold tool 0 of 44 on another shape (NF503), 1 of 1 by hand (R501-3)'),
'G3_rtti_conflict_class_unit':('destructor / virtual letter class unit on the header (R507-2)','P5','agree_pdb',.50,0,'HP20-HP24 pairs: 2 a round'),
'X_real_class_unknown_member':('one research pass in the class\'s PDB object; else registered','P13','descriptive; PDB by order where unique',.10,.90,'CheckForRod (NF504 +2), Swizzle twins (HP10)'),
}
cats=sorted(M); c=collections.Counter(x['category'] for x in I)
assert set(c)==set(cats),set(c)^set(cats)
o=['| category | open | fix needed | end state | ceiling agree_pdb | first-pass agree_pdb | first-pass agree_std / descriptive | basis of the rate |','|---|---:|---|---|---:|---:|---:|---|']
tp=ts=tc=0
for k in cats:
    fx,pk,end,rp,rs,b=M[k]; n=c[k]; cei=n if rp>0 and not k.startswith(('C','D','F','X')) else int(round(n*rp)) 
    p=int(round(n*rp)); s=int(round(n*rs)); tp+=p; ts+=s; tc+=cei
    o.append(f'| {k} | {n} | {fx} | {end} | {cei} | {p} | {s} | {b} |')
o.append(f'| **total** | **{sum(c.values())}** | | | **{tc}** | **{tp}** | **{ts}** | |')
open(W+'/inv_table.md','w').write('\n'.join(o)+'\n'); print(sum(c.values()),tc,tp,ts)
json.dump({k:[M[k][1],c[k]] for k in cats},open(W+'/pk.json','w'))
