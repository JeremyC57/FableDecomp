# NFB25 stage -- resume point (2026-12-09; base main cf7522be6d, wt_BEH69)

- **Handed back land-ready:** runs salvoice (4 rows) and delobj (1 row). The coordinator lands evdtor (DEF68), salvoice, delobj, then
  moves wt_BEH69; ask for the new HEAD before any build.
- **Next, in order:**
  1. Unit U1 (HELD.tsv line 1): Release pair, both destructors, both `??_G`, `??0CSalBaseVoice`, with eight binder ports. No T3-held
     row but 0x00C72600 (calls-only, R-NFB24-1). Steps:
     a. headers first: CSalBaseVoice.h opt-in that drops the IsCreated override (F-NFB25-4) next to the staged
        FABLE_RETAIL_CSALBASEVOICE_CTOR; CSalSwBuffer.h opt-in for the inline empty `~CSalSwBuffer`; CSalSwBaseVoice.h / CSalSwFilter.h
        staged opt-ins (stage/HEADERS, NFB24's, not ppid-proven). CSalVoice.h is final once salvoice lands (stage copy = the run's).
     b. recompile stage/ctor_core/ctor_core_probe.cpp (one -D per body, /O2 /Oy /EHsc) against the widened CSalVoice.h: NFB24's six
        MATCHes were measured with five pure slots only, and the natural TU (natural_tu_00c59ba0.cpp) with NFB24's header.
     c. dump ??_7CSalBaseVoice / ??_7CSalSwBaseVoice slot relocations from the dtor TUs and check each symbol against self_symbols by
        ADDRESS (retail table words), not against the header spelling.
     d. rows: 0x00C59BA0 (natural TU; then 0x00C596A0 / 0x00C3E4B0 / 0x00C596C0 turn into thin rows of it and
        FABLE_RETAIL_CSALVOICE_OUTOFLINE_CTOR is retired, R-NFB25-3), 0x00C3F3D0 + thin 0x00C3F470 / 0x012151E0, 0x00C59710, 0x00C5A1F0,
        0x00C3F490 + thin 0x00C3F5A0 / 0x01215200 / 0x01215208; release test in line (R-NFB24-3).
     e. binder ports: 0x00C5B1A0 (self stays), 0x00C72600, 0x00C564B0 / 0x00C56850 / 0x00C568E0, 0x00C3F620 / 0x00C3F630, 0x00C55130;
        regrade funclet rows 0x012162F0 / 0x012162F8 and B's 0x00C724F0 / 0x00C5B7C0 read-only.
     f. thin rows need CATALOG_CHANGES /EHsc lines and the include overlay for the "new" grade (F-NFB25-5).
  2. Unit U2 (HELD.tsv line 2) after R-NFB25-4: the Sw ctor with `??0CSalSwVoice` 0x00C3F600, `??0CSalSw2DVoice` 0x00C3F760,
     `??0CSalSw3DVoice` 0x00C555E0, `??0CSalSwFilter` 0x00C6B9A0 and the two statics.
  3. F-NFB25-2 (0x00C330F0 / 0x00C33110), the listener-class cut (F-NFB24-7; regrade 0x00C33100 after it, D-NFB25-2), F-NFB24-1.
- **Tools** ($A/tools, copied from NFB24 and repointed): new catflags.py; trkrun3.sh / after2.sh apply CATALOG_CHANGES flags; lcall.sh
  takes OWNCLAIM="NFB25 naming" and REL=<t3 source>. Run order used: mkrun.sh, write rows + runwork/<run>_work/leaves.txt, qc.sh,
  grade_run2.sh, gates.sh, pkrun.sh, dnafter.py, allgates.sh, ppid.sh (MACRO=...), then RESULTS / EXPECTED_MOVES and lcall.sh again.
- Sandboxes, object trees and probes are deleted ($A is small); evidence/IDENT_00c3f600_00c3f760.txt holds the U2 identity listing.
