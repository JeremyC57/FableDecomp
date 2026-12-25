# mkhdr2.py : shared headers of the camera modes (switch FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL): every virtual function, access and member of the PDB class records
import os,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; H=S+'wt_cb2_h/rebuild/include/engine/'; O=S+'lanes/CB2/r/C_CAMTAB_1/inc/engine/'
SW='FABLE_RETAIL_NCAMERAMODES_MODE_VIRTUAL_MODEL'
CT='CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def'
M={}
M['CStringAndCageBase']=('CBase',f'''class CStringAndCageBase : public CBase {{
public:
    CStringAndCageBase({CT}, float string_length, float cage_radius, float height_offset)
        : CBase(cam_man, cam_mode_def), DesiredHeightOffset(height_offset), DesiredStringLength(string_length), DesiredCageRadius(cage_radius),
          NextAutoGoBehindWF(-1), TimerForExpansion(-1) {{}}
    virtual ~CStringAndCageBase() {{}}
    virtual void Update();                                       // slot 1, 0x008728C0
    virtual void OnInit();                                       // slot 21, 0x00872630
    virtual void OnDie();                                        // slot 22, 0x0069DD00
    virtual void OnReset();                                      // slot 23, 0x00871EC0
    virtual bool IsShortenOnOcclusion() const;                   // slot 6, 0x0069DD10
    virtual bool IsStringAndCage() const;                        // slot 14, 0x0069DD20
    virtual bool IsAvoidLandscape() const;                       // slot 9, 0x0069DD30
protected:
    virtual C3DVector GetStringBaseOffset() const;               // slot 24, 0x0069DD40
    virtual C3DVector GetCageBaseOffset() const;                 // slot 25, 0x0069DD60
    virtual void SetUpPhysics();                                 // slot 26, 0x0069DD80
    virtual bool IsZTargeting() const;                           // slot 27, 0x0069DD90
    virtual bool IsAutoGoBehind() const;                         // slot 28, 0x0069DDA0
    virtual float GetAutoGoBehindTime() const;                   // slot 29, 0x0069DDB0
    virtual void SetSACPosition(const C3DVector& pos);           // slot 30, 0x0069DDC0
    virtual bool IsDriftToMaxStringLength() const;               // slot 31, 0x0069DDE0
private:
    float DesiredHeightOffset, DesiredStringLength, DesiredCageRadius;
    float CurrentHeightOffset, CurrentStringLength, CurrentCageRadius;
    long NextAutoGoBehindWF, TimerForExpansion;
    bool DriftToMaxStringLength;
}};
''',0xc8,'')
def sac(n,slots,extra): return ('CStringAndCageBase',f'''class {n} : public CStringAndCageBase {{
public:
    {n}({CT}, float string_length, float cage_radius,
        float height_offset, bool auto_go_behind, float auto_go_behind_time, float default_fov);   // {slots[0]}
    virtual EMode GetModeType() const;                           // slot 2, {slots[1]}
    virtual float GetDefaultFOV() const;                         // slot 18, {slots[2]}
protected:
    virtual void SetUpPhysics();                                 // slot 26, {slots[3]}
    virtual void SetSACPosition(const C3DVector& pos);           // slot 30, {slots[4]}
    virtual bool IsAutoGoBehind() const;                         // slot 28, {slots[5]}
    virtual float GetAutoGoBehindTime() const;                   // slot 29, {slots[6]}
{extra}private:
    bool AutoGoBehind;                                           // +0xc8
    float AutoGoBehindTime;                                      // +0xcc
}};
''',0xd0,'')
M['CStringAndCage']=sac('CStringAndCage',['0x0069DE30','0x0069DEA0','0x0069DEB0','0x00873250','0x00871E40','0x0069DEC0','0x0069DED0'],'')
M['CSACCombat']=sac('CSACCombat',['0x008733D0','0x00873440','0x00873450','0x008732D0','0x00871E60','0x00873460','0x00873470'],'    virtual bool IsDriftToMaxStringLength() const;               // slot 31, 0x00873480\n')
M['CCameraPointModeBase']=('CBase',f'''class CCameraPointModeBase : public CBase {{
public:
    CCameraPointModeBase({CT}, const CThing& camera_point);
    virtual void OnInit();                                       // slot 21, 0x0084FEA0
    virtual void OnDie();                                        // slot 22, 0x0084FDB0
    virtual void Update();                                       // slot 1, 0x0084FDC0
    virtual bool IsUseRightStickLookAround() const;              // slot 4, 0x0056E260
    virtual float GetDefaultFOV() const;                         // slot 18, 0x0056E270
    virtual void OnInitLeaf();                                   // slot 24, 0x0056E280
    virtual void OnDieLeaf();                                    // slot 25, 0x0056E290
    virtual CCountedPointer<CSubComponentBase> GetPhysicsMode(); // slot 26, 0x0084FF90
    virtual void UpdateDesiredPos(C3DVector& desired_pos) = 0;   // slot 27
    virtual bool IsTrackObservedThing() const;                   // slot 28, 0x0056E2A0
    virtual C3DVector GetLookDirection() const;                  // slot 29, 0x0056E2B0
protected:
#ifdef FABLE_RETAIL_NCAMERAMODES_CCAMERAPOINTMODEBASE_DTOR_INLINE
    virtual ~CCameraPointModeBase() {{}}                           // 0x0056E2D0, expanded in the deleting destructor 0x0056E2F0
#else
    virtual ~CCameraPointModeBase();                             // 0x0056E2D0
#endif
    CIntelligentPointer<const CThing> PCameraPoint;              // +0xa4
    C3DVector Pos;                                               // +0xac
    float FOV;                                                   // +0xb8
    bool CutInto;                                                // +0xbc
    bool CutOutOf;                                               // +0xbd
}};
''',0xc0,'#include "engine/CIntelligentPointer.h"\nclass CThing;\n')
M['CSnapToPoint']=('CCameraPointModeBase',f'''class CSnapToPoint : public CCameraPointModeBase {{
public:
    virtual EMode GetModeType() const;                           // slot 2, 0x0056E380
    virtual void OnInitLeaf();                                   // slot 24, 0x00850700
    virtual void OnDieLeaf();                                    // slot 25, 0x0056E390
    virtual void UpdateDesiredPos(C3DVector& desired_pos);       // slot 27, 0x008506E0
    virtual bool IsTrackObservedThing() const;                   // slot 28, 0x0056E3A0
    virtual C3DVector GetLookDirection() const;                  // slot 29, 0x0056E3B0
    CSnapToPoint({CT}, const CThing& camera_point);
    virtual ~CSnapToPoint() {{}}                                   // expanded in the deleting destructor 0x0056E3E0
private:
    bool TrackThing;                                             // +0xc0
    C3DVector LookDirection;                                     // +0xc1
}};
''',0xd0,'')
M['CFixedDolly']=('CCameraPointModeBase',f'''class CFixedDolly : public CCameraPointModeBase {{
public:
    virtual EMode GetModeType() const;                           // slot 2, 0x0069DF30
    virtual void OnInitLeaf();                                   // slot 24, 0x0087B6F0
    virtual void OnDieLeaf();                                    // slot 25, 0x0069DF40
    virtual void UpdateDesiredPos(C3DVector& desired_pos);       // slot 27, 0x0087B690
    virtual CCountedPointer<CSubComponentBase> GetPhysicsMode(); // slot 26, 0x0087B770
    CFixedDolly({CT}, const CThing& camera_point);
    virtual ~CFixedDolly() {{}}                                    // expanded in the deleting destructor 0x0069DF50
private:
    C3DVector DollyVector;                                       // +0xc0
}};
''',0xcc,'')
def init(n,a): return f'''    class {n}Init : public CBaseInit {{
    public:
        virtual CBase* Alloc(CGameCameraManager& cam_man, const CDefPointer<const CCameraModeDef>& cam_mode_def) const;   // {a}
    }};
'''
M['CZTargetNew']=('CBase',f'''class CZTargetNew : public CBase {{
public:
    virtual EMode GetModeType() const;                           // slot 2, 0x00873390
    CZTargetNew({CT}) : CBase(cam_man, cam_mode_def) {{}}
{init('CZTargetNew','0x00873200')}    virtual void OnInit();                                       // slot 21, 0x00872A20
    virtual void OnDie();                                        // slot 22, 0x008733A0
    virtual void Update();                                       // slot 1, 0x00873030
    virtual void UpdateCoordSystem();                            // slot 24, 0x00872EC0
    virtual bool IsFinished() const;                             // slot 13, 0x00871EB0
    virtual bool IsShortenOnOcclusion() const;                   // slot 6, 0x008733B0
    virtual bool IsAvoidLandscape() const;                       // slot 9, 0x008733C0
    virtual bool IsUseRightStickLookAround() const;              // slot 4, 0x00871EA0
    virtual float GetDefaultFOV() const;                         // slot 18, 0x00872480
    virtual float GetDefaultRollAngle() const;                   // slot 19, 0x00871E80
    virtual float GetDefaultObservedPositionZOffset() const;     // slot 20, 0x00871E90
private:
    CIntelligentPointer<const CThing> PTargetedThing;            // +0xa4
    float BaseOffsetXY, BaseHeightOffset, Theta;                 // +0xac
    float DeltaBaseOffsetXY, DeltaBaseHeightOffset, DeltaTheta;  // +0xb8
    float TargetBaseOffsetXY, TargetBaseHeightOffset, StringLengthXY, CageRadius;   // +0xc4
    C3DVector XAxis, YAxis;                                      // +0xd4
    long FramesForTransition;                                    // +0xec
}};
''',0xf0,'#include "engine/CIntelligentPointer.h"\n#include "engine/NCameraModes_CBaseInit.h"\nclass CThing;\n')
M['CFirstPerson']=('CBase',f'''class CFirstPerson : public CBase {{
public:
    virtual EMode GetModeType() const;                           // slot 2, 0x00873AC0
    CFirstPerson({CT}) : CBase(cam_man, cam_mode_def) {{}}
{init('CFirstPerson','0x008738F0')}    virtual void OnInit();                                       // slot 21, 0x008735D0
    virtual void Update();                                       // slot 1, 0x00873690
    virtual void OnDie();                                        // slot 22, 0x008735B0
    virtual bool IsRaiseUpOnHeroNearby() const;                  // slot 7, 0x00873AD0
private:
    float OffsetHeight;                                          // +0xa4
    float CylinderRadius;                                        // +0xa8
    C3DVector Base;                                              // +0xac
    C3DVector PrincipleAxis;                                     // +0xb8
    float Theta;                                                 // +0xc4
    float Phi;                                                   // +0xc8
    C2DVector RSVector;                                          // +0xcc
}};
''',0xd4,'#include "engine/NCameraModes_CBaseInit.h"\n')
M['CMoveOnCylinder']=('CBase',f'''class CMoveOnCylinder : public CBase {{
public:
    CMoveOnCylinder({CT}) : CBase(cam_man, cam_mode_def) {{}}
    virtual EMode GetModeType() const;                           // slot 2, 0x00637800
    virtual void OnInit();                                       // slot 21, 0x0085C7D0
    virtual void Update();                                       // slot 1, 0x0085C470
    virtual void OnDie();                                        // slot 22, 0x0085C450
    virtual bool IsRaiseUpOnHeroNearby() const;                  // slot 7, 0x00637810
    virtual bool IsStretchAroundHero() const;                    // slot 8, 0x00637820
private:
    C3DVector AxisX, AxisY, AxisZ;                               // +0xa4
    float Theta;                                                 // +0xc8
    float HeightParam;                                           // +0xcc
}};
''',0xd0,'')
M['CPCMouseLook']=('CBase',f'''class CPCMouseLook : public CBase {{
public:
    CPCMouseLook({CT});   // 0x00874E00
    virtual EMode GetModeType() const;                           // slot 2, 0x00874E50
    virtual bool IsShortenOnOcclusion() const;                   // slot 6, 0x00874E60
    virtual void OnInit();                                       // slot 21, 0x00874790
    virtual void Update();                                       // slot 1, 0x00873E10
    virtual void OnDie();                                        // slot 22, 0x00873BB0
    virtual void Recentre();                                     // slot 16, 0x00873BC0
    virtual void OnCameraInsideObservedThing();                  // slot 3, 0x00873DB0
private:
    class CRandomPacketOfVariablesDefiningTheCameraState {{
    public:
        float AngleXY;
        float AngleUpDown;
        float DollyLength;
        float DeltaAngleXY;
        long RecentreTimer;
        C3DVector ViewPosOffset;
    }};
    std::list<C2DVector> MouseInputs;                            // +0xa4
    C3DVector AxisX, AxisY, AxisZ;                               // +0xa8
    CRandomPacketOfVariablesDefiningTheCameraState StateCurrent; // +0xcc
    CRandomPacketOfVariablesDefiningTheCameraState StateLast;    // +0xec
}};
''',0x10c,'')
M['CProjectileWeapon']=('CBase',f'''class CProjectileWeapon : public CBase {{
public:
    virtual EMode GetModeType() const;                           // slot 2, 0x0087B5F0
    virtual void Update();                                       // slot 1, 0x00879900
    virtual void OnInit();                                       // slot 21, 0x00878F50
    virtual void OnDie();                                        // slot 22, 0x00878B40
    virtual bool IsFinished() const;                             // slot 13, 0x0087B600
    virtual bool IsRaiseUpOnHeroNearby() const;                  // slot 7, 0x0087B610
    virtual bool IsShortenOnOcclusion() const;                   // slot 6, 0x0087B620
    virtual float GetDefaultFOV() const;                         // slot 18, 0x0087B630
    CProjectileWeapon({CT}, float max_zoom_in_fov, float min_zoom_in_fov);   // 0x00879620
private:
    long ShotFiredTimer;                                         // +0xa4
    bool Finished;                                               // +0xa8
    C3DVector XAxis, YAxis, ZAxis;                               // +0xa9 (C3DVector is byte-packed)
    float Phi, HeightParam, DeltaPhi, DeltaHeightParam;          // +0xd0
    float LockDeltaPhi, LockDeltaHeightParam, DeltaLockDeltaPhi, DeltaLockDeltaHeightParam;   // +0xe0
    std::vector<C3DVector> Attractors;                           // +0xf0
    const float MaxZoomInFOV, MinZoomInFOV;                      // +0xfc
    float ZoomInFOV;                                             // +0x104
}};
''',0x108,'')
M['CScriptedControl']=('CBase',f'''class CScriptedControl : public CBase {{
public:
    virtual EMode GetModeType() const;                           // slot 2, 0x0069E040
    CScriptedControl({CT}, CCountedPointer<CScriptModuleBase>& pbase)
        : CBase(cam_man, cam_mode_def), PScriptModule(pbase), ObservedThingMeshHeightOnInit(1.0f) {{}}   // 0x0069DFE0; in the class: FableWin.pdb has it in game_camera_manager.obj, not in the class's own file
    virtual void Update();                                       // slot 1, 0x0087BBC0
    virtual void OnInit();                                       // slot 21, 0x0087BA90
    virtual void OnDie();                                        // slot 22, 0x0087BBF0
    virtual bool IsShortenOnOcclusion() const;                   // slot 6, 0x0087BBD0
    virtual bool IsRaiseUpOnHeroNearby() const;                  // slot 7, 0x0069E050
    virtual bool IsStretchAroundHero() const;                    // slot 8, 0x0087BBE0
    virtual float GetDefaultFOV() const;                         // slot 18, 0x0087BA30
    virtual float GetDefaultRollAngle() const;                   // slot 19, 0x0087BA60
    virtual float GetObservedThingCurrentMeshHeight() const;     // slot 15, 0x0069E060
private:
    CCountedPointer<CScriptModuleBase> PScriptModule;            // +0xa4
    float ObservedThingMeshHeightOnInit;                         // +0xac
    CCamera InitCamera;                                          // +0xb0
}};
''',0xe8,'#include "engine/CCamera.h"\nnamespace NCameraModes { class CScriptModuleBase; }\n')
M['CSimplePointBase']=('CBase',f'''class CSimplePointBase : public CBase {{
public:
#ifdef FABLE_RETAIL_NCAMERAMODES_CSIMPLEPOINTBASE_CTOR_INLINE
    CSimplePointBase({CT}, const C3DVector& start_pos, const C3DVector& look_at,
                     bool allow_look_around)
        : CBase(cam_man, cam_mode_def), Position(start_pos), LookAtPos(look_at), AllowLookAround(allow_look_around) {{}}   // 0x00873A10
#else
    CSimplePointBase({CT}, const C3DVector& start_pos, const C3DVector& look_at,
                     bool allow_look_around);                    // 0x00873A10
#endif
    virtual void OnInit();                                       // slot 21, 0x008734F0
    virtual void Update();                                       // slot 1, 0x00873530
    virtual void OnDie();                                        // slot 22, 0x00873570
    virtual bool IsUseRightStickLookAround() const;              // slot 4, 0x00873A80
private:
    C3DVector StartPos, Position, LookAtPos;                     // +0xa4
    bool AllowLookAround;                                        // +0xc8
}};
''',0xcc,'')
for n,(b,t,sz,inc) in M.items():
    g='FABLE_ENGINE_NCAMERAMODES_%s_H'%n.upper()
    note=f'''// Opt-in (kit C_CAMTAB_1, 2026-12-25; rows that hold a camera-mode class table): every virtual function in the order of the Ego_r.pdb /
// FableWin.pdb class record, retail members and size. Needs FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER.
'''
    blk=f'''{note}#include "engine/NCameraModes_{b}.h"
{inc}namespace NCameraModes {{
{t}}}
FABLE_STATIC_ASSERT(sizeof(NCameraModes::{n}) == {hex(sz)});
'''
    p=H+f'NCameraModes_{n}.h'
    if os.path.exists(p):
        s=open(p,encoding='latin-1',newline='').read(); nl='\r\n' if '\r\n' in s else '\n'; s=s.replace('\r\n','\n')
        s=f'#ifdef {SW}\n#ifndef {g}\n#define {g}\n{blk}#endif\n#else\n'+s.rstrip('\n')+f'\n#endif // {SW}\n'; s=s.replace('\n',nl)
    else: s=f'#ifndef {g}\n#define {g}\n'+blk.replace('// Opt-in (kit C_CAMTAB_1, 2026-12-25; rows that hold a camera-mode class table): every','// Retail camera-mode class (kit C_CAMTAB_1, 2026-12-25): every')+'#endif\n'
    open(O+f'NCameraModes_{n}.h','w',encoding='latin-1',newline='').write(s)
print(' '.join(M))
