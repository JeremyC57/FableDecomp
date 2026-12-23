from shared_auto import *
for a,(n,e,k) in sorted(R.items()):
    if k in('DD','D1'): print(a,k,n[:70],'|',e[:90].replace('class by the ',''),'|',who(a),'HOT' if a in HOT else '')
