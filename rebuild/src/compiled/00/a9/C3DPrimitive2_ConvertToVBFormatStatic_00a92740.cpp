// C3DPrimitive2::ConvertToVBFormatStatic(void*, unsigned long, unsigned long, const CVertexCompressionParams&) -- write the vertices of a static mesh; a compressed format goes through a buffer of plain vertices
// Leaf: ?ConvertToVBFormatStatic@C3DPrimitive2@@QAEXPAXKKABVCVertexCompressionParams@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A92740, 295 bytes.
// Name, access and the reference parameter: Ego_r.pdb and FableWin.pdb. CalculateVertexSize 0x00A910E0 is expanded here, as in Fable.exe.
// Callees: Initialise 0x00A90560, CalculateVertexSize 0x00AB37B0, ConvertToVBFormatRepeatingMesh 0x00A8F770, ConvertToVBFormatStaticBump 0x00A8F1B0,
//   ConvertToVBFormatStaticNonBump 0x00A8EFA0, ConvertStaticVBFormat 0x00A91390.
#define FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW   // __copy_trivial 0x00405BA0 is called by the copy of erase
#include "../src/compiled/00/a9/C3DPrimitive2_CalculateVertexSize_00a910e0.cpp"
extern template void std::vector<unsigned char>::_M_fill_insert(unsigned char*, size_t, const unsigned char&);   // 0x00485F3A, called
// Inline-budget: the one-argument resize is expanded here; its own copy and the one of resize(n, value) are
//   compiled in size mode, as Fable.exe's 0x004861DF (with a frame) and 0x00486189 are; the copy of erase is Fable.exe's 0x00485B18.
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
template<> inline unsigned char* std::vector<unsigned char>::erase(unsigned char* first, unsigned char* last)
{
    _M_finish = (unsigned char*)std::__copy_trivial(last, _M_finish, first);
    return first;
}
template<> inline void std::vector<unsigned char>::resize(size_t n, const unsigned char& value)
{
    if (n < size())
        erase(begin() + n, end());
    else
        _M_fill_insert(end(), n - size(), value);
}
#ifdef _MSC_VER
#pragma optimize("y", off)
#endif
template<> inline void std::vector<unsigned char>::resize(size_t n) { resize(n, (unsigned char)0); }
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
class CTVertexNormTex1;
class CTVertexNormTex1Bump;
class CTVertexMatrixIndexedNormTex1;
void C3DPrimitive2::ConvertToVBFormatStatic(void* dest, unsigned long, unsigned long flags, const CVertexCompressionParams& params)
{
    if (RepeatingMeshReps > 0) {
        ConvertToVBFormatRepeatingMesh((CTVertexMatrixIndexedNormTex1*)dest);
        return;
    }
    unsigned long uncompressed_flags = flags & ~4;
    CArray<unsigned char> buffer;
    void* vertices = dest;
    if (flags != uncompressed_flags) {
        unsigned long size = CalculateVertexSize(uncompressed_flags, false, false);
        unsigned long byte_count = VertexCount * size;
        __int64 checked_count = (__int64)byte_count;
        if (!(checked_count >= 0 && checked_count <= 0x7fffffffLL))
            return;
        buffer.resize(byte_count);
        vertices = buffer.GetAsCArray();
    }
    if (flags & 2)
        ConvertToVBFormatStaticBump((CTVertexNormTex1Bump*)vertices);
    else
        ConvertToVBFormatStaticNonBump((CTVertexNormTex1*)vertices);
    if (flags != uncompressed_flags)
        ConvertStaticVBFormat(vertices, uncompressed_flags, dest, flags, VertexCount, params);
}
