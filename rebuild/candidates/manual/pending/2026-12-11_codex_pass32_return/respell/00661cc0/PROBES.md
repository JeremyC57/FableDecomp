# CThingCreatureBase::GetPersonalSpaceRadius

FableWin 01D9A840 and Ego_r 0053CA80 name this static class method. FableWin's load at 01D9A843 reads 040DFEC4. At section 3 offset 831172 two duplicate S_LDATA32 records in the PDB have the name PERSONAL_SPACE_RADIUS and TPI 2447, LF_MODIFIER(const, T_REAL32). The value bytes there and at retail 0125AAB8 are CD CC 4C 3F.

The previous _GetGlobal implementation referenced a stand-in global. VC7.1.3077 compiling the static const float definition emits a local COFF data symbol named _PERSONAL_SPACE_RADIUS, with .rdata storage and an address relocation in the seven-byte getter. The standalone and physically selected fixtures check the exact bits on 1,024 calls. The two integrated physical link orders each pass all 8,192 UseObject inputs. BINDINGS.tsv and the action's RESOLVED.tsv identify both the code and the local data target.
