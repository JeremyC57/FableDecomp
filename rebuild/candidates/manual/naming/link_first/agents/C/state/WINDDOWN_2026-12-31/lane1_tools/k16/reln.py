import sys,re,subprocess
sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/wt_coord/tools/decomp_pipeline/linux_lane/lane_tools/coordinator')
import struct
def rd(p):
    b=open(p,'rb').read(); n=struct.unpack_from('<H',b,2)[0]; so,ns=struct.unpack_from('<II',b,8); st=so+18*ns; Y=[]; i=0
    while i<ns:
        r=b[so+18*i:so+18*i+18]; nm=r[:8]; nm=b[st+struct.unpack('<I',nm[4:])[0]:].split(b'\0',1)[0] if nm[:4]==b'\0\0\0\0' else nm.rstrip(b'\0'); Y.append((nm.decode('latin1'),struct.unpack_from('<IhH',r,8),r[16])); i+=1+r[17]; Y+= [None]*r[17]
    S={}
    for k in range(n):
        o=20+struct.unpack_from('<H',b,16)[0]+40*k; sz,ra,rr,_,nr=struct.unpack_from('<IIIIH',b,o+16); d=b[ra:ra+sz]; R=[]
        for j in range(nr):
            v,s,t=struct.unpack_from('<IIH',b,rr+10*j); R.append((v,re.sub(r'\?A0x[0-9a-f]{8}','?A0x',Y[s][0]),t))
        S[k+1]=(d,R)
    return {y[0]:S[y[1][1]] for y in Y if y and y[1][1]>0 and y[2]==2 and y[1][0]==0}
for l in open('/tmp/claude-0/s/912842151751/scratchpad/swarm/names1/k16/used.txt'):
    q=l.rstrip('\n').split('\t')
    if len(q)>6 and q[4].startswith('USED') and 'DIFF' in q[5]:
        a=rd('t/ho16/obj/%s.obj'%q[0]); b=rd('t/so16/obj/%s.obj'%q[0]); s=q[6]
        if s not in a: print(q[0],q[1],'NOT IN HEAD',s[:80]); continue
        print(q[0],q[1],'bytes','same' if a[s][0]==b[s][0] else 'DIFF','relocs','same' if a[s][1]==b[s][1] else 'DIFF %s'%[(x[1][:90],y[1][:90]) for x,y in zip(a[s][1],b[s][1]) if x!=y])
