B='/opt/fable_lane/p9_b4/'; own={l.split('\t')[0]:l.rstrip('\n').split('\t')[1:] for l in open(B+'k_d4/own.tsv')}
R='renbase.cpp'; A='amfilter.cpp'
T={'00ca53c0':(R,'slot 0 of the IPin vftable 0x012BF3C0, its only reference beside the landed thunks'),'00ca53f0':(R,'slot 1 of the IPin vftable 0x012BF3C0, its only reference beside the landed thunks'),
'00ca5510':(R,'slot 2 of the IPin vftable 0x012BF3C0'),'00ca8ec0':(R,'slot 5 of the IMemInputPin vftable 0x012BF388'),
'00ca71e0':(R,'slot 3 of the vftable 0x012BF408'),'00ca7340':(R,'slot 3 of the vftable 0x012BF498'),'00ca73d0':(R,'slot 3 of the vftable 0x012BF5D8'),
'00caaf90':(A,'slot 7 of the vftable 0x012BF69C'),'00cab750':(A,'slot 3 of the vftable 0x012BF7A8'),'00cabc60':(A,'slot 3 of the vftable 0x012BF83C')}
head={l.split('\t')[0]:l.split('\t')[1] for l in open(B+'w2/rebuild/oracles/descriptive_names.tsv').read().splitlines() if '\t' in l}
o=['action\taddress\tsymbol\tbasis\tnote']
for a,(f,n) in sorted(T.items()):
    s=own[a][1]; act='replace' if a in head else 'add'; o.append('\t'.join([act,a,s,'sdk:DirectShow BaseClasses/%s %s'%(f,s),'the vendor object has this symbol in the same slot; '+n+('; was:'+head[a] if a in head else '')]))
o.insert(1,'\t'.join(['add','00a3bd00',own['00a3bd00'][1],'sdk:DirectShow BaseClasses/renbase.cpp '+own['00a3bd00'][1],'the vendor object has this symbol in the same slot; slot 0 of the vftables 0x0129D04C and 0x012BF598']))
a='00a3b5f0'; o.append('\t'.join(['replace',a,own[a][1],'sdk:DirectShow BaseClasses/renbase.cpp SetMediaType','class CTextureRenderer (Ego_r.pdb, RTTI) overrides the virtual SetMediaType(const CMediaType*) of CBaseRenderer: its slot of the vftable 0x0129D08C; name absent from the PDB name sets; was:'+head[a]]))
open(B+'k_d4/DESCRIPTIVE.tsv','w').write('\n'.join(o)+'\n'); print('\n'.join(x[:230] for x in o))
