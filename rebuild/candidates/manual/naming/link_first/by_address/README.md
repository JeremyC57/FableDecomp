# BY_ADDRESS2: link-first classification of every tracked address

`BY_ADDRESS2.partNN.tsv` (join with `cat BY_ADDRESS2.part*.tsv`, 65,423 rows) is the per-address table the link-first queue refresh `d74c788952` (2026-12-19 04:47) was cut from. Columns: `address status tier group tags symbol`. `status` is the naming tracker's status, `group` the link-first group (1 collision, 2 wrong binding, 3 unresolved without alias, 4 alias-fixable, 6 cosmetic), and `symbol` the name the landed tree uses at that address. `../LINK_BREAKING_OPEN.part*.tsv` and `../HOLDS.tsv` are its open subset.

Regenerate with `classify2.py`, which reads the tracker output and the link probe (`../probe/link_probe2/`). The first-cut version of 2026-12-18 is `classify_v1.py`. Paths inside them use `$S` (scratch root); set them to your own tracker and probe outputs. The table is a snapshot: about 59 kits have landed since, so rerun before planning from it.
