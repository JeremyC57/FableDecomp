#ifndef FABLE_CDEFINDEX_H
#define FABLE_CDEFINDEX_H
class CDefIndex {
public:
#ifdef FABLE_RETAIL_CDEFINDEX_INLINE_DEFAULT_CTOR
 // Opt-in (CX1 kit GFSER_1, row 0x004E89C5 GFSerialiseVectorBinaryOut<CDefIndex>): the default constructor is inline in retail (FableWin.pdb
 // names ??0CDefIndex@@QAE@XZ 0x01934EFF; Ego_r.pdb has no out-of-line copy) and stores 0: the default element of
 // GFSerialiseVectorBinaryIn<CDefIndex> 0x004E89F7 is `mov [ebp-8],esi` with esi = 0. The CPersistTraits<CDefIndex> local of 0x004E89C5 leaves no code.
 CDefIndex():Val(0) { }
#else
 CDefIndex();
#endif
 CDefIndex(long val):Val(val) { }
 operator long() const {return Val;}
private:
 long Val;
};
FABLE_STATIC_ASSERT(sizeof(CDefIndex)==4);
#endif
