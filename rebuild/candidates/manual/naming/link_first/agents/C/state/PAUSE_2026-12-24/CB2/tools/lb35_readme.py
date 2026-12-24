import os,re
p=os.environ['S']+'/codex_review/kits/C_LOCALBODIES_1/README.md'; t=open(p).read()
def r(o,n,c=1):
    global t
    assert t.count(o)==c,(t.count(o),o[:90]); t=t.replace(o,n)
i=t.index('from plan C6, groups LOCAL_DECL'); j=t.index('\n',i)
t=t[:i]+"from plan C6, groups LOCAL_DECL (33 rows) and VERTEXBUFFERBASE_CTOR (2 rows). 35 rows; no shared header, compiler flag or name changes. Built with `respell_batch.py prep / build` (identity lines in `logs/HAND.tsv`, edits in `logs/edits.patch`). Built at b274289bcc; the commit of the full gate stands in section 3. It needs no other open kit."+t[j:]
r(' 0x00AC96E0 0x00B05A90 0x00B6FA40 0x00B70230 0x00BA50A0)',' 0x00B05A90 0x00B6FA40 0x00B70230)')
r('ComputeContraction in 0x00AC96E0 had 23 bytes against 1045, the destroy loop','the destroy loop')
r('beside it (24 rows)','beside it (20 rows)')
i=t.index('**0x00AC96E0 and 0x00AC8A60 (COpt'); j=t.index('\n\n',i)+2
t=t[:i]+'''**Four rows of the first build are not in the kit.** The full gate of the 39 row build stopped in step 6b, because another landed row holds the same function too; the kit `C_LOCALBODIES_2` takes them later.

| Row | Why it is out |
|---|---|
| 0x00AC8A60 UpdateCost, 0x00AC96E0 UpdateContractions | UpdateCost is also a strong symbol in 0x00ACD960; the edit made the copy in 0x00AC96E0 pick-any beside two strong ones |
| 0x00BA50A0 SetupStaticBlocks | also a strong symbol in 0x00BA2350, 0x00BA5260 and 0x00BA6240 |
| 0x00A4B020 vector<CLipSyncFrameData>::_M_fill_insert | 0x00A495F0 calls a copy of its own with other bytes |

'''+t[j:]
gone=('0x00AC92C0','0x00AD3C30','0x00BA4A40','0x00BA9830','0x00BA9A70','0x00A4AA70','0x00AC8A60 | Q','0x00AD4540','0x00AD54B0')
for g in gone:
    n=len(t); t=re.sub(r'(?m)^\| '+re.escape(g)+r'.*\n','',t); assert len(t)<n,g
r('**Copies that leave: 37.**','**Copies that leave: 31.**'); r('equal to the landed row: 16**','equal to the landed row: 12**')
r('41 entries closed (0x00AC8A60 is not in the plan),','36 entries closed,')
for x in (' 1 CEnginePrimitiveManagerMeshBase::Get2DAlphaMaskTexture,',' 1 CEnginePrimitiveManagerMeshBase::GetReflectionTexture,',' 1 CEnginePrimitiveManagerStaticMeshesBase::SetupStaticBlocksBlankTextures,',' 1 COptimisedPrimitive::ComputeContraction,'): r(x,'')
r('2 std::uninitialized_fill_n','1 std::uninitialized_fill_n')
r('all 39 rows','all 35 rows')
r('For 21 of the 36 copies of the plan the census','For 18 of the 31 copies the census'); r('10 were idle','8 were idle')
r('CEnginePrimitiveManagerMeshBase::Get2DAlphaMaskTexture in 0x00BA50A0; CEnginePrimitiveManagerMeshBase::GetReflectionTexture in 0x00BA50A0; ','')
i=t.index(' 0x00A4B020: std::__uninit'); j=t.index(' 0x00A81790: std::__copy<',i); t=t[:i]+t[j:]
i=t.index('; 0x00BA50A0: C3DMeshMaterial'); j=t.index('\n',i); t=t[:i]+'.'+t[j:]
i=t.index(' The copies of 0x00AC96E0 and 0x00AC8A60 were also'); j=t.index('\n',i); t=t[:i]+t[j:]
r('- Build: 39 rows proven, 39 unchanged leaves, 0 lines left. Behaviour tests of the rows: 39 PASS','- Build: 35 rows proven, 35 unchanged leaves, 0 lines left. Behaviour tests of the rows: 35 PASS')
r('land: 39 rows use','land: 35 rows use'); r('- Body: 39 rows carried','- Body: 35 rows carried')
open(p,'w').write(t)
