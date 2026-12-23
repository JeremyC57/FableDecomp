// CTCCameraPointGeneralCase: class body of headers/CTCCameraPointGeneralCase.h (complete header there)
class CTCCameraPointGeneralCase:public CTCCameraPointShapeActivationBase {
// Functions the rows call on this class, as FableWin.pdb declares them.
public:
    CTCCameraPointGeneralCase(CThing &);
private:
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual ECameraPointType GetCameraPointType() const;
    virtual void OnSerialseLeaf(CPersistContext &);

public:
 static ETCInterfaceType FABLE_FASTCALL StatGetInterfaceType(){return (ETCInterfaceType)63;}
 float GetStringLength()const;
 float GetCageRadius()const;
 float GetHeightOffset()const;
 bool IsAutoGoBehind()const;
 float GetAutoGoBehindTime()const;
private:
 float CameraStringLength,CameraCageRadius,CameraHeightOffset;
 bool AllowRightStickZoom,AllowRightStickRotation,AllowZTarget,AutoGoBehind;
 float AutoGoBehindTime;
};
