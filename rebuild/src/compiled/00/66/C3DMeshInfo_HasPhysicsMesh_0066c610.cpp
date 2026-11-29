class CRegionMinimap { public:
    char pad[0x28];
    void* PD3DSurface;   // +0x28: RegionMinimapSurface (CSurface, +0x24) -> its Direct3D surface
    bool IsValid() const;
};

bool CRegionMinimap::IsValid() const
{
    return this->PD3DSurface != 0;
}
// Naming (NF494, 2026-11-29): self ?HasPhysicsMesh@C3DMeshInfo@@QAE_NXZ (0x00A23C40 owns it) -> ?IsValid@CRegionMinimap@@QBE_NXZ (both PDB sets; extent IN mini_map_region core; its only retail caller CMiniMapDisplay::InitialiseMiniMapFileLoading_Region is the donor caller; +0x28 is the RegionMinimapSurface (CSurface, +0x24) Direct3D pointer in the Ego_r layout; Ego_r bracket OUT, so also registered in descriptive_names.tsv).
