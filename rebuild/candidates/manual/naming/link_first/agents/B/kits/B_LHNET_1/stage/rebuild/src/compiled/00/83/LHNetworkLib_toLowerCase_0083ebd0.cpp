// LHNetworkLib::toLowerCase(const std::string& text) -- return a lower-case copy of the text: an empty STLport string grows one tolower()'d character at a time (push_back), then is copied out as the result
// Leaf: ?toLowerCase@LHNetworkLib@@YI?AV?$basic_string@DV?$char_traits@D@std@@V?$allocator@D@2@@std@@ABV23@@Z
// Flags: /GS
// Retail: Fable.exe (TLC, VC7.1) @ 0x0083EBD0, 281 bytes, static __fastcall (hidden result slot in ecx, text in edx), plain
//   `ret`; the length-error exit is a tail `jmp 0x00565A30` after the epilogue.
// Identity (proven): Ego_r.pdb ?toLowerCase@LHNetworkLib@@YI?AV?$basic_string@...@std@@ABV23@@Z (0x0084E430) and FableWin.pdb
//   (0x029E5C30) are followed by toUpperCase and StartsWith in both PDBs; retail 0x0083EBD0 (tolower 0x00BFED10) is followed by
//   its byte twin 0x0083ECF0 (toupper 0x00BFED16) and by 0x0083EE10, which calls 0x0083EBD0 twice and is the landed StartsWith.
// Label: the catalog's "CString_ToLower" is descriptive and wrong (STLport std::string in the LHNetworkLib namespace).
// Callees: malloc 0x00BFEA0E (the 8-byte default block, then the result block), tolower 0x00BFED10, basic_string<char>::
//   reserve 0x00777DB0, memmove 0x00BFEAE6, free 0x00BFEA14, _String_base::_M_throw_length_error 0x00565A30.
// Layout: STLport 4.6 _String_base<char> {_M_start, _M_finish, _M_end_of_storage} (12 bytes).
// TU: /Gr (the LHNetworkLib TU: free functions are __fastcall without a keyword, as the landed StartsWith 0x0083EE10).
// Shape: `std::string result; int length = text.size(); for (int i = 0; i < length; ++i) result +=
//   (char)tolower(text[i]); return result;` (no NRVO: the return copy-constructs from the local, then frees it), with
//   the real STLport 4.6 default constructor (allocate(8) in the body) and out-of-line bodies in the TU of reserve and
//   _M_throw_length_error: with only declarations the local's address escapes and VC7.1 keeps it in memory (dead zero
//   stores, 0x18 frame, 313v281); with the bodies it keeps start/finish in edi/esi and syncs them around reserve.
// B_LHNET_1 (2026-12-23): one file for sixteen functions of LHHttp.obj (Ego_r.pdb, FableWin.pdb), in retail's address order: ~LHHttpDocumentParts (0x0083EA10), toLowerCase (0x0083EBD0),
//   toUpperCase (0x0083ECF0), StartsWith (0x0083EE10), ParseLocationData (0x0083F420), LHHttpHeaders::GetHeader (0x0083F650), SendRawData (0x0083F8B0), ResetRequest (0x0083F980),
//   LHHttpHeaders::Reset (0x0083FBC0), AddHeader (0x0083FC00), GetHeaderString (0x0083FCE0), LHHttp2::Reset (0x0083FF80), PrepareRequest (0x008400B0), SendRequestAsync (0x008405F0), ReceiveHeaderAsync (0x00840740) and
//   LHHttp2::GetHeader (0x00840B60); the rows of the other fifteen include it. The callers match only when the compiler sees the called bodies. The file is /GS: PrepareRequest and ReceiveHeaderAsync check a security cookie.
#define FABLE_RETAIL_LHHTTP2
#define FABLE_RETAIL_LHHTTP2_UNIT
#define FABLE_RETAIL_LHHTTP2_SENDREQUEST
#define FABLE_RETAIL_LSOCKET_SEND_PASS23
#define FABLE_RETAIL_LSOCKET_LADDRESS_CTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_STRING_RESERVE_RETAIL
#define FABLE_RETAIL_LHHTTPHEADERSTATUS_LOCATION
#define FABLE_RETAIL_STLP_STRING_FIND
#define FABLE_RETAIL_PASS22_SCOREBOARD_ORIGINAL_SEARCH
#define FABLE_RETAIL_STLP_STRING_RANGE_ERASE_PASS28
#define FABLE_RETAIL_STLP_STRING_APPEND_RETAIL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_LHHTTP2_GETHEADER
#define FABLE_RETAIL_LHHTTP2_RESET
#define FABLE_RETAIL_LSOCKET_DTOR
#include <new>
void __cdecl operator delete[](void*);
#include "engine/LHHttp2.h"
#include "engine/LHHttpHeaderStatus.h"
#include "engine/LSocket.h"
#include <ctype.h>
#include <stdlib.h>
#include <time.h>
#include "stlport/fable_string_bodies.h"
extern const char* g_DefaultUserAgentHeader;                                             // 0x0138490C

namespace LHNetworkLib {

// 0x0083EA10
LHHttpDocumentParts::~LHHttpDocumentParts()
{
    if (Buffer) {
        delete[] Buffer;
        Buffer = 0;
    }
    BufferLength = 0;
}

// 0x0083EBD0
std::string __fastcall toLowerCase(const std::string& text) {
    std::string result;int length=text.size();
    for(int i=0;i<length;++i) result+=(char)tolower(text[i]);
    return result;
}

// 0x0083ECF0
std::string __fastcall toUpperCase(const std::string& text)
{
    std::string result;
    int length = text.size();
    for (int i = 0; i < length; ++i)
        result += (char)toupper(text[i]);
    return result;
}

// 0x0083EE10
bool __fastcall StartsWith(const std::string& text,const std::string& prefix) {
    return toLowerCase(text).substr(0,prefix.size())==toLowerCase(prefix);
}

// 0x0083F420
void LHHttpHeaderStatus::ParseLocationData()
{
    if (hsURI == "")
        return;
    if (hsLocation == "")
        return;
    hsPort = 80;
    int start = 0;
    if (StartsWith(hsLocation, "http://"))
        start = 7;
    int colon = hsLocation.find(":", start);
    int slash = hsLocation.find("/", start);
    hsHost = hsLocation.substr(start, colon ? colon : slash);
    if (colon > 0)
        hsPort = (unsigned short)atoi(hsLocation.substr(colon + 1, slash).c_str());
    hsURI = hsLocation.substr(slash + 1);
}

// 0x0083F650
std::string LHHttpHeaders::GetHeader(const std::string& name) {
    std::vector<std::string>::iterator it=HdrDocumentHeader.begin();
    if(it!=HdrDocumentHeader.end()) {
        for(;it!=HdrDocumentHeader.end();++it) {
            std::string line=*it;
            if(StartsWith(line,name)) {
                int colon=line.find(":");
                if(colon>0) return line.substr(line.find_first_not_of(" ",colon+1));
                return line;
            }
        }
    }
    return "";
}

// 0x0083F8B0
LH_RETURN LHHttp2::SendRawData(char* data, unsigned long size, unsigned long* bytesSent, bool wait)
{
    if (!Host)
        return LH_FAIL;
    std::vector<char> buffer;
    buffer.resize(size);
    memcpy(&buffer[0], data, size);
    Host->Send(buffer, LAddress(), LAddress());
    *bytesSent = Host->NrLastDataSent;
    return LH_OK;
}

// 0x0083F980
void LHHttp2::ResetRequest()
{
    PreparedRequest = "";
    RequestBytesSent = 0;
    RequestLength = 0;
    DocumentEstimatedLength = 0;
    DocumentLength = 0;
}

// 0x0083FBC0
void LHHttpHeaders::Reset()
{
    HeaderString = "";
    HdrDocumentHeader.clear();
}

// 0x0083FC00
void LHHttpHeaders::AddHeader(const std::string& name,const std::string& value) {
    std::string header(name);
    if(name[name.size()-1]!=':') header+=":";
    header+=" ";header+=value;
    HdrDocumentHeader.push_back(header);
}

// 0x0083FCE0
std::string LHHttpHeaders::GetHeaderString()
{
    HeaderString = "";
    if (GetHeader("User-Agent") == "")
        AddHeader(g_DefaultUserAgentHeader);
    for (std::vector<std::string>::iterator it = HdrDocumentHeader.begin(); it != HdrDocumentHeader.end(); ++it) {
        std::string line = *it;
        HeaderString += line + "\r\n";
    }
    return HeaderString;
}

// 0x008400B0
void LHHttp2::Reset()
{
    if (Host) {
        delete Host;
        Host = 0;
    }
    PreparedRequest = "";
    MyHeaders.Reset();
    ReceivedHeaders.Reset();
    ResetDocumentParts();
    RequestBytesSent = 0;
    Hostname = "";
    ActionStartTime = 0;
    CurrDownSize = 0;
    CurrentAction = 0;
    ActionStarted = false;
    CurrentHeaderPos = 0;
    DocumentLength = 0;
    DocumentEstimatedLength = 0;
    memset(CurrentDocumentPart, 0, sizeof(CurrentDocumentPart));
    CurrentDocumentPos = 0;
    InChunkMode = false;
    ProxyHost = "";
    ProxyPort = 0;
}

LH_HTTP_STATUS LHHttp2::PrepareRequest(HTTP_REQUEST_TYPE Method,const std::string& URI,LHHttpHeaders* requestheaders,const std::string& body,unsigned long bodylength)
{
    std::string requesttype;
    std::string reqheaderstring="";
    std::string myheaderstring="";
    PreparedRequest="";
    RequestBytesSent=0;
    switch(Method) {
    case GET: requesttype="GET ";break;
    case PUT: requesttype="PUT ";break;
    case POST: requesttype="POST ";break;
    default: requesttype="GET ";break;
    }
    if(ProxyHost!="") {
        requesttype+="HTTP://"+Hostname;
        if(Port!=80) {
            requesttype+=":";
            char number[20];
            _itoa(Port,number,10);
            requesttype+=number;
        }
        requesttype+="/";
    }
    requesttype+=URI;
    requesttype+=" HTTP/1.1\r\n";
    if(requestheaders) reqheaderstring=requestheaders->GetHeaderString();
    MyHeaders.AddHeader("Host",Hostname);
    MyHeaders.AddHeader("Connection: close");
    if(body!="") {
        std::string content_length_str="Content-Length: ";
        char number[20];
        _itoa(bodylength,number,10);
        content_length_str+=number;
        MyHeaders.AddHeader(content_length_str);
    }
    myheaderstring=MyHeaders.GetHeaderString();
    PreparedRequest=requesttype;
    if(reqheaderstring!="") PreparedRequest+=reqheaderstring;
    PreparedRequest+=myheaderstring;
    PreparedRequest+="\r\n";
    RequestLength=PreparedRequest.size();
    if(body!="") {
        PreparedRequest+=body;
        RequestLength+=body.size();
    }
    MyHeaders.DeleteHeaderString();
    if(requestheaders) requestheaders->DeleteHeaderString();
    return HTTP_STATUS_DOCUMENT_PREPARED;
}

// 0x008405F0
LH_HTTP_STATUS LHHttp2::SendRequestAsync()
{
    if (PreparedRequest == "")
        return HTTP_STATUS_NO_REQUEST_PREPARED;
    if (RequestBytesSent >= RequestLength) {
        ResetRequest();
        ReceivedHeaders.Reset();
        ActionStarted = false;
        CurrentAction = 1;
        return HTTP_STATUS_REQUEST_SENT;
    }
    unsigned long size = RequestLength - RequestBytesSent;
    if (size >= 1024)
        size = 1024;
    unsigned long bytesSent = 0;
    if (SendRawData(&PreparedRequest[RequestBytesSent], size, &bytesSent, true) == LH_ERROR) {
        ResetRequest();
        memset(CurrentHeaderPart, 0, sizeof(CurrentHeaderPart));
        CurrentHeaderPos = 0;
        return HTTP_STATUS_SENDING_ERROR;
    }
    if (bytesSent == 0 && ActionStarted) {
        if ((unsigned long)time(0) > ActionStartTime + TimeOutValue) {
            ResetRequest();
            return HTTP_STATUS_TIMEOUT_ERROR;
        }
    } else {
        time((time_t*)&ActionStartTime);
        ActionStarted = true;
    }
    RequestBytesSent += bytesSent;
    return HTTP_STATUS_SENDING_REQUEST;
}

// 0x00840740
LH_HTTP_STATUS LHHttp2::ReceiveHeaderAsync()
{
    unsigned long receivesize=1;
    unsigned short bcounter;
    bool newline=false;
    LH_HTTP_STATUS returnstatus=HTTP_STATUS_RECEIVING_HEADER;
    if(CurrentAction!=1) return HTTP_STATUS_INCORRECT_ACTION;
    if(CurrentHeaderPos==0 && ReceivedHeaders.HdrDocumentHeader.empty() && !ActionStarted) {
        ActionStarted=true;
        time((time_t*)&ActionStartTime);
    }
    if(Host && Host->IsReadable(0)) {
        std::vector<char> tmpbuffer;
        bcounter=0;
        for(;bcounter<1024;++bcounter) {
            if(receivesize==0) break;
            tmpbuffer.resize(receivesize);
            if(!Host->Receive(tmpbuffer)) return HTTP_STATUS_TIMEOUT_ERROR;
            receivesize=Host->NrLastDataReceived;
            memcpy(CurrentHeaderPart+CurrentHeaderPos,&tmpbuffer[0],receivesize);
            if(receivesize!=0) {
                if(CurrentHeaderPart[CurrentHeaderPos]=='\r') newline=true;
                if(CurrentHeaderPart[CurrentHeaderPos]=='\n' && newline) {
                    CurrentHeaderPart[CurrentHeaderPos-1]=0;
                    if(strcmp(CurrentHeaderPart,"")==0) {
                        CurrentAction=2;
                        ActionStarted=false;
                        DocumentEstimatedLength=0;DocumentLength=0;
                        memset(CurrentDocumentPart,0,sizeof CurrentDocumentPart);
                        CurrentDocumentPos=0;InChunkMode=false;
                        if(CurrentDocumentChunk) { delete CurrentDocumentChunk;CurrentDocumentChunk=0; }
                        return HTTP_STATUS_HEADER_RECEIVED;
                    }
                    if(StartsWith(CurrentHeaderPart,"http/1."))
                        ReceivedHeaders.AddHeader("ServerCode",CurrentHeaderPart);
                    else
                        ReceivedHeaders.AddHeader(CurrentHeaderPart);
                    CurrentHeaderPos=0;
                    memset(CurrentHeaderPart,0,sizeof CurrentHeaderPart);
                } else CurrentHeaderPos+=receivesize;
            } else if((unsigned long)time(0)>ActionStartTime+TimeOutValue) {
                ReceivedHeaders.Reset();
                CurrentHeaderPos=0;
                DocumentEstimatedLength=0;
                DocumentLength=0;
                CurrentDocumentPos=0;
                memset(CurrentHeaderPart,0,sizeof CurrentHeaderPart);
                InChunkMode=false;
                returnstatus=HTTP_STATUS_TIMEOUT_ERROR;
            }
        }
        if(bcounter!=0) time((time_t*)&ActionStartTime);
    } else if((unsigned long)time(0)>ActionStartTime+TimeOutValue) {
        ReceivedHeaders.Reset();
        ResetCurrentHeaderPart();
        returnstatus=HTTP_STATUS_TIMEOUT_ERROR;
    }
    return returnstatus;
}

// 0x00840B60
LH_HTTP_STATUS LHHttp2::GetHeader(LHHttpHeaderStatus& status)
{
    if (!ReceivedHeaders.HdrDocumentHeader.empty()) {
        for (std::vector<std::string>::iterator it = ReceivedHeaders.HdrDocumentHeader.begin();
             it != ReceivedHeaders.HdrDocumentHeader.end(); ++it)
            status.hsDocumentHeader.HdrDocumentHeader.push_back(*it);

        std::string serverCode = status.hsDocumentHeader.GetHeader("ServerCode");
        if (serverCode != "") {
            int code = atoi(serverCode.substr(serverCode.find(" ") + 1).c_str());
            status.hsServerCode = (LH_HTTP_SERVER_CODES)code;
        }

        std::string location = status.hsDocumentHeader.GetHeader("Location:");
        if (location != "")
            status.hsLocation = location;

        DocumentEncoding = NORMAL;
        std::string contentLength = status.hsDocumentHeader.GetHeader("Content-Length");
        if (contentLength != "")
            status.hsDocumentSize = atol(contentLength.c_str());
        else
            status.hsDocumentSize = -1;

        std::string transferEncoding = status.hsDocumentHeader.GetHeader("Transfer-Encoding");
        if (transferEncoding != "") {
            if (StartsWith(transferEncoding, "chunked"))
                DocumentEncoding = CHUNKED;
        }
    }
    return HTTP_STATUS_OK;
}

}
