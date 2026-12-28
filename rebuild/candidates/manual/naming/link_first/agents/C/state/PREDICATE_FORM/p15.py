import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from p14 import *
J=[]
for p in (['','ab3','','cfoM','m'],['','ab3','','cfo','M','m'],['','ab3','','cfoM','','m'],['','ab3','','cfoN','m'],['','ab3','','cfoMN','m'],['','ab3','','cfoM','N','m'],['','ab3','','cfoMm'],['','ab3','','cfoMNm'],['','ab3','M','cfom'],['','ab3','','M','cfom'],['','ab3','','Mcfo','','N','','m'],['','ab3M','','cfom']):
    J.append(('15_'+'-'.join(x or '.' for x in p),'00ef7060',src3(5,p),F0))
rep(J)
