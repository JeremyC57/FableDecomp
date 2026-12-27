import os,re,struct,sys
S=os.environ['S']
exec(open(S+'/research/pe2/pushstr.py').read().split('\nfor a in')[0])
t=open(S+'/codex_review/kits/C_PKLISTS_2/README.md').read()
n=bad=0
for m in re.finditer(r'^\| (\w+) \| (0x[0-9A-F]{8}) \| (0:.*?) \|$',t,re.M):
    sl=[(int(a),int(b,16)) for a,b in re.findall(r'(\d+):(0x[0-9A-F]{8})',m[3])]
    k=len(sl); w=struct.unpack('<%dI'%(k+1),rd(int(m[2],16),4*(k+1)))
    for i,a in sl:
        n+=1
        if w[i]!=a: bad+=1; print('BAD',m[1],i,hex(w[i]),hex(a))
    print(m[1],k,'next word',hex(w[k]))
print('slots',n,'bad',bad)
