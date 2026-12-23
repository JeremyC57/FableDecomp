# selfdup.py: a landed row outside the kit defines a kit row's own name

Catches: a kit self that gets a new line in self_symbols.tsv (also when its name stays the same) while a landed object outside the kit defines the same name too, and the home or that copy is strong. Gate step 6b stops on it; clash6b.py (kit objects only) and outdiff.py (pick-any names only) do not see it.

Call, from your lane's trial shell (W = a FullDecomp tree, LT set, as for strongpre.py):

    python3 <lane>/selfdup.py KDIR [NEWOBJDIR]

- KDIR holds HAND.tsv (owner, old, new, target; a row that keeps its name needs its line) and thin/; NEWOBJDIR holds <addr>.obj of the new sources, default KDIR/l/n. Outside objects are compiled into KDIR/sd.
- Output: one line `SELFDUP home kind also defined in row kind name` per case; exit 1 when there is one. 0 STOP = clean.
- A thin row and the row whose .cpp it includes count as one object. An outside thin row on a file the kit changes is compiled from HEAD's text: check that hit in the kit's new object.
- The definers come from orphan_cache, so a landed row without a cache file is not seen.
