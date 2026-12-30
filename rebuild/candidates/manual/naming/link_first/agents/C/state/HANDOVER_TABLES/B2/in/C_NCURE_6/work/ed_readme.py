import re
p='SCRATCH/lanes/CB3/nc6/readme.py';t=open(p).read()
a="taking the template out of sight was not tried.\n";assert t.count(a)==1
t=t.replace(a,"taking the template out of sight was not tried. They are open work of HEAD. The owner's decision of 2026-12-23 (\"Allow unused copies\") covers them: DIFFCOPY_OK.txt names row, symbol and size of each, and the build line's check lets exactly these 33 pass and stops for one wrong letter or one line missing (logs/outside_copies.txt). Each of the three shapes ran beside the home in an emulator, 200 runs in four cases, with the same results (logs/emu33.txt). In rebuild/oracles/link_order.txt the home stands behind 0x005EB9E0 and 0x006592E2, so the link would keep the copy of one of them: one command for account A, see Landing.\n")
b="## Landing\n";assert t.count(b)==1
t=t.replace(b,b+"- For account A, not done by this kit (`??$GetTC@VCTCVillageMember@@@CThing@@QAE_NPAPAVCTCVillageMember@@@Z`; tried on a copy of the files: rc 0, 2 lines set anew behind the home (the tool counts 1985 places), no new ring, logs/link_order_try.txt): `python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/order_link.py --write 00660dd8:005eb9e0 00660dd8:006592e2`\n")
open(p,'w').write(t)
