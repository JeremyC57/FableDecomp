// CEmitterKeyIndex::IsKeyEqual(const CEmitterKey* key, CSoundEmitter* item) const -- libpk keyed-list comparator: equality of the probe key and the item's key (at +0x8), through the key's own operator==
// Leaf: ?IsKeyEqual@CEmitterKeyIndex@@UBEHPBVCEmitterKey@@PAVCSoundEmitter@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C2C290, 22 bytes (+ int3 padding to 32), thiscall (`this` unused), `ret 8`.
// Identity (descriptive): CEmitterKeyIndex::IsKeyEqual(const CEmitterKey* key, CSoundEmitter* item) const; evidence: entry 2 of the comparator group {0x00C2C250 equal, 0x00C2C270 less, 0x00C2C290 key-equal, 0x00C2C2B0 key-less} referenced from .rdata at 0x012B4510 and 0x012B45A0 (two list vtables, each group followed by its own deleting destructor 0x00C2C2D0 / 0x00C2C460); the equal pair calls 0x00C38360, the less pair 0x00C38380; the body passes the key at +0x8
// Label: the manifest's "sub_00c2c290" is a gap-scan placeholder (families J030 / J031: the item-item and key-item comparators of
//   three libpk keyed lists whose key is a member object compared by out-of-line operators).
// Callees: operator==(const CEmitterKey&, const CEmitterKey&) 0x00C38360 (`__fastcall`-shaped: the two key addresses in ecx / edx, a bool in al).
// The emitter at 00c37c90 holds the composite key at +8. Index table 012b4510 compares it through slots 0 to 3.
// Shape: `return *key == item->Key;` -- the key at +0x8 of the item, the bool result widened to the int return (`movzx eax,al`).
class CEmitterKey {                       // descriptive: 8-byte key; 0x00C38360 / 0x00C38380 compare +0x04 then +0x00 (unsigned)
public:
    unsigned long Data[2];                  // +0x00, +0x04 (compared high word first)
};
bool __fastcall operator==(const CEmitterKey& a, const CEmitterKey& b);   // 0x00C38360
bool __fastcall operator<(const CEmitterKey& a, const CEmitterKey& b);    // 0x00C38380

class CSoundEmitter {
public:
    unsigned char _pad00[0x8];                // descriptive
    CEmitterKey Key;                       // +0x8
};

class CEmitterKeyIndex {
public:
    virtual int IsEqual(CSoundEmitter* a, CSoundEmitter* b) const;                       // 0x00C2C250
    virtual int IsLess(CSoundEmitter* a, CSoundEmitter* b) const;                        // 0x00C2C270
    virtual int IsKeyEqual(const CEmitterKey* key, CSoundEmitter* item) const;      // 0x00C2C290
    virtual int IsKeyLess(const CEmitterKey* key, CSoundEmitter* item) const;       // 0x00C2C2B0
};

int CEmitterKeyIndex::IsKeyEqual(const CEmitterKey* key, CSoundEmitter* item) const
{
    return *key == item->Key;
}