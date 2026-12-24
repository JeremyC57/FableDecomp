# R4 state at the pause (2026-12-24)
Tip compared: FullDecomp-C 58bd46f840. Texts compiled at e6ac49d7db; the kit that landed in between touches two rows of the plan, both COMPILED.
Next steps:
1. Builders: KITS.tsv from the top. Before a kit: tools/applycheck.sh (needs S) on the then present tip.
2. blocks/HOMES_TO_RENAME.tsv: rename these homes with their callers, then the waiting COMPILED rows; some of them only need `protected` or `public` like the landed home.
3. blocks/CALLERS_TO_EDIT.tsv: texts for the callers outside the list.
4. blocks/TABLE_SLOTS_WORSE.tsv: a complete virtual list, or the name of the slot's home; 0x00B513B0, 0x00B59BE0 and 0x00B5A090 miss the virtual destructor in slot 0.
5. Hand pass over the rest of the called names (PLAN_REST.tsv, state OPEN), then the class tables.
6. The rows with engine/CScriptThing.h after R5's line.
Tools: tools/assemble.py, tools/slim.py, tools/settle.py (OUT=work/setnX.json), work/merge.py, tools/final.py (PLAN, KITS, patches), tools/applycheck.sh. Finished texts: new/, fix/; the text to hand over: plan/.
