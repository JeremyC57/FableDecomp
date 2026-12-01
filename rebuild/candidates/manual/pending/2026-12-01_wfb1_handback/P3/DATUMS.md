# DATUMS (WFB1P3)
Baked targets of the 7 ported rows, each now reached through a DIR32 relocation (batches/B3/evidence/maskcmp/SUMMARY.txt):
- 0x013D2E10 `.data` : `?RandomSeed@NParticleEngine@@3KA` (Ego_d carved set only: one PDB). NEW table pair, witness 0x00AEAAD0. Not folded: one
  name. Basis for the address: SetRandomSeed 0x00AEAAC0 stores to it and GetRandomSeed 0x00AEAAD0 returns it by reference (the only two
  references in .text), and it is the namespace's only unsigned long datum in the Ego_d set (grep `@NParticleEngine@@3K`: 1 line).
- 0x01440030 `.idata` : `__imp___strlwr` (import directory: MSVCR71.dll!_strlwr; data_vas.tsv). NEW table pair, witness 0x00C0C930.
- 0x013BD804 `.data` : `?NullString@CCharString@@2V1@A` (Ego_d). Pair already tabled (witness 0x0122A5E0). The datum is a 4-spelling
  split_fixable (three landed stand-in names from rows outside this pool: g_EmptyName, g_EmptyQuestName, g_defaultQuestName); B3 binds the
  PDB one and adds no spelling. One class names it: not folded.
- 0x013D2D2C `.data` : `?BlockedNode@CNavQuadTree@@2VCNavBlockedQuadTreeNode@@A` as engine/CNavQuadTree.h declares it; Ego_d has the private
  `@@0V` spelling (F-B3-6). Pair already tabled (witness 0x012243D0); the stand-in line of 0x0122AAD0 is deleted, the datum closes to 1 spelling.
- 0x012B90E8 `.rdata` : `??_7CSalEvent@@6B@` (GameCODA SDK class; no PDB; tabled, witness 0x00C5ED90, agree_std). No RTTI in that library.
- 0x0129CBBC `.rdata` : `??_7CANavQuadTreeNode@@6B@` (Ego_d; RTTI .?AVCANavQuadTreeNode@@). Tabled (witness 0x00A19C00).
- 0x0129F638 / 0x012A20FC `.rdata` : `??_7?$CDynamicObjectHeap@$0BI@$0DFF@@@6B@` / `??_7?$CDynamicObjectHeap@$0DI@$0BA@@@6B@` (Ego_d; RTTI).
  Tabled (witnesses 0x00AF8700 / 0x00B49710).
Held row (not landed): 0x0143BB3C `.data` : `?g_CString_0143bb3c@@3VCString@@A`, an invented name (no PDB data name; standin in the
tracker; tabled under 0x01224B60, the initializer row that defines the object). RN-B3-2.
Header-lane rows (not landed): 0x0122FFCC `??_7CAnimFilterBase@@6B@` (Ego_d; the table also carries `??_7CAnimFilter@@6B@` there, witness
0x008D8620, a stand-in of a row outside this pool); 0x013D2E38 `?LOCAL_HEAP_CRandomAcceleration@@3V?$CDynamicObjectHeap@$0BI@$0DFF@@@A`
(Ego_d; would be a new pair); 0x01437450 `?LOCAL_HEAP_CEngineLightingManager__ManagerShadowedSpotLight@@...` (Ego_d; tabled).
