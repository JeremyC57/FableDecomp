// NUISystem::CSprite: class body of headers/NUISystem_CSprite.h (complete header there)
class CSprite : public CChangingStateComponent {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CSprite();
    virtual void Draw(CIEngine &, CEnginePrimitiveHandle *, long, long*, NUISystem::CComponent *);
    virtual C2DVector GetSize() const;
    virtual C2DVector GetDynamicSize() const;
    virtual void Initialise();
    virtual void SetAngle(float angle) { Angle = angle; }
    virtual void SetWidth(unsigned long width) { Width = width; }
    virtual void SetHeight(unsigned long height) { Height = height; }
    virtual void SetGraphicIndex(unsigned long);
    virtual unsigned long GetGraphicIndex() { return GraphicIndex; }
    virtual unsigned long GetWidth() { return (unsigned long)Size.X; }
    virtual unsigned long GetHeight() { return (unsigned long)Size.Y; }

public:
    CSprite(long);
    CSprite(const CSprite&);
    void GetDataFromDef();
    void DrawWithRenderManager();
    unsigned long GetDefaultGraphicIndex();
protected:
    CEnginePrimitiveHandle Handle;                                                 // +0x15c
    float Angle;                                                                   // +0x164
    unsigned long Width;                                                           // +0x168
    unsigned long Height;                                                          // +0x16c
    unsigned char NoRenderNextFrame;                                               // +0x170
    EEngineSprite2DFlag Sprite2DFlag;                                              // +0x174
    unsigned long GraphicIndex;                                                    // +0x178
#ifdef FABLE_RETAIL_CSPRITE_PUBLIC_TEXTURE
    // Retail opt-in (chunk 795, row 0x0055FEC0 CTCHeroOnlineScoreboard::ChooseAClan): that row assigns the clan logo straight into
    // the sprite's texture (inline CCountedPointer::operator= on +0x17C / +0x180, 0x00560350..0x0056039D); no PDB accessor is bound,
    // so the member is reachable here. Access only: no layout change.
public:
#endif
    CCountedPointer<CTexture> PTexture;                                            // +0x17c
};
