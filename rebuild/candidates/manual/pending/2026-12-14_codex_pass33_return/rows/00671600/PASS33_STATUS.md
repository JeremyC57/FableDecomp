# 00671600 CThingCreatureDef::Transfer

The packet records not_matched as the first hold. Match it.

| Check | Evidence |
| --- | --- |
| source bytes | 1450 |
| native extent | 1450 |
| nonrelocation differences | 0 |
| coff fields | 73 |
| stock counted fields | 62 |
| strict leaf | True |
| stock leaf extent known | True |
| leaf operand verification | PRIOR_RECEIPT=2,STRING=11,TREE=60 |
| native aligned operand verification | aligned to matched body |
| test mode | optimized subject + fixture |
| run | 00671600_TEST PASS 20480 linked |
| fixture existing names | 16 |
| fixture registry only | 9 |
| purity | PASS source scan |
| pk incompatible | 0 |
| pk reached unbound | 0 |
| extra strong | 0 |
| leaf donor | Ego_d.pdb,Ego_r.pdb,FableWin.pdb |
| primary split fields | 0 |
| all matching body split fields | 0 |
| family adjusted split fields | 0 |
| all assigned adjusted split fields | 0 |
| vtables | none emitted |
| stock errors | 0 |
| stock warnings | 0 |
| related units | 4 |
| preexisting matched copy split fields | 0 |
| full verification | VERIFIED WITH 00451e11,0067d7b0,0067d7d0,0067d830 |

The associated source, object and run logs are in this directory. FUNCTION_CHECK.tsv and ALL_OPERAND_CHECK.tsv cover separately emitted functions. VTABLE_CHECK.tsv lists the individual virtual slots. PDB_SPELLINGS.tsv records the original spelling searches. The stock checker receipts are in ../../checks/00671600/.

The proposed respellings are in respell/PASS33_FAMILY.tsv. The adjusted split count assumes all those changes together and does not certify the fixtures or the names.

## Matched with the inline binary-mode check

Pass 33 recorded `not_matched` because the Pass 32 trial did not match the original method. The packet span of 1,456 includes six alignment bytes after the return. The 3077 build now matches the entire 1,450-byte function. The stock checker counts 62 calls. All 73 COFF fields check independently, including eleven flag names. No strong extras, reached unbound copies, mismatched copies, or vtables remain in this object.

The only change to the method body is to spell out the two comparisons from `CPersistContext::IsBinary`. The existing mode at offset 0x18 is neither MODE_LOAD_BINARY (2) nor MODE_SAVE_BINARY (3) on the normalization path. MODE_CLEAR takes that path as well. The protected member is accessed through a row-local, opt-in friend declaration for this method alone, matching the header's precedent for CDegradableDef. The [header patch](PATCHES.json) preserves layout and dispatch. All three [PDB searches](compatibility/compiler-scheduling/MODE_SPELLINGS.tsv) locate IsBinary and no GetMode spelling. The friendship is a reconstruction choice. Neither the name of this function nor any of the eleven flag declarations changed.

The two forms compare the same modes. In the read-only 3077 [allocation traces](compatibility/compiler-scheduling/BINARY_MODE_OPS.tsv), the old Boolean result test occupies temporary 508 before the navigator code. In the explicit form that extra test disappears. The flags address shifts from temporary 545 to 544. The [final operand sort](compatibility/compiler-scheduling/BINARY_MODE_OR.tsv) puts the shifted Boolean first, producing the retail store at +0x507 with no change to the flag macro. Both [member transfer](../../agent33/CREATURE_MEMBER_TRANSFERS_00671600.tsv) and [STLport inlining](../../agent33/CREATURE_INLINE_LAYERS_00671600.tsv) experiments had failed to close this difference in 102 and 108 trials respectively. The conditional pointer and qualified-access controls below remain excluded from production.

The standalone test and both production link orders each pass 20,480 cases. The [two maps and physical bytes](compatibility/exact-complete-services/NATIVE_LINKED_BODIES.tsv) confirm all 29 complete functions per image. [All 240 fields](compatibility/exact-complete-services/PHYSICAL_OPERANDS.tsv) per order include the primary's 62 calls and eleven literal addresses, and the child methods' 167 fields. All [16 direct service names](compatibility/OWNER_SELECTION.tsv) are selectable in the standalone test and absent from the grouped fixture. The latter still supplies [19 catalogued transitive services](compatibility/exact-complete-services/TRANSITIVE_TEST_SERVICES.tsv). The linker emitted LNK4078 for .rdata section attributes in all three builds. The stock row check has no warnings or errors.

The linked proof uses the four [local graphic units](respell/PASS33_FAMILY.tsv). The existing 00451e11 specialization retains its name and now calls the traits constructor and input method using their recovered spellings. The 0067d7d0 output method keeps its name. For [0067d7b0](respell/0067d7b0/PDB_PASS33.tsv), all three PDBs identify the CPersistTraits<CEngineGraphic> constructor, replacing a descriptive CPlayerGui_ForceOpen label. The old inbound LocalObj constructor label at 00451e11+0x17 is replaced as well. For [0067d830](respell/0067d830/PDB_PASS33.tsv), all three PDBs establish references for the stream and graphic in TransferBinaryIn, replacing pointer parameters at both definition and 00451e11+0x3f. The [original donor comparison](compatibility/native-complete-services/ORIGINAL_GRAPHIC_DEFAULTS.tsv) and caller establish the 1.0f default. These linked results depend on applying the local units together.
