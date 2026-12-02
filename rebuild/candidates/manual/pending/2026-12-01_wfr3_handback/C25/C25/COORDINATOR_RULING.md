# Coordinator rulings (2026-12-02): C25

- **C25-R1: no, u17 (0x00738F90 -> 0x00738980) stays held.** A port that CHANGES an existing compiler /alternatename line (the PAPAV pair becoming PAPBV) changes the object's .drectve, which every landing gate requires equal to HEAD. NF531-1 covers only a gained line; the nf315 T3 ruling (NF303 Q2, line 1294) stands. The row waits for a route that keeps the .drectve equal, or an owner decision.
- **Verifier fix items (paperwork):** the T3 entry nf311 0x0091D0A0 is closed by content (it moved from line 1136 to 1134); DEBT C25-D3 is corrected at landing: engine/NEntityEvents_CEventApologyReceived.h exists (0x007B3120 includes it); the row only forward-declares the class as a pointee, so no SHARED_HEADER_AVAILABLE arises.
