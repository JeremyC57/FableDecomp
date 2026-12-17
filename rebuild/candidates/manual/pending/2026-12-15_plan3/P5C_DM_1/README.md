# P5C_DM_1: 24 CDefinitionManager GetDef rows move onto the member template GetDef<T> (agent C, PLAN5 round 7), 24 tracker moves

This is the first CDefinitionManager unit kit (plan5 OWNER_UNITS `class:CDefinitionManager`), covering the B6b self-alias records.
Each row defined a stand-in `bool CDefinitionManager::GetDef_<addr>(..., CDefPointer<const CDefClassBase>& out)`, while its landed
callers bind the PDB member-template instantiation `??$GetDef@V<T>@@@CDefinitionManager@@QBE_N...PAV?$CDefPointer@$$CB<T>@@@@@Z`
(Ego_r.pdb / FableWin.pdb).

What changes in each row:
- The row now defines `template <class T> bool CDefinitionManager::GetDef(..., CDefPointer<const T>* out) const`. The body is the same
  except that it writes `*out = def`, and an explicit instantiation for its T follows it.
- The local CDefPointer model gains a converting `operator=<U>` that has the copy assignment's body.

One mechanical transformer did all 24 rows. respell_batch proves each one by leafeq of the self COMDAT: 24 rows, 0 left.
The kit also has DECISIONS.tsv; all 24 lines have an empty basis (PDB names).

- **Catalog:** five rows still had the oracle name `CDefinitionManager::GetDef_<addr>`: 004D0910, 00685D90, 0079F0E0, 007A35D0 and
  0083B000. ORACLE_EDITS.tsv renames them to `CDefinitionManager::GetDef<T>`, so they do not land as catalog_standin.
- **Left, 18 rows (strong-definition pre-check, gate step 5):** after the respell, landed caller objects also define the new self:
  - Some define a stand-in body copy that differs (comdat DIFFERENT).
  - Some define a strong `template <>` specialization.
  - These rows need their callers moved first, as Option S thin rows or identical copies. The rows:
    0042aeda 0042b144 004ab990 00513160 005f89f2 005f8a57 005f8ab9 005f8b1b 00637650 006697e0 00737f80 00737ff0 0078da50 00792350 007923c0 00798c10 0079dbb0 007a5080.
- **Also left for the unit's next kit:**
  - 0x006B2660 and 0x00CDE280. Their callers 0x006B1900 / 0x00EC2240 define and call the GetDef_<addr> stand-in.
  - The B6d GetDef rows, the C7 / C10 / C11 GetDef records, 009ACCA0, and B2 / B3 / B5.

- Queue subject: `land: P5C_DM_1, 24 CDefinitionManager GetDef rows move onto the member template GetDef<T>, 24 rows, 24 tracker moves`
- Body: `PLAN5 lane C, unit class:CDefinitionManager (B6b self-alias). Each row's GetDef_<addr> stand-in becomes the PDB member-template instantiation its callers already bind (Ego_r / FableWin ??$GetDef@V<T>@@@CDefinitionManager@@QBE_N...), same body, explicit instantiation, leafeq-proven; five oracle names respelt off GetDef_<addr>. 24 split_fixable -> agree_pdb; 18 rows whose callers define clashing copies are left. Gated at 24c1b905f1: 24 moves = expected.`
