# GETDEF_SPELLDEFS: GetDef<...Def>(long) of the Fireball, Unholy Power and Divine Wrath spells (size mode)
Nothing was compiled for this sheet. "Read" = seen in retail bytes, a source or a table; "inferred" is marked.
## Names
- 005f8a57 public: bool __thiscall CDefinitionManager::GetDef<class CSpecialAbilitiesFireballSpellDef>(long, class CDefPointer<class CSpecialAbilitiesFireballSpellDef const> *) const. FableWin.pdb (one PDB); 005ee49a and 007c87f0 bind this name.
- 005f8ab9 public: bool __thiscall CDefinitionManager::GetDef<class CSpecialAbilitiesUnholyPowerDef>(long, class CDefPointer<class CSpecialAbilitiesUnholyPowerDef const> *) const. FableWin.pdb (one PDB); 005ee49a and 007941d0 bind this name.
- 005f8b1b public: bool __thiscall CDefinitionManager::GetDef<class CSpecialAbilitiesDivineWrathDef>(long, class CDefPointer<class CSpecialAbilitiesDivineWrathDef const> *) const. FableWin.pdb (one PDB); 005ee49a and 0078ecd0 bind this name.
## Rows to edit (4; symbols, drafts and opt-ins: rows.tsv)
- 005f8a57 (home): explicit instantiation of the shared header body (draft in src/; form of landed 00451354 with the GLOBAL_BODY opt-in); strong -> pick-any
- 005f8ab9 (home): explicit instantiation of the shared header body (draft in src/; form of landed 00451354 with the GLOBAL_BODY opt-in); strong -> pick-any
- 005f8b1b (home): explicit instantiation of the shared header body (draft in src/; form of landed 00451354 with the GLOBAL_BODY opt-in); strong -> pick-any
- 005ee49a: drop its own GetDef body (it has no REREAD cast, so its copies differ from the homes), add the two opt-ins of the shared body (draft in src/)
## Header edits
- none
## Settled, do not decide again
- Homes are 98 bytes with a frame: both optimize pragmas stand above the includes, as in landed 00451354.
## Read or inferred, other groups
- Rule 3 decides the kit: the copy of the three homes emitted by 005ee49a must become equal to the home (comdat_cmp). If its size-mode copies are 105 bytes, the REREAD define is missing (measured on 005c0121, which has the same old body: 105 bytes, retail 98).
- 005ee49a also emits copies of GetPDefFromGlobalIndex users only through these three.

STATUS: READY TO TRY (compile 4 rows)
