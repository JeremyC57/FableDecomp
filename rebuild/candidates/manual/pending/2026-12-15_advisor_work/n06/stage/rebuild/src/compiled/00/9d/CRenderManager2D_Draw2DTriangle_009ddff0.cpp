// CRenderManager2D::Draw2DTriangle(const C2DVector&, const C2DVector&, const C2DVector&, const CRGBColour&, unsigned long) -- queue a flat-coloured screen-space triangle
// Leaf: ?Draw2DTriangle@CRenderManager2D@@QAE_NABVC2DVector@@00ABVCRGBColour@@K@Z
// Retail 0x009DDFF0, 329 bytes, ret 0x14. Callees: GFVXToAX 0x009E1E10 / GFVYToAY 0x009E1E40 (__fastcall float), the
// screen RHW float 0x0139652C, CRenderManager2D::Add2DTri 0x009DC030 (v0, v1, v2, mode, texture).
// Shape: the three CTVertexRHWColSpecTex1 are an array (separate locals get the reverse frame order) filled field by
// field (Specular left unset as in retail) with the RHW copied last, so the global is re-read for each vertex; the
// ARGB word is packed A,R,G,B from the colour bytes (`movzx eax,R ; mov ah,A`). Blend mode: 1 by default; flag 1 asks
// for alpha only when the colour is not opaque (3), otherwise flag 2 picks 2 (`setne al ; inc eax`). Returns true.
class C2DVector { public: float X, Y; };
class CRGBColour { public:
    unsigned char B, G, R, A;
    unsigned long GetARGB() const { return (((((unsigned long)A << 8) | R) << 8 | G) << 8) | B; }
};
class CTexture;
class CTVertexRHWColSpecTex1 { public:
    float X, Y, Z, RHW;
    unsigned long Diffuse;
    unsigned long Specular;
    float U, V;
};
float __fastcall GFVXToAX(float x);                 // 0x009E1E10
float __fastcall GFVYToAY(float y);                 // 0x009E1E40
extern const float BIGGEST_RHW_VERTEX_VALUE;                          // 0x0139652C (S_LDATA32 const float in both PDBs; the spelling engine/CTVertexRHWColSpecTex1.h declares)

struct CRenderManager2D {
    private: void Add2DTri(const CTVertexRHWColSpecTex1& v0, const CTVertexRHWColSpecTex1& v1, const CTVertexRHWColSpecTex1& v2,
                  long mode, CTexture* texture); public:   // 0x009DC030   // naming step 3: ?Add2DTri@CRenderManager2D@@AAEXABVCTVertexRHWColSpecTex1@@00JPAVCTexture@@@Z (PDB access/const)
    bool Draw2DTriangle(const C2DVector& p0, const C2DVector& p1, const C2DVector& p2, const CRGBColour& colour,
                        unsigned long flags);
};

bool CRenderManager2D::Draw2DTriangle(const C2DVector& p0, const C2DVector& p1, const C2DVector& p2,
                                      const CRGBColour& colour, unsigned long flags)
{
    unsigned long argb = colour.GetARGB();
    long mode = 1;
    CTVertexRHWColSpecTex1 v[3];
    v[0].X = GFVXToAX(p0.X);
    v[0].Y = GFVYToAY(p0.Y);
    v[0].Z = 0.0f;
    v[0].Diffuse = argb;
    v[0].U = 0.0f;
    v[0].V = 0.0f;
    v[0].RHW = BIGGEST_RHW_VERTEX_VALUE;
    v[1].X = GFVXToAX(p1.X);
    v[1].Y = GFVYToAY(p1.Y);
    v[1].Z = 0.0f;
    v[1].Diffuse = argb;
    v[1].U = 0.0f;
    v[1].V = 0.0f;
    v[1].RHW = BIGGEST_RHW_VERTEX_VALUE;
    v[2].X = GFVXToAX(p2.X);
    v[2].Y = GFVYToAY(p2.Y);
    v[2].Z = 0.0f;
    v[2].Diffuse = argb;
    v[2].U = 0.0f;
    v[2].V = 0.0f;
    v[2].RHW = BIGGEST_RHW_VERTEX_VALUE;
    if (flags & 1) {
        if (colour.A != 0xff)
            mode = 3;
    } else
        mode = (flags & 2) ? 2 : 1;
    Add2DTri(v[0], v[1], v[2], mode, 0);
    return true;
}