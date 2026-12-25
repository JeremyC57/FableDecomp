import os
S='/tmp/claude-0/s/912842151751/scratchpad'; R=S+'/lanes/CB2/r/C_IPTR/'
L=open(R+'report.tsv').readlines(); T=[l.split('\t')[0] for l in L if l.split('\t')[1] in ('COMPILE',) and os.path.exists(R+'hand/%s.cpp'%l[:8])]
open(R+'report.tsv','w').writelines(l for l in L if l.split('\t')[0] not in T)
with open(S+'/lanes/CB2/r/tq.txt','a') as f:
    for i in range(0,len(T),8): f.write('! cd %s/wt_cb2_h && . %s/lanes/CB2/e.sh && cd %s/wt_cb2_h && python3 %siptr.py %s >> %srun.log 2>&1\n'%(S,S,S,R,' '.join(T[i:i+8]),R))
print(len(T))
