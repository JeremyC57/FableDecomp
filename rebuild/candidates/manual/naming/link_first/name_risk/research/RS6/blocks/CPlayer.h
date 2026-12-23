// engine/CPlayer.h: goes in at the end of the class body; nothing changes for a file that does not define the macro
// class CPlayer
#ifdef FABLE_RETAIL_CPLAYER_GETFREECAMERA_DECL
public:
    CCamera GetFreeCamera(float) const;
#endif
// class CPlayer
#ifdef FABLE_RETAIL_CPLAYER_HASMODE_DECL
public:
    bool HasMode(EPlayerMode) const;
#endif
// class CPlayer
#ifdef FABLE_RETAIL_CPLAYER_INITCHARACTERAS_DECL
public:
    void InitCharacterAs(CCharString const&);
#endif
// class CPlayer
#ifdef FABLE_RETAIL_CPLAYER_INITPLAYERGUI_DECL
private:
    void InitPlayerGui();
#endif
// class CPlayer
#ifdef FABLE_RETAIL_CPLAYER_SETCONTROLLEDCREATURE_DECL
public:
    void SetControlledCreature(CThingPlayerCreature*);
#endif
// class CPlayer
#ifdef FABLE_RETAIL_CPLAYER_SETPLAYERCHARACTER_DECL
public:
    void SetPlayerCharacter(CThingPlayerCreature*);
#endif
// class CPlayer
#ifdef FABLE_RETAIL_CPLAYER_UNINITCHARACTER_DECL
public:
    void UninitCharacter();
#endif
