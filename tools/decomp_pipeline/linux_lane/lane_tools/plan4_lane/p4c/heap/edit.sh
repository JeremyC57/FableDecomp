set -e
R() { old=$1; new=$2; shift 2; for f in "$@"; do [ -f "$f" ] || { echo "MISSING $f"; exit 1; }; sed -i "s/\b$old\b/$new/g" "$f"; done; }
C=rebuild/src/compiled; T=rebuild/tests
R RandomAccelerationHeap LOCAL_HEAP_CRandomAcceleration $C/00/af/*_00af8620.cpp $C/00/af/*_00af8680.cpp $C/01/22/*_0122ac70.cpp $T/00/af/*_00af8620_test.cpp $T/00/af/*_00af8680_test.cpp
R g_UnprovenDynamicHeap_013D2E38 LOCAL_HEAP_CRandomAcceleration $C/01/22/*_012244f0.cpp $T/01/22/*_012244f0_test.cpp
R ParticleHeap LOCAL_HEAP_CParticle $C/00/af/*_00af8650.cpp $C/00/af/*_00af86c0.cpp $T/00/af/*_00af8650_test.cpp $T/00/af/*_00af86c0_test.cpp
R DecalHeap LOCAL_HEAP_CDecal $C/00/af/*_00af8ad0.cpp $C/00/af/*_00af8b00.cpp $C/01/22/*_0122acb0.cpp $T/00/af/*_00af8ad0_test.cpp $T/00/af/*_00af8b00_test.cpp
R g_UnprovenDynamicHeap_01427E20 LOCAL_HEAP_CDecal $C/01/22/*_01224590.cpp $T/01/22/*_01224590_test.cpp
F=$C/00/b4/CEngineLightingManager_AddLightPrimitive_00b480e0.cpp; FT=$T/00/b4/CEngineLightingManager_AddLightPrimitive_00b480e0_test.cpp
R g_ShadowedSpotLightHeap LOCAL_HEAP_CEngineLightingManager__ManagerShadowedSpotLight $F $FT
for f in $F $FT; do sed -i 's/^template <int SIZE, int COUNT> struct CDynamicObjectHeap : CDynamicObjectHeapBase {$/template <int SIZE, int COUNT> class CDynamicObjectHeap : public CDynamicObjectHeapBase { public:   \/\/ class: retail mangles ?$CDynamicObjectHeap with V/' $f; done
grep -c 'class CDynamicObjectHeap : public CDynamicObjectHeapBase { public:' $F $FT || true
