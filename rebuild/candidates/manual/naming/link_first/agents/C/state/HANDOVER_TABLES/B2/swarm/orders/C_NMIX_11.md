# Order: PREPARE kit C_NMIX_11 (lane 3)
Read $S/swarm/RULES.md first and keep to it (NO BUILDS now). S=SCRATCH. Tools, HOWTO and state file of lane 3 as in the table of RULES.md. Head of the lane: 4c8d6bf941.
## State and orders of main for this kit
48 rows.  007bed30 is NThingShot::CTCShotDefinitionBase::SetKnockDown (proof in the README of C_GETSUBDEF_3); its home is renamed here. Look into cr/tmp1/ord/BACK.tsv for every line with this kit or its rows, and into swarm/yes/C_NMIX_11.txt.
## The step
Bring the kit to the point where only the build is left: all hand edits, trials (own bytes of every row equal to Fable.exe, used differing copies 0 new), tests with their controls, model check, chain / pretrial, 6b trial, tables and the text for the README. Do NOT build and take no ticket. If a shared header changes, write the diff to $S/swarm/hdr/C_NMIX_11/ and answer needs_main (unless main has accepted exactly this text already). If the kit is finished but another kit must land first, answer waits_for_landing. If a file of the kit is edited by another kit too, the state file names both and which goes first. Keep a short state file $S/swarm/state/C_NMIX_11.md from the first hour on, so that another agent can go on from there.
## The answer (short, facts with their logs)
kit, state (ready_to_build / needs_main / waits_for_landing / blocked), rows, folder, what is done, header diffs with one line why, questions (one line each, with your proposal), new unused copies, rows left out with the reason, what was not run, minutes used for hand work, tests and trials.
