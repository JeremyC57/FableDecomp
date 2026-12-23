# K_STALELINES six wrong lines in reloc_bindings.tsv: READY, table only; checked 2026-12-23 (SR29)

Six names of NOCLOSE_1525.tsv count as split only because rebuild/oracles/reloc_bindings.tsv has one line each that no landed object bears out. No source, header or test changes.

Checked for each line: the witness row's HEAD object was compiled and its relocations read.

- **0042ab01** witness 0041e3f6: its own code binds the right name today (`_List_base<NUISystem::CActionParam*>` constructor).
- **0086a4a0**, **0086a6e0** witness 0086c620: its own code binds both right names today (`__copy_backward`, `__unguarded_linear_insert` over the skeletal morph pairs).
- **004cc220** witness 004c8310, **0050e540** witness 006d6870, **00b2e5e0** witness 0042bd4a: the witness does not call the address in retail at all (all direct calls in Fable.exe listed). The old name came from another function in its object, and no function of today's object binds it to these addresses.

Delete these six lines (exact text also in <plans>/K_STALELINES_delete.tsv):

```
??0?$list@PAVCActionParam@NUISystem@@V?$allocator@PAVCActionParam@NUISystem@@@std@@@std@@QAE@ABV?$allocator@PAVCActionParam@NUISystem@@@1@@Z	0042ab01	0041e3f6
?Find@@YIPAJPAJ0ABJABUCIteratorTag@@@Z	0050e540	006d6870
??1?$list@PAVCTCBase@@V?$allocator@PAVCTCBase@@@std@@@std@@QAE@XZ	004cc220	004c8310
?__copy_backward@@YIPAUSElement16@@PAU1@00ABUrandom_access_iterator_tag@@PAH@Z	0086a4a0	0086c620
?__unguarded_linear_insert@@YIXPAUSElement16@@U1@USKeyLess@@@Z	0086a6e0	0086c620
?_M_decrement@_Rb_tree_base_iterator@std@@QAEXXZ	00b2e5e0	0042bd4a
```

The right name of each address has a line with another witness already, so no line is added. The tracker's status of the six changes with the next run of its generator; if the generator that harvests the table brings a line back, the witness has to be corrected there.

Closes by OPEN.tsv: 0042ab01 0050e540 004cc220 0086a4a0 0086a6e0 00b2e5e0.
To claim: nothing but the table lines. The two others of this kind, 0045228f and 004855a3, are in B_LEFTOVER_1.
