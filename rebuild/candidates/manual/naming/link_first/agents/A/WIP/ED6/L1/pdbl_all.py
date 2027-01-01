import sys,os
src=open(os.environ['S']+'/keep/ED6/pdblines.py').read()
i=src.index('    for va in vas:\n        o = va - 0x401000\n',src.index('sbase = 12'))
pre=src[:i]; post='''
    def fn(fid):
        no=struct.unpack_from('<I',chk,fid)[0]; e=names.index(b'\\0',12+no); return names[12+no:e].decode('latin1').rsplit('\\\\',1)[-1]
    T=[]
    for off,cb,fid,ls in lines: T.append((off,cb,fn(fid),ls[0][1],ls[-1][1]))
    T.sort(); print(len(T)); 
    for x in T: print('   %#x +%d %s %d-%d'%x)
    for va in []:
        o=va-0x401000; k=min(range(len(T)),key=lambda x:abs(T[x][0]-o)); print('want %#x'%o)
        for x in T[max(0,k-4):k+5]: print('   %#x +%d %s %d-%d'%x)
'''
exec(pre+post)
