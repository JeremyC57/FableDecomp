"""g1.py : clash fixes of C_ONE_06A after build 6 (0045228f strong again, 0066e941 thin over 0066e985, 0066ece6 from the shared header): the four tried texts w/clash -> master w/06"""
import glob,shutil
for a in ('0045228f','0066e941','0066e985','0066ece6'):
    s,=glob.glob('w/clash/rebuild/src/compiled/00/*/*%s.cpp'%a); d=s.replace('w/clash','w/06'); print(d[-60:]); shutil.copyfile(s,d)
