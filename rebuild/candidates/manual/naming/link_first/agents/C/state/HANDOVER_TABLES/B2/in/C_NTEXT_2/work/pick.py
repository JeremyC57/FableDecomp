"""pick.py ROW NAME: writes the variant NAME of var/ROW.txt into cure/ROW.cpp"""
import sys,re
r,n=sys.argv[1:]; p=f'cure/{r}.cpp'; t=open(p).read()
for blk in open(f'var/{r}.txt').read().split('\n###\n'):
    if blk.strip().split('\n')[0]==n:
        for a,b in re.findall(r'<<<\n(.*?)\n===\n(.*?)\n?>>>',blk,re.S): assert a in t; t=t.replace(a,b)
        open(p,'w').write(t); print('ok')
