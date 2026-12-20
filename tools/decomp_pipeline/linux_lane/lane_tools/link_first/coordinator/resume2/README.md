# Link-first coordinator, resume 2 (2026-12-19/20, new container)
- `ship.sh KIT PENDING_DIR TAG "subject"`: kitcheck, new local class model check, then commit from wt_coord and queue (QK_PLAN=LF).
- `release.sh PRODUCER KIT "addrs"`: release parked plan5 rows to a link-first kit, as one plan6/queue/P1.tsv line, after checking that each
  address is parked and not in another producer's in-flight file.
- `common_brief.md`: the shared brief for CX1d / LF5 / LF6 (copy in agents/briefs/lf_resume_brief.md).
- `coord_followups.txt`: tool gaps and debts to fix (R1c alignment, respell_batch new headers / LEAFEQ for includers, local models).
- `rule3_verify.txt`, `r3v_run.sh`, `r3v_check.py`: rule 3 scale verification (in progress).
- `respell_batch_lf6.patch`: LF6's respell_batch patch (--retail-addr in the leafeq proof, --r4b), to review and land.
Paths assume the scratch layout of `agents/README.md`; the old scratch path /tmp/claude-0/s/998039617953/scratchpad is a symlink to the new one.
