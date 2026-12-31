# desc.py (run by mkkit.sh): the descriptive names of the kit and its name spec, both from names1's input (spec.tsv is written there by spec.py); no flags change
import os,shutil
L=os.environ['L']; K='C_ONE_03'; I=os.environ['S']+'/swarm/names1/in/C_ONE_03/'
shutil.copyfile(I+'DESCRIPTIVE.tsv',L+'/k/%s/DESCRIPTIVE.tsv'%K); shutil.copyfile(I+'spec.tsv',L+'/k/%s.spec.tsv'%K)
print(K,'descriptive',sum(1 for _ in open(I+'DESCRIPTIVE.tsv'))-1,'spec',sum(1 for _ in open(I+'spec.tsv')))
