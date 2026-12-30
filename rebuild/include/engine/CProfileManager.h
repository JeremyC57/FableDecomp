#ifndef FABLE_ENGINE_CPROFILEMANAGER_H
#define FABLE_ENGINE_CPROFILEMANAGER_H
// CProfileManager: the profile manager that CSystemManager holds (engine/CSystemManager.h, ProfileManager +0xF8). Ego_r.pdb and FableWin.pdb.
// Declarations only: the members (Ego_r.pdb: 144 bytes) are not laid out here, so do not take its size or derive from it.
class CProfileManager {
public:
    void Update();                                                       // 0x009F8C10
#ifdef FABLE_RETAIL_CPROFILEMANAGER_DRAWPROFILES_ONE
    void DrawProfiles(const class C2DBoxF&, const class CFontBank&);     // 0x009F8D60
#endif
};
#endif // FABLE_ENGINE_CPROFILEMANAGER_H
