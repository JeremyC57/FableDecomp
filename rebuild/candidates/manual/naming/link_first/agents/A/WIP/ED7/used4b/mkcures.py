"""mkcures.py : the lines "Cures tried" for the two copies, from the compiles of kit_USED4/trf.py (variants C D F; F with hdrG, where the bool and float readers are declared only too) and the forced-inline header"""
import os; K=os.environ['L']+'/kit_C_USED_4B/'; OWN={'006773f0':(232,251),'006bc290':(184,201),'0074c5f0':(218,234),'0077ce00':(445,505),'007b1f10':(1016,1160),'007b5740':(124,129),'007b7d20':(184,201),'007d0070':(125,141),'007d0a40':(1159,1319),'007e81b0':(69,74)}; C={'long':(65,60,61),'float':(65,64,65),'bool':(67,62,63),'category':(65,60,61)}; NOC={'006773f0','0074c5f0','007b5740'}; out=[]
for l in open(K+'log/copies.tsv').read().split('\n')[1:]:
    if not l: continue
    h,a,t,n=l.split('\t')[:4]
    if a=='00676ad0': out.append('Cures tried for 0x%s 0x%s: the object is that of 0x00676BE0, which this kit does not change; the cures for its copy stand in the README of C_USED_1. In short: with the readers declared only, the long copy is equal, but 0x00676BE0 gets stores of 0 that Fable.exe does not have.'%(a,h)); continue
    o=OWN[a]
    s='(1) every reader of the traits declared only, no body in sight: the copy is equal to its home, but the own function grows from %d to %d bytes by stores of 0 that Fable.exe does not have'%o
    s+='; (2) the traits without a constructor: the own function is equal, the copy has %d bytes and not the store'%C[t][2]
    s+='; (3) '+('the older switches without the size code: the own function does not come out (the one-argument form has no body there)' if a in NOC else 'the speed-code body of the header without the new switch: the copy is speed code of %d bytes, not equal'%C[t][0])
    out.append('Cures tried for 0x%s 0x%s: %s; (4) FABLE_FORCEINLINE on the specializations: VC7.1 writes the same copy.'%(a,h,s))
open(K+'harm/README.md','w').write('\n\n'.join(out)+'\n'); print(len(out)); print(out[0])
