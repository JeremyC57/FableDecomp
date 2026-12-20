import os,re,glob,json
W=os.environ['W']; K=os.environ['S']+'/p9_b1c/kits/B_RTREEBASIS_1'
# addr: (kit, container addr, ctor addr, ctor kind, lo nb desc, hi nb desc)
E={
'00b44290':(1,'00b44320','00b442e0','map<long, CFileBlock>::map()','0x00B44250 (this tree\'s clear, itself a one-source descriptive name, so not a witness)','0x00B442E0 (the container\'s constructor)'),
'009ef430':(3,'009ef8b0','009ef870','map<char, CCharString>::map()','0x009EF400 (unrowed)','0x009EF480 (unrowed); the rows next in the census (0x009EF320 clear, 0x009EF360 find) belong to another tree, map<CCharString, CCharString>, which is parallel adjacency'),
'009eff10':(5,'009effa0','009eff60','map<CCharString, CCountedPointer<CConsoleInputBase> >::map()','0x009EFEC0 (unrowed)','0x009EFF60 (the container\'s constructor)'),
'00a2cc20':(6,'00a2d290','00a2d250','map<unsigned long, CCountedPointer<C3DAnimation2> >::map()','0x00A2CBD0 (vector<C3DAnimationInfo>::erase, another container)','0x00A2CC70 (unrowed)'),
'00bce550':(7,'00bce5e0','00bce5a0','map<unsigned long, CCountedPointer<CVertexBufferWin32> >::map()','0x00BCE510 (this tree\'s clear, itself a one-source descriptive name, so not a witness)','0x00BCE5A0 (the container\'s constructor)'),
'009f1130':(8,'009f1400','009f13c0','map<unsigned long, CCodeSectionManager::CSectionDesc>::map()','0x009F1100 (unrowed)','0x009F1180 (this tree\'s insert_unique, but split_unknown, which EXTRA_RULES rules out as a member-run witness)'),
'00b2f1f0':(10,'00b2f520','00b2f4e0','map<pair<long, long>, CEngineTextureMorph>::map()','0x00B2F1E0 (unrowed)','0x00B2F240 (this tree\'s insert_unique, but split_unknown, not a member-run witness)'),
'00ad6810':(12,'00ad7300','00ad72c0','map<unsigned long, CContractionReference>::map()','0x00AD67E0 (unrowed)','0x00AD6860 (vector<COptimisedFace>::resize, another container)'),
'00ad4f30':(13,'00ad5e00','00ad5dc0','map<pair<long, long>, CCountedPointer<CVertexPairContraction> >::map()','0x00AD4E20 (a vector _M_insert_overflow, split_unknown, another container)','0x00AD4F80 (a stand-in ??_G)'),
'00ad5f00':(15,'00ad6650','00ad6610','multimap<float, CCountedPointer<CVertexPairContraction> >::multimap()','0x00AD5ED0 (CCountedPointer<CVertexPairContraction>::DeleteData, another type)','0x00AD5F50 (unrowed)'),
}
WIT={'00ad2f60':(4,'00ad2f20'),'009c2630':(9,'009c25f0'),'00b96b60':(11,'00b96b20')}
PDBFIX='(a) none of the three PDB name sets holds a ??1?$_Rb_tree@ name (FableWin.pdb, a Dinkumware build where ~_Rb_tree is always inlined, holds the container\'s destructor spelling instead)'
def src(a): return glob.glob(W+'/rebuild/src/compiled/00/*/*_%s.cpp'%a)[0]
cont='set' 
out={}
for a,(k,c,ct,ck,lo,hi) in E.items():
    s=open(src(a)).read()
    kind='multimap' if 'multimap' in ck else ('set' if ck.startswith('set') else 'map')
    blk=("// Order (B_RTREEDTOR_%d; reworded by B1c, kit B_RTREEBASIS_1, under A's batch-3 ruling (2)): this body was placed by ELIMINATION and stays\n"
         "//   landed. The container side is decided: 0x%s directly follows %s 0x%s (agree_pdb), VC7.1 emitting the container's constructor\n"
         "//   and destructor together. This body has no positive witness of its own: it does not follow the tree's constructor, and neither retail\n"
         "//   neighbour is a non-stand-in member of this _Rb_tree instantiation (below: %s; above: %s).\n"
         "//   It is the ~_Rb_tree because it is the pair's other body and the PDB name sets, the census and the Ego_r layouts show no other container\n"
         "//   over this tree (no ~multimap / ~set / ~map besides the one above, no sole-member class). Under EXTRA_RULES \"Tree-dtor twin placed by the\n"
         "//   tree's own member run\" a new pair of this kind would be held. %s; $MAP has no name at either address.\n"
         "//   Descriptive-by-library (descriptive_names.tsv line).\n")%(k,c.upper(),ck,ct.upper(),lo,hi,PDBFIX[0].upper()+PDBFIX[1:].replace('(a) n','N'))
    s2=re.sub(r'// Order \(R-B1-2 step 2\):.*?(?=// Was the stand-in)',lambda m:blk,s,flags=re.S)
    assert s2!=s and 'hold no STL' not in s2,a
    out[a]=s2
for a,(k,ct) in WIT.items():
    s=open(src(a)).read()
    s2=s.replace('(a) the PDB name sets hold no STL instance names',PDBFIX)
    assert s2!=s and 'hold no STL' not in s2,a
    out[a]=s2
for a,s in out.items(): open(K+'/src/%s.cpp'%a,'w').write(s)
print(len(out))
