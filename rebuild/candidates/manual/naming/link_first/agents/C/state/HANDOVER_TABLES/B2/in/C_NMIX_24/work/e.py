p='SCRATCH/lanes/CD2/x24/src/0065a852.cpp'; t=open(p).read()
t=t.replace('#pragma optimize("s", on)\n','',1).replace('void CTCVillage::SetEnemyToHeroStatus()\n{','#pragma optimize("s", on)\nvoid CTCVillage::SetEnemyToHeroStatus()\n{',1)+'#pragma optimize("", on)   // the inline and template copies are compiled in the mode of the command line, as their homes\n'
open(p,'w').write(t)
