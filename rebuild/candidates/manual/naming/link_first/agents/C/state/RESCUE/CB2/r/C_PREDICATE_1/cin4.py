from cin3 import *
if __name__=='__main__':
    V={'DBC_ct':v('DBC'),'DBC_ct_noda':v('DBC',da=0),'DBC_s4_noda':v('DBC',ct=0,da=0,spec=(4,)),'DBC_s23456':v('DBC',ct=0,spec=(2,3,4,5,6)),'DBC_s34':v('DBC',ct=0,spec=(3,4)),'DBC_s234':v('DBC',ct=0,spec=(2,3,4)),'DBC_s3':v('DBC',ct=0,spec=(3,)),'DBC_s35':v('DBC',ct=0,spec=(3,5)),'DBC_s36':v('DBC',ct=0,spec=(3,6)),'DBC_s346':v('DBC',ct=0,spec=(3,4,6)),'DBC_s345':v('DBC',ct=0,spec=(3,4,5)),'DBC_s3456':v('DBC',ct=0,spec=(3,4,5,6)),
       'DB_s34':v('DB',ct=0,spec=(3,4)),'DC_ct':v('DC'),'DC_s34':v('DC',ct=0,spec=(3,4))}
    crep([(n,t,F0) for n,t in V.items()])
