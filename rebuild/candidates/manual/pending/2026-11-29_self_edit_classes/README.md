# Self-edit classes of the landed rows (coordinator, 2026-11-29)

`SELF_EDIT_CLASSES.tsv`: every landed row whose own self symbol (rebuild/oracles/self_symbols.tsv) is NOT a PDB name, but a PDB name with the
same `?name@scope@@` prefix exists (Ego_r, FableWin, Ego_d sets). Columns: address, class, pdb_sets (both = Ego_r and FableWin), landed_self,
pdb_candidate (the single candidate, or up to four overloads), retail_vftable_slots (rtti-vtables.tsv), source.

| class | pdb_sets | slot | rows |
|---|---|---|---:|
| access_only_unique (only the access / virtual / const letters differ, one PDB candidate) | both | slot | 501 |
| access_only_unique | both | no slot | 192 |
| access_only_unique | one | slot / no slot | 22 / 11 |
| access_only_among_overloads | both | slot / no slot | 10 / 5 |
| signature_unique (same name and scope, one PDB overload, other parameter / return types) | both | no slot | 1,158 |
| signature_unique | both | slot | 382 |
| signature_unique | one | no slot / slot | 171 / 32 |
| signature_overloads (several PDB overloads) | - | no slot / slot | 521 / 9 |

14,356 more landed selves have no PDB name with their `?name@scope@@` prefix at all (stand-in scopes or names: identity work, not edits).
The access_only_unique / both / slot class is mostly the self-flip pool (`pending/2026-11-28_nf483_handback/SELF_FLIP_POOL.tsv`, about 390
open after nf486). The signature_unique / both class (1,540 rows) is the largest single-edit class left: the self's declared parameter or
return types differ from the one PDB overload. Only 5 are the `G` / `_W` (unsigned short / wchar_t) spelling.
