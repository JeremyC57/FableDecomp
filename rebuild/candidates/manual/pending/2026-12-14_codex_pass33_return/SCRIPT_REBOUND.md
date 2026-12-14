# Script primary verification

These results apply to the named primary only. Each remains OPEN because
there are other requirements on the object or its dependencies.

| Address | Bytes | Fields | Linked builds |
|---|---:|---:|---:|
| 00cf0d20 | 2755 | 130 | 7 |
| 00cf4ec0 | 6164 | 255 | 5 |
| 00cfbdf0 | 2317 | 112 | 11 |
| 00d0fe80 | 2921 | 169 | 7 |
| 00d109f0 | 3890 | 216 | 7 |
| 00d9c680 | 2048 | 102 | 5 |
| 00ddd430 | 2044 | 103 | 7 |
| 00e19560 | 2078 | 104 | 7 |
| 00e20600 | 14510 | 663 | 11 |
| 00e93eb0 | 5321 | 204 | 11 |

For each function, PRIMARY_LINKS.tsv identifies the object, executable,
run log and hash after rebinding. PRIMARY_REFS.tsv gives the site, kind,
addend, symbol, retail target and actual supplying object in each build.
The tests include service substitutes. In particular, selecting a fixture
function only checks that the linked caller uses the expected name.

The separate COFF check verifies the complete set of offsets against
FIELD_PROOF.tsv. A registered symbol must resolve uniquely. A proposed
replacement needs the matching decoration, a passing driver and an
independently compared object at its target. Literal sections match the
retail data and each linked image. Local labels use their in-section
offsets. CScriptThing::NullCoord has historical bindings at 0143e8e0,
0143e8e4 and 0143e8e8 for the three coordinates. All six references here
are zero-addend references to the base at 0143e8e0, in agreement with
engine/CScriptThing.h. There is no global rename.

The verifier independently computes the four bytes at each absolute or
relative field from the checked destination and COFF addend. It checks
the actual linked address in the PE against the map or local position
first. All 17,608 linked fields across 78 images and the complete rebuilt
primaries compare equal. No copy verdict or ownership check is bypassed.
The separate Bandit cleanup proposal is documented in rows/00d0ee70/CLEANUP.md.
