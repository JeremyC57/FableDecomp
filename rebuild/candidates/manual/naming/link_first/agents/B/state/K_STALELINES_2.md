# K_STALELINES_2 eight wrong lines in reloc_bindings.tsv: READY, table only; checked 2026-12-23 (SR29)

Closes 004855a3, 006d7080, 00993c10. No source, header or test changes.

Checked: every line (915) of reloc_bindings.tsv that gives one of the 557 open names a second name. For each: does the witness refer to the address in Fable.exe (rel32 or abs32 within its body), and which name does its object bind there. The witnesses below were then compiled from HEAD and all relocations of the object read.

- **004855a3** witness 00625ed0, **006d7080** witness 006d6870, **00993c10** witness 00995b10: the witness does not refer to the address in retail. The old name is a pick-any function of the object that nothing in it calls (it was expanded in place); only .debug$F names it. One name is left after the deletion.
- **004b7ca0** witness 0071c260, **00ad3a10** witness 00513700: the same case; other callers still give other names (004b7ca0 closes with K_VILLAGEFIND).
- **0099a2e0** witness 00904540: the object binds ??1CBaseClass@@UAE@XZ there today; ??1CBase@@UAE@XZ is not in the object. 14 other names left.
- **0098eff0** witness 0098f0e0 and **00819940** witness 0081bda0: two lines each for one call. The object binds the spelling with the address in it (it stays, still wrong); the older one is not in the object.

Delete the eight lines of K_STALELINES_2_delete.tsv (this folder).


Lines that look the same and must STAY:

- 004507a1 witnesses 00ada240 and 00adcb90: retail does not call it from there, but copies in both objects do call the wrong name. They need new texts (std::map in place of the own tree class), then 004507a1 closes.
- 00a555c0, 00b38d10, 00b866a0 (witnesses 00a4ee10 00b33520 00b84390, names ??_E...): the class table of the object names ??_E, which the compiler itself sets equal to ??_G. The other name of each (?Override_...) is the real fault.
- 0055ecb0 witness 005615c0: a function of an unnamed namespace. The hash in ?A0x... comes from the path of the compiled file, so two rows never have the same one. closes.py already ignores the hash. The caller 00561dc0 has the real wrong name.
- 0086d870 witness 0086e5c0: binds the line's name.
