import re,sys,os
for h in sys.argv[1:]:
    p='t/hdr/rebuild/include/engine/%s.h'%h
    if not os.path.exists(p): p='../../wt_cd2_t/rebuild/include/engine/%s.h'%h
    t=open(p,encoding='latin1').read().replace('\r','')
    t=re.sub(r'/\*.*?\*/','',t,flags=re.S); t=re.sub(r'//[^\n]*','',t); t=re.sub(r'[ \t]+\n','\n',t); t=re.sub(r'\n+','\n',t); t=re.sub(r'(?m)^[ \t]+',' ',t)
    print('=====',h,len(t)); print(t[:int(os.environ.get('N','9000'))])
