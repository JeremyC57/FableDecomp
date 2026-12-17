set -e
C=rebuild/src/compiled
chk() { grep -q -F -- "$1" "$2" || { echo "EDIT_MISS [$1] $2"; exit 1; }; }
# 013d2890 CMatrix4x4::Identity (Ego_d ?Identity@CMatrix4x4@@2V1@B, const)
f=$(ls $C/01/22/*_01224340.cpp)
sed -i 's|^    static CMatrix4x4 Identity;   |    static const CMatrix4x4 Identity;|; s|^CMatrix4x4 CMatrix4x4::Identity(MATRIX34_INIT_IDENTITY);|const CMatrix4x4 CMatrix4x4::Identity(MATRIX34_INIT_IDENTITY);|' $f
chk 'static const CMatrix4x4 Identity;' $f; chk 'const CMatrix4x4 CMatrix4x4::Identity(' $f
f=$(ls $C/00/ad/*_00adf300.cpp)
sed -i 's|^    void AlignedTransformTransposedAssumeW(const C4DVector\* in, C4DVector\* out, unsigned long count, float w) const;   // 0x00A5CB90$|&\n    static const CMatrix4x4 Identity;                         // 0x013D2890 (Ego_d ?Identity@CMatrix4x4@@2V1@B)|' $f
sed -i '/^extern const CMatrix4x4 g_ParticleDragReference;/d; s|InterpolateTo(g_ParticleDragReference,|InterpolateTo(CMatrix4x4::Identity,|' $f
chk 'static const CMatrix4x4 Identity;' $f; chk 'InterpolateTo(CMatrix4x4::Identity,' $f
# 01399d44 ZBUFFER_PARTITION_MAIN_SCENE_START
f=$(ls $C/00/b3/*_00b314e0.cpp)
sed -i 's|^extern float g_DefaultZBufferStart;  |extern const float ZBUFFER_PARTITION_MAIN_SCENE_START;|; s|\bg_DefaultZBufferStart\b|ZBUFFER_PARTITION_MAIN_SCENE_START|g' $f
chk 'extern const float ZBUFFER_PARTITION_MAIN_SCENE_START;' $f
# 013984d0 GUseSegmentationPhysics (Ego_d)
f=$(ls $C/00/a1/*_00a18760.cpp)
sed -i 's|^extern unsigned char g_bUsePhysicsMeshSegmentation;|extern bool GUseSegmentationPhysics;|; s|\bg_bUsePhysicsMeshSegmentation\b|GUseSegmentationPhysics|g' $f
chk 'extern bool GUseSegmentationPhysics;' $f
f=$(ls $C/00/a1/*_00a187c0.cpp)
sed -i 's|\bg_PhysicsUseSegmentation\b|GUseSegmentationPhysics|g' $f
chk 'extern bool GUseSegmentationPhysics;' $f
# 0137cdf0/fc/08 inventory anim axes (non-const .data)
f=$(ls $C/00/5b/*_005bd699.cpp)
for a in X Y Z; do sed -i "s|^extern const C3DVector g_${a}Axis;|extern C3DVector g_InventoryAnim${a}Axis;|; s|\bg_${a}Axis\b|g_InventoryAnim${a}Axis|g" $f; chk "extern C3DVector g_InventoryAnim${a}Axis;" $f; done
# 013d2e08 GParticleGraphicBank
f=$(ls $C/00/ae/*_00aeaa80.cpp)
sed -i 's|^extern void\* g_value;  |extern const CGraphicDataBank* GParticleGraphicBank;|; s|    g_value = (void\*)&bank;|    GParticleGraphicBank = \&bank;|' $f
chk 'extern const CGraphicDataBank* GParticleGraphicBank;' $f; chk 'GParticleGraphicBank = &bank;' $f
echo EDIT_OK
