#include <math.h>
#include <stdio.h>
#include <string>
#include <vector>

class C3DVector { public:
    float X,Y,Z;
    C3DVector(float x=0,float y=0,float z=0):X(x),Y(y),Z(z) {}
};

class CCharString : public std::string { public:
    CCharString(const char* text=""):std::string(text) {}
    std::string ToWideString() const { return *this; }
};
class CRGBColour { public:
    int R,G,B,A;
    CRGBColour(int r,int g,int b,int a):R(r),G(g),B(b),A(a) {}
};
struct FontInfo { float LineHeight; float GetFontHeight() const { return LineHeight; } };
struct Subsystem {
    FontInfo* DebugFont;
    FontInfo* Font;
    const FontInfo& PeekMainFont() const { return *Font; }
    const FontInfo& PeekDebugFont() const { return *DebugFont; }
};
Subsystem* GetGameSubsystem()
{
    static FontInfo font={5.0f};
    static Subsystem subsystem={&font,&font};
    return &subsystem;
}
enum { ENGINE_INTERPOLATION_SET_0 };
class CEnginePrimitiveText { public:
    unsigned Id;
    C3DVector Position;
    std::string Text;
    bool Valid;
    CEnginePrimitiveText(unsigned id,const C3DVector& pos,float size,const std::string& text,const FontInfo&,
        const CRGBColour& colour,bool option,int layer)
        :Id(id),Position(pos),Text(text),Valid(size==1&&colour.R==0&&colour.G==255&&colour.B==0&&colour.A==255&&!option&&!layer) {}
};
struct Renderer {
    std::vector<CEnginePrimitiveText> Items;
    void AddPrimitive(const CEnginePrimitiveText& text) { Items.push_back(text); }
};
class CEnginePrimitivePrepareInfo { public: Renderer* Engine; bool Edit2DEngine; };
class CThing { public:
    bool BaseSucceeds;
    unsigned BaseCalls;
    CThing():BaseSucceeds(true),BaseCalls(0) {}
    bool DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&) { ++BaseCalls; return BaseSucceeds; }
};
class CWorld { public:
    C3DVector Position;
    const C3DVector& GetGameLODCentre() const { return Position; }
};
bool GFWorld3DDistanceSmallerThan(const C3DVector& a,const C3DVector& b,float radius)
{
    float x=a.X-b.X,y=a.Y-b.Y,z=a.Z-b.Z;return x*x+y*y+z*z<radius*radius;
}
class CThingDrawInformation { public: CCharString DrawString; bool StringOn; };
class CThingPhysicalDebugInfo { public: bool Moving,OnGround,OnMesh,Collidable,Interactable,Immoveable; };
struct Graphic {
    bool HaveFocal;
    Graphic():HaveFocal(true) {}
    bool GetStaticFocalPosIfLoaded(C3DVector& focal)
    { focal=C3DVector(1,2,3);return HaveFocal; }
    C3DVector GetFocalPos(float fallback) { return C3DVector(4,5,fallback); }
};
class CTCCreatureGenerator { public:
    unsigned Calls;
    CTCCreatureGenerator():Calls(0) {}
    void DrawDebugInfo(const CEnginePrimitivePrepareInfo&) { ++Calls; }
};
unsigned physicsFlags;
bool GDisplayPhysicsDebug=false;
enum { TCI_CREATURE_GENERATOR=0x3d };
class CThingPhysical : public CThing { public:
    bool Drawable,Hidden,DebugName,HasGenerator,NameVisible,HasDebugState;
    unsigned UID;
    Graphic Graphics;
    Graphic* GraphicTC;
    CWorld World;
    C3DVector Position;
    CTCCreatureGenerator Generator;
    CThingPhysical():Drawable(true),Hidden(false),DebugName(true),HasGenerator(true),NameVisible(true),
        HasDebugState(true),UID(71),GraphicTC(&Graphics) {}
    bool DrawIsDrawable() const { return Drawable; }
    bool IsHidden() const { return Hidden; }
    bool DrawIsDisplayingInformation() const { return DebugName; }
    const CWorld& GetWorld() const { return World; }
    const C3DVector& GetPos() const { return Position; }
    Graphic* GetTCGraphicAppearance() { return GraphicTC; }
    unsigned GetUniqueID() const { return UID; }
    const Subsystem& PeekComponent() const { return *GetGameSubsystem(); }
    void DrawGetThingDisplayInformation(CThingDrawInformation* info) { info->DrawString="Creature";info->StringOn=NameVisible; }
    bool GetTC(long id,CTCCreatureGenerator** tc) { *tc=&Generator;return id==TCI_CREATURE_GENERATOR&&HasGenerator; }
    bool DrawGetPhysicsDebugInfo(CThingPhysicalDebugInfo& flags)
    {
        const CThingPhysicalDebugInfo state={!!(physicsFlags&1),!!(physicsFlags&2),!!(physicsFlags&4),!!(physicsFlags&8),!!(physicsFlags&16),!!(physicsFlags&32)};
        flags=state;
        return HasDebugState;
    }
    bool DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo&);
};

bool CThingPhysical::DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo& info)
{
    if (!DrawIsDrawable() || IsHidden() || !CThing::DrawPreparePrimitivesForRendering(info) || info.Edit2DEngine)
        return false;
    CThingPhysicalDebugInfo physics_info;
    CTCCreatureGenerator* pTCCreatureGen;
    if (DrawIsDisplayingInformation() && GFWorld3DDistanceSmallerThan(GetWorld().GetGameLODCentre(), GetPos(), 48.0f)) {
        CThingDrawInformation thing_info;
        C3DVector next_pos;
        if (GetTCGraphicAppearance()->GetStaticFocalPosIfLoaded(next_pos)) {
            DrawGetThingDisplayInformation(&thing_info);
            if (thing_info.StringOn) {
                CCharString str(thing_info.DrawString);
                info.Engine->AddPrimitive(CEnginePrimitiveText(GetUniqueID(), next_pos, 1.0f,
                    str.ToWideString(), PeekComponent().PeekMainFont(), CRGBColour(0, 255, 0, 255), false, ENGINE_INTERPOLATION_SET_0));
                next_pos.Z += PeekComponent().PeekDebugFont().GetFontHeight() * 0.2f;
            }
        }
    }
    if (GetTC(TCI_CREATURE_GENERATOR, &pTCCreatureGen))
        pTCCreatureGen->DrawDebugInfo(info);
    if (GDisplayPhysicsDebug) {
        if (DrawGetPhysicsDebugInfo(physics_info)) {
            C3DVector next_pos = GetTCGraphicAppearance()->GetFocalPos(1.0f);
            next_pos.Z += 1.5f;
            CCharString str;
            str += physics_info.Moving ? "M " : "";
            str += physics_info.OnGround ? "g" : "";
            str += physics_info.OnMesh ? "m" : "";
            str += physics_info.Collidable ? "c" : "";
            str += physics_info.Interactable ? "i" : "";
            str += physics_info.Immoveable ? "r" : "";
            info.Engine->AddPrimitive(CEnginePrimitiveText(GetUniqueID(), next_pos, 1.0f,
                str.ToWideString(), PeekComponent().PeekMainFont(), CRGBColour(0, 255, 0, 255), false, ENGINE_INTERPOLATION_SET_0));
            next_pos.Z += PeekComponent().PeekDebugFont().GetFontHeight() * 0.2f;
        }
    }
    return true;
}

int main()
{
    for(unsigned mask=0;mask<2048;++mask) {
        CThingPhysical thing;
        Renderer renderer;
        CEnginePrimitivePrepareInfo info={&renderer,!!(mask&8)};
        thing.Drawable=!!(mask&1);
        thing.Hidden=!!(mask&2);
        thing.BaseSucceeds=!!(mask&4);
        thing.DebugName=!!(mask&16);
        thing.World.Position.X=(mask&32)?47.0f:48.0f;
        thing.Graphics.HaveFocal=!!(mask&64);
        thing.NameVisible=!!(mask&128);
        thing.HasGenerator=!!(mask&256);
        GDisplayPhysicsDebug=!!(mask&512);
        thing.HasDebugState=!!(mask&1024);
        physicsFlags=(mask>>4)&63;
        const bool active=thing.Drawable && !thing.Hidden && thing.BaseSucceeds && !info.Edit2DEngine;
        const bool name=active && (mask&0xf0)==0xf0;
        const bool physics=active && GDisplayPhysicsDebug && thing.HasDebugState;
        if(thing.DrawPreparePrimitivesForRendering(info)!=active ||
           thing.BaseCalls!=unsigned(thing.Drawable && !thing.Hidden) ||
           thing.Generator.Calls!=unsigned(active && thing.HasGenerator) ||
           renderer.Items.size()!=unsigned(name)+unsigned(physics)) return 1;
        if(name && (renderer.Items[0].Text!="Creature" || renderer.Items[0].Position.Z!=3 || !renderer.Items[0].Valid)) return 2;
        if(physics) {
            const CEnginePrimitiveText& item=renderer.Items[renderer.Items.size()-1];
            const char* tags[]={"M ","g","m","c","i","r"};
            std::string expected;
            for(unsigned i=0;i<6;++i) if(physicsFlags&(1<<i)) expected+=tags[i];
            if(item.Id!=71 || !item.Valid || item.Position.X!=4 || item.Position.Y!=5 || item.Position.Z!=2.5f ||
               item.Text!=expected) return 3;
        }
    }
    puts("006a64d0_TEST PASS");
    return 0;
}