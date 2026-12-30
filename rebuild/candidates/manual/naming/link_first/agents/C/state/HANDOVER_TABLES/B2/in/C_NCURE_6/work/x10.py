N='SCRATCH/lanes/CB3/nc6/'
t=open(N+'t/005ec8a0.cpp').read();k=open(N+'k/005ec8a0.cpp').read()
i=t.index('#include "engine/CTCTavernGame.h"\n')+len('#include "engine/CTCTavernGame.h"\n')
b=k[k.rindex('CTCTavernGame::CTCTavernGame(CThing& thing)\n'):]
open(N+'t/005ec8a0.cpp','w').write(t[:i]+'\n'+b.rstrip()+'\n')
