import os,sys
S=os.environ['S']; os.environ['LT']=S+'/wt_coord/tools/decomp_pipeline/linux_lane/lane_tools'; sys.path.insert(0,S+'/lanes/CB3/nv/pt'); import pdbtypes,struct
for p in ('Ego_r','FableWin'):
    P=pdbtypes.T(S+'/pdb/debug tlc/%s.pdb'%p); T=P.t
    it=T.items() if hasattr(T,'items') else enumerate(T)
    for i,v in it:
        if not v or v[0] not in(0x1504,0x1505): continue
        if b'CCombatAbilityBlockingData\0' in v[1]:
            b=v[1]; cnt,prop,fl,der,vs=struct.unpack_from('<HHIII',b,0); print(p,hex(i),'count',cnt,'prop',hex(prop),'fields',hex(fl),b[16:].split(b"\0"))
    for i in ([0x1cf87,0x3f004,0x47c87] if p=='Ego_r' else [0x1dc53,0x44536,0x50356]):
        u=struct.unpack_from('<I',T[i][1],4)[0]
        for f in P.fields(u):
            if f[0] in('base','member'): print('  ',p,hex(i),f if f[0]=='member' else (f[0],P.p._class(f[1])[1],f[2]), P.ty(f[3]) if f[0]=='member' else '')
        print('  ',p,hex(i),[ (m['text'],'made' if m['artificial'] else '') for m in P.cls('CCombatAbilityBlockingData')[1] if 'operator=' in m['text']],[f for f in P.fields(u) if f[0]=='method' and f[1]=='operator='])
