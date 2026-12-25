# mk10.py (after mk9; run once): the class CModeCarryingWeaponStand leaves the kit. Reason (measured, build of 2026-12-25 01:01): HEAD's 008d7c20 holds one symbol "" for two retail addresses
# (+0x11 0x0122D70E, the literal; +0x4C 0x0129AAF4, CCharString::NullChar); the right text names both, and leafeq.py takes a per-offset map line for __real@ constants only.
import glob,os
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MODETAB_2/'; X='0073a0a0 0073e5f0 008d7c20 008e35f0 008e3610'.split(); K=R+'later/weaponstand/'; os.makedirs(K,exist_ok=True)
for a in X:
    for d in('e','et'):
        for f in glob.glob(R+d+'/%s*'%a): os.rename(f,K+d+'_'+os.path.basename(f))
f=R+'inc/engine/NCreatureMode_CModeCarryingWeaponStand.h'; os.path.exists(f) and os.rename(f,K+os.path.basename(f))
for f in('all.txt','in.txt','e_rows.txt','all_rows.txt','HAND0.tsv'):
    t=open(R+f).read().split('\n'); open(R+f,'w').write('\n'.join(l for l in t if l[:8] not in X))
