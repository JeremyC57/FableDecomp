import sys,os,re,struct; sys.path.insert(0,os.environ['L']+'/t'); sys.argv=['x']
exec(open(os.environ['L']+'/t/varsplit.py').read().split("L_=[l")[0])
for e,i,us in (('01229ad0','0121ee90','00765d90'),('01229b60','0121efc0','0098acf0'),('01229f90','0121f530','00829d90 0082ba00'),('0122a1e0','0121f810','008f78e0'),('0122a1f0','0121f830','008f78e0'),('0122a4a0','01223cc0','0098dd10'),('0122a5a0','01223dc0','00401780 004017b0 00401fe0 00402510'),('0122a870','01224170','009e5420'),('0122aa60','012242d0',''),('01229ba8','0121f074','00788198')):
    print('==',e,i)
    for u in [i]+us.split():
        S,R=syms(O+'/%s.obj'%u); print('  ',u,[(x[0][:90],'D' if x[2]>0 or x[1] else 'x',x[3]) for x in S.values() if re.search(r'@[23][A-Z]',x[0]) and not x[0].startswith('??_C')][:14])
