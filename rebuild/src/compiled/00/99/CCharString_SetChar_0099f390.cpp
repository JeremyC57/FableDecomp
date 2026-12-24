// CCharString::SetChar @ 0x0099f390  void(long index, char ch)
// Leaf: ?SetChar@CCharString@@QAEXJD@Z
struct CharStringData { char* buffer; };  // *data == buffer base pointer

class CCharString { public:
    CharStringData* data;  // [this+0] : 0 means empty
    void SetChar(long index, char ch);
protected:
    void MakeOwnCopyOfData();  // 0x0099EAF0
};

void CCharString::SetChar(long index, char ch)
{
    if (data != 0) {
        MakeOwnCopyOfData();
        char* base = data->buffer;           // ecx = *(*this)
        base[index] = ch;                    // [eax+ecx] = dl
    }
}
