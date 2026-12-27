import os,subprocess,datetime
S='/tmp/claude-0/s/912842151751/scratchpad'; p=S+'/RESUME.md'; t=open(p).read()
kits='''| Kit | State |
|---|---|
| C_BANK_CLASS_2 (521 rows) | **handed to A** 27 Dec 07:09 (gate passed, stored under agents/C/kits). After landing: `bash $S/research/lcheck.sh C_BANK_CLASS_2`, tcount, claims line "done" |
| C_OPINIONVEC_1 (7 rows, 3 tables) | **handed to A** 27 Dec 07:09, to be shipped with SHIP_UNUSED_OK=1. The same after landing; then CB2's folders w_ and run_C_OPINIONVEC_1 can go |
| C_AISTATE_2 (68 rows) | claimed, not built; everything answered. Trial must be repeated (two header members went behind switches) |
| C_AISTATE_5 (81 rows) | claimed, not built; everything answered; see the census point of 0x00901750 below |
| C_PSCTAB_1 (31 rows) | claimed, not built; checks with all 31 rows open; build after C_BANK_CLASS_2 has landed |
| C_SHOTTAB_1 (100 rows, 14 tables) | claimed, not built; all 100 drafts equal in the trial; build, pre-check and README numbers missing |
| C_HEROCOMBAT_1 (54 rows, 11 tables) | claimed (00458b81 since 27 Dec too), drafted, not built; its trial (pretrial.sh) was never run |
| C_CTCLIST_1 (37 rows) | claimed, drafted, not built; five objects would hold a USED size-form copy of 0x004A9710: try the cure (optimize option set back at the end of the file) first; repeat the trial; one README sentence on the copies in 0x008039A0 is open |
| next families | CB2: E4_STATICS_2, E4_GUIDEF_1, remaining particle components, surface cache; CB1: rest of the hero stats |

In REFERENCE.md section 3 the kit table is older than this one: this one counts. Details per kit stand in the builders' handover files.

Each kit is read by the coordinator before its gate (method in REFERENCE.md section 3), then stored with store.sh, checked on origin, and handed to A by a log entry. store.sh stops C_OPINIONVEC_1-like kits at "OUTSIDE DIFFER": FORCE_STOP_READ=1 only after reading.'''
t=t.replace('@KITS@',kits).replace('@HEAD@',subprocess.run(['git','-C',S+'/wt_coord','rev-parse','--short=10','HEAD'],capture_output=True,text=True).stdout.strip()).replace('@TIME@',datetime.datetime.utcnow().strftime('%H:%M'))
t=t.replace("research/{rescue,handover,pause,shipkit}*.py hold a private search pattern and stay out of the repository.","research/{rescue,handover,pause,shipkit}*.py hold a private search pattern and stay out of the repository.\n- cpush.sh writes the commit trailer of the present session; compare it with the system reminder of the new one.")
open(p,'w').write(t)
