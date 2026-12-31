#ifndef FABLE_ENGINE_CPROFILEMANAGER_H
#define FABLE_ENGINE_CPROFILEMANAGER_H
// CProfileManager: the profile manager that CSystemManager holds (engine/CSystemManager.h, ProfileManager +0xF8). Ego_r.pdb and FableWin.pdb.
// Declarations only: the members (Ego_r.pdb: 144 bytes) are not laid out here, so do not take its size or derive from it.
#ifdef FABLE_RETAIL_CPROFILEMANAGER_PROFILETREE_ONE
// Opt-in (rows 0x009F9A90, 0x009F9B30, 0x009F9B80, 0x009F9C20): the profile and its tree node. Members: Ego_r.pdb layout, STLport containers.
#include "fable_string.h"
#include "stlport/fable_containers.h"
class CProfileManager;
class CProfile {
public:
    CProfile(const CProfile& other);                        // 0x009F9450
    CProfileManager* Manager;                               // +0x00
    double           StartTime;                             // +0x08
    double           TotalTime;                             // +0x10
    double           LastTime;                              // +0x18
    bool             Running;                               // +0x20
    double           Percentage;                            // +0x28
    CWideString      Name;                                  // +0x30
    long             TreeDepth;                             // +0x34
    bool             NewNode;                               // +0x38
    long             Visible;                               // +0x3c
    long             CallCounter;                           // +0x40
    long             UpdatedCallCounter;                    // +0x44
};
#endif
class CProfileManager {
public:
#ifdef FABLE_RETAIL_CPROFILEMANAGER_PROFILETREE_ONE
    struct CProfileTreeEntry {
        CProfile                        Profile;            // +0x00
        long                            ID;                 // +0x48
        std::vector<CProfileTreeEntry*> Children;           // +0x4c
        CProfileTreeEntry*              Parent;             // +0x58
    };
#endif
    void Update();                                                       // 0x009F8C10
#ifdef FABLE_RETAIL_CPROFILEMANAGER_DRAWPROFILES_ONE
    void DrawProfiles(const class C2DBoxF&, const class CFontBank&);     // 0x009F8D60
#endif
};
#endif // FABLE_ENGINE_CPROFILEMANAGER_H
