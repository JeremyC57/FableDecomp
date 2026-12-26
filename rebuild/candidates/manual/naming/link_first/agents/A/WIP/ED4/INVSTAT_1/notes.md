**Shared header.** `CTCInventoryItem.h`: under `FABLE_RETAIL_CTCINVENTORYITEM_CACHEDEF` the public member `s_CachedItemDef` is gone; `MostRecentInventoryItemDef`, which stood under another switch, is declared private there for all. No row outside this kit uses the old member.

**Descriptive name.** The line of 0x013B8C18 in `descriptive_names.tsv` goes: the name is proven.

**Copy in 0x0121AE30.** The thin row writes the same unused copy of `~CDefPointer<const CInventoryItemDef>` that 0x01229060 writes at HEAD already. It differs from the home 0x004D998F (a size-optimised body). It is booked with a PK_DEBT line and a `// Pick-any:` note. I tried the shared `CDefPointer.h` and a size-optimised copy: the exit destructor needs another form of `Release` than the home, so both cannot come from one definition.

**Tests.** Nine tests have their own small model of the class and still say `s_CachedItemDef` in it. They link no row, so they stay as they are.
