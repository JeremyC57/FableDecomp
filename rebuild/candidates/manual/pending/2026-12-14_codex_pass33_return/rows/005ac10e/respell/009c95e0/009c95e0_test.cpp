#define FABLE_TEST_LINK_SUBJECT
#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <cstring>
#include <cwchar>
template<class T> static T& offset(void* p,unsigned n){return *reinterpret_cast<T*>(static_cast<char*>(p)+n);}
struct Narrow {const char* text;unsigned length,capacity,refs;char store[128];};
struct Wide {wchar_t* text;wchar_t* end;wchar_t* limit;unsigned refs;wchar_t store[140];};
static Narrow narrowPool[512];static Wide widePool[768];static unsigned narrows,wides;
static Narrow* narrow(const char* s){unsigned i=0;for(;i<narrows;++i)if(!strcmp(s,narrowPool[i].text))return narrowPool+i;assert(narrows<512&&strlen(s)<128);Narrow* n=narrowPool+narrows++;strcpy(n->store,s);n->text=n->store;n->length=strlen(s);n->capacity=n->length+1;n->refs=1;return n;}
static Wide* wide(const wchar_t* s){for(unsigned i=0;i<wides;++i)if(!wcscmp(s,widePool[i].text))return widePool+i;assert(wides<768&&wcslen(s)<140);Wide* w=widePool+wides++;wcscpy(w->store,s);w->text=w->store;w->end=w->text+wcslen(s);w->limit=w->end+1;w->refs=1;return w;}

class CCharString {
public:
    Narrow* data;
    CCharString(const char* p) : data(p && *p?narrow(p):0) {}
};
class CWideString {
public:
    static CWideString NullString;
    Wide* data;
    CWideString();
    CWideString(const CWideString&);
    ~CWideString();
    const wchar_t* str() const {return data?data->text:L"";}
};
CWideString CWideString::NullString;
namespace NGameText {
class CDataBank {
public:
    const CWideString GetTextBySymbol(const CCharString&)const;
};
}
struct Blob {unsigned words[256];};
static Blob textBank;
extern const unsigned long CRC32TAB[256] = {
  0x0UL, 0x77073096UL, 0xee0e612cUL, 0x990951baUL, 0x76dc419UL, 0x706af48fUL, 0xe963a535UL, 0x9e6495a3UL,
  0xedb8832UL, 0x79dcb8a4UL, 0xe0d5e91eUL, 0x97d2d988UL, 0x9b64c2bUL, 0x7eb17cbdUL, 0xe7b82d07UL, 0x90bf1d91UL,
  0x1db71064UL, 0x6ab020f2UL, 0xf3b97148UL, 0x84be41deUL, 0x1adad47dUL, 0x6ddde4ebUL, 0xf4d4b551UL, 0x83d385c7UL,
  0x136c9856UL, 0x646ba8c0UL, 0xfd62f97aUL, 0x8a65c9ecUL, 0x14015c4fUL, 0x63066cd9UL, 0xfa0f3d63UL, 0x8d080df5UL,
  0x3b6e20c8UL, 0x4c69105eUL, 0xd56041e4UL, 0xa2677172UL, 0x3c03e4d1UL, 0x4b04d447UL, 0xd20d85fdUL, 0xa50ab56bUL,
  0x35b5a8faUL, 0x42b2986cUL, 0xdbbbc9d6UL, 0xacbcf940UL, 0x32d86ce3UL, 0x45df5c75UL, 0xdcd60dcfUL, 0xabd13d59UL,
  0x26d930acUL, 0x51de003aUL, 0xc8d75180UL, 0xbfd06116UL, 0x21b4f4b5UL, 0x56b3c423UL, 0xcfba9599UL, 0xb8bda50fUL,
  0x2802b89eUL, 0x5f058808UL, 0xc60cd9b2UL, 0xb10be924UL, 0x2f6f7c87UL, 0x58684c11UL, 0xc1611dabUL, 0xb6662d3dUL,
  0x76dc4190UL, 0x1db7106UL, 0x98d220bcUL, 0xefd5102aUL, 0x71b18589UL, 0x6b6b51fUL, 0x9fbfe4a5UL, 0xe8b8d433UL,
  0x7807c9a2UL, 0xf00f934UL, 0x9609a88eUL, 0xe10e9818UL, 0x7f6a0dbbUL, 0x86d3d2dUL, 0x91646c97UL, 0xe6635c01UL,
  0x6b6b51f4UL, 0x1c6c6162UL, 0x856530d8UL, 0xf262004eUL, 0x6c0695edUL, 0x1b01a57bUL, 0x8208f4c1UL, 0xf50fc457UL,
  0x65b0d9c6UL, 0x12b7e950UL, 0x8bbeb8eaUL, 0xfcb9887cUL, 0x62dd1ddfUL, 0x15da2d49UL, 0x8cd37cf3UL, 0xfbd44c65UL,
  0x4db26158UL, 0x3ab551ceUL, 0xa3bc0074UL, 0xd4bb30e2UL, 0x4adfa541UL, 0x3dd895d7UL, 0xa4d1c46dUL, 0xd3d6f4fbUL,
  0x4369e96aUL, 0x346ed9fcUL, 0xad678846UL, 0xda60b8d0UL, 0x44042d73UL, 0x33031de5UL, 0xaa0a4c5fUL, 0xdd0d7cc9UL,
  0x5005713cUL, 0x270241aaUL, 0xbe0b1010UL, 0xc90c2086UL, 0x5768b525UL, 0x206f85b3UL, 0xb966d409UL, 0xce61e49fUL,
  0x5edef90eUL, 0x29d9c998UL, 0xb0d09822UL, 0xc7d7a8b4UL, 0x59b33d17UL, 0x2eb40d81UL, 0xb7bd5c3bUL, 0xc0ba6cadUL,
  0xedb88320UL, 0x9abfb3b6UL, 0x3b6e20cUL, 0x74b1d29aUL, 0xead54739UL, 0x9dd277afUL, 0x4db2615UL, 0x73dc1683UL,
  0xe3630b12UL, 0x94643b84UL, 0xd6d6a3eUL, 0x7a6a5aa8UL, 0xe40ecf0bUL, 0x9309ff9dUL, 0xa00ae27UL, 0x7d079eb1UL,
  0xf00f9344UL, 0x8708a3d2UL, 0x1e01f268UL, 0x6906c2feUL, 0xf762575dUL, 0x806567cbUL, 0x196c3671UL, 0x6e6b06e7UL,
  0xfed41b76UL, 0x89d32be0UL, 0x10da7a5aUL, 0x67dd4accUL, 0xf9b9df6fUL, 0x8ebeeff9UL, 0x17b7be43UL, 0x60b08ed5UL,
  0xd6d6a3e8UL, 0xa1d1937eUL, 0x38d8c2c4UL, 0x4fdff252UL, 0xd1bb67f1UL, 0xa6bc5767UL, 0x3fb506ddUL, 0x48b2364bUL,
  0xd80d2bdaUL, 0xaf0a1b4cUL, 0x36034af6UL, 0x41047a60UL, 0xdf60efc3UL, 0xa867df55UL, 0x316e8eefUL, 0x4669be79UL,
  0xcb61b38cUL, 0xbc66831aUL, 0x256fd2a0UL, 0x5268e236UL, 0xcc0c7795UL, 0xbb0b4703UL, 0x220216b9UL, 0x5505262fUL,
  0xc5ba3bbeUL, 0xb2bd0b28UL, 0x2bb45a92UL, 0x5cb36a04UL, 0xc2d7ffa7UL, 0xb5d0cf31UL, 0x2cd99e8bUL, 0x5bdeae1dUL,
  0x9b64c2b0UL, 0xec63f226UL, 0x756aa39cUL, 0x26d930aUL, 0x9c0906a9UL, 0xeb0e363fUL, 0x72076785UL, 0x5005713UL,
  0x95bf4a82UL, 0xe2b87a14UL, 0x7bb12baeUL, 0xcb61b38UL, 0x92d28e9bUL, 0xe5d5be0dUL, 0x7cdcefb7UL, 0xbdbdf21UL,
  0x86d3d2d4UL, 0xf1d4e242UL, 0x68ddb3f8UL, 0x1fda836eUL, 0x81be16cdUL, 0xf6b9265bUL, 0x6fb077e1UL, 0x18b74777UL,
  0x88085ae6UL, 0xff0f6a70UL, 0x66063bcaUL, 0x11010b5cUL, 0x8f659effUL, 0xf862ae69UL, 0x616bffd3UL, 0x166ccf45UL,
  0xa00ae278UL, 0xd70dd2eeUL, 0x4e048354UL, 0x3903b3c2UL, 0xa7672661UL, 0xd06016f7UL, 0x4969474dUL, 0x3e6e77dbUL,
  0xaed16a4aUL, 0xd9d65adcUL, 0x40df0b66UL, 0x37d83bf0UL, 0xa9bcae53UL, 0xdebb9ec5UL, 0x47b2cf7fUL, 0x30b5ffe9UL,
  0xbdbdf21cUL, 0xcabac28aUL, 0x53b39330UL, 0x24b4a3a6UL, 0xbad03605UL, 0xcdd70693UL, 0x54de5729UL, 0x23d967bfUL,
  0xb3667a2eUL, 0xc4614ab8UL, 0x5d681b02UL, 0x2a6f2b94UL, 0xb40bbe37UL, 0xc30c8ea1UL, 0x5a05df1bUL, 0x2d02ef8dUL,
};
class CPackedUIntArray {static unsigned long BitMasks[33]; public:static void setup(){
    for(unsigned i=1;i<=32;++i)BitMasks[i]=2*BitMasks[i-1]+1;
}};
unsigned long CPackedUIntArray::BitMasks[33];
class CBankFileAsyncData { public:bool IsFinished() const; };
class CBankFileAsync {
    void RestartAbortedReads();
public:
    void ProcessDisposalList();
    static void bind(){assert(&CBankFileAsync::RestartAbortedReads && &CBankFileAsync::ProcessDisposalList);}
};
static unsigned pendingChecks,completedChecks;
inline void CBankFileAsync::ProcessDisposalList(){assert((void*)this==&textBank);++pendingChecks;}
inline void CBankFileAsync::RestartAbortedReads(){assert((void*)this==&textBank && pendingChecks==completedChecks+1);++completedChecks;}
inline bool CBankFileAsyncData::IsFinished()const {abort();return false;}
class CResourceList {public: bool MakeFreeSpace(unsigned long);};
namespace NGameText {
class CDataBankTextEntry {
    void BeginLoading(unsigned long,CDataBank&) const;
    void BuildText() const;
public:
    static void bind(){assert(&CDataBankTextEntry::BeginLoading && &CDataBankTextEntry::BuildText);}
};
inline void CDataBankTextEntry::BeginLoading(unsigned long,CDataBank&)const {abort();}
inline void CDataBankTextEntry::BuildText()const {abort();}
}
struct BankEntry {unsigned start,length;unsigned char type,valid;};
struct SymbolIndex {unsigned long hash,index;};
static SymbolIndex textSymbols[9];static BankEntry records[34];
static Blob localized[9], *held[34], **entries[34];
static unsigned long packedTypes[2]={256,0};
static void initTextBank() {
    CPackedUIntArray::setup();
    CBankFileAsync::bind();NGameText::CDataBankTextEntry::bind();
    assert(&CResourceList::MakeFreeSpace && &CBankFileAsyncData::IsFinished);
    const char* categories[]={"XSTRING","TRADE","BUY","SELL","WANTED","CLOTHING","WEAPONS","ITEMS","NON_TEXT"};
    for(unsigned n=0;n<9;++n){
       char symbol[80];sprintf(symbol,"TEXT_GUI_MENU_%s",categories[n]);
       unsigned long code=0;
       for(const char* p=symbol;*p;++p){code^=unsigned(*p);for(unsigned i=0;i<8;++i)code=(code>>1)^((code&1)?0xedb88320UL:0UL);}
       unsigned slot=n;while(slot && textSymbols[slot-1].hash>code){textSymbols[slot]=textSymbols[slot-1];--slot;}
       textSymbols[slot].hash=code;textSymbols[slot].index=n+1;
       wchar_t text[80];swprintf(text,L"%S",symbol);
       localized[n].words[1]=1;offset<Wide*>(&localized[n],0x28)=wide(n?text:L"_x");
       held[n+1]=localized+n;entries[n+1]=held+n+1;records[n+1].valid=1;
    }
    records[9].type=1;
    offset<SymbolIndex*>(&textBank,0xd0)=textSymbols;
    offset<SymbolIndex*>(&textBank,0xd4)=offset<SymbolIndex*>(&textBank,0xd8)=textSymbols+9;
    offset<BankEntry*>(&textBank,0x20)=records;
    offset<BankEntry*>(&textBank,0x24)=offset<BankEntry*>(&textBank,0x28)=records+34;
    offset<Blob***>(&textBank,0x1e0)=entries;
    offset<Blob***>(&textBank,0x1e4)=offset<Blob***>(&textBank,0x1e8)=entries+34;
    offset<unsigned long*>(&textBank,0x58)=packedTypes;
    offset<unsigned char>(&textBank,0x60)=1;
    NGameText::CDataBank& bank=*(NGameText::CDataBank*)&textBank;
    for (unsigned i=0;i<2;++i) {
       offset<unsigned long>(&textBank,0x5c)=i?33:0;
       assert(!wcscmp(bank.GetTextBySymbol("TEXT_GUI_MENU_XSTRING").str(),L"_x"));
       assert(!wcscmp(bank.GetTextBySymbol("TEXT_GUI_MENU_TRADE").str(),L"TEXT_GUI_MENU_TRADE"));
       assert(!*bank.GetTextBySymbol("MISSING").str() && !*bank.GetTextBySymbol("TEXT_GUI_MENU_NON_TEXT").str());
    }
}

inline bool CResourceList::MakeFreeSpace(unsigned long){abort();return false;}
int main() {
    initTextBank();
    const char* keys[]={"XSTRING","TRADE","BUY","SELL","WANTED","CLOTHING","WEAPONS","ITEMS","NON_TEXT","UNKNOWN",""};
    NGameText::CDataBank& bank=*(NGameText::CDataBank*)&textBank;
    for(unsigned i=0;i<8192;++i) {
        unsigned n=i%11;
        char symbol[80];sprintf(symbol,"TEXT_GUI_MENU_%s",keys[n]);
        bool missing=(i/11)%5==0;
        if(n<8)entries[n+1]=missing?0:&held[n+1];
        offset<unsigned long>(&textBank,0x5c)=(i/55)%2?33:0;
        unsigned before=pendingChecks;
        bool present=n<8 && !missing;
        {
            CWideString found=bank.GetTextBySymbol(n==10?"":symbol);
            Wide* want=present?offset<Wide*>(&localized[n],0x28):0;
            if(want) assert(found.data==want && !wcscmp(found.str(),want->text) && want->refs==2);
            else assert(!*found.str());
        }
        assert(pendingChecks==completedChecks && pendingChecks==before+unsigned(present));
        if(n<8) {
            assert(localized[n].words[1]==1 && offset<Wide*>(&localized[n],0x28)->refs==1);
            entries[n+1]=&held[n+1];
        }
    }
    puts("009c95e0_TEST PASS 8192 packed and plain lookups, missing records, null strings and reference counts");
}
