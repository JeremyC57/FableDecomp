// Behaviour test for LHNetworkLib::LHHttp2::HelperGetDocument(bool redirected) (0x008411D0): a model of the row body over scripted
// callees. Kills: CurrForwarding reset only when !redirected; each pump stops on exactly its three statuses; a failed send / header
// returns that status; 200 pumps the document; a 3xx (unsigned 300..399) with a non-empty Location closes, resets, reopens on the
// Location host / port and, only when that is LH_OK AND PrepareRequest(GET, uri, 0, "", 0) gives 8, resets the status and recurses
// with true; any other code, an empty Location, a failed Open (PrepareRequest then not called) or a failed prepare returns the header status 5.
#include <stdio.h>
#include <string.h>
#include <string>

enum { NO_REQUEST = -104, TIMED_OUT = -102, RECEIVE_FAILED = -101, SEND_FAILED = -100,
       REQUEST_SENT = 2, HEADER_RECEIVED = 5, DOCUMENT_RECEIVED = 7, REQUEST_PREPARED = 8 };

static const long* g_send; static const long* g_head; static const long* g_doc;     // scripted pump results (per depth)
static long g_code[4]; static const char* g_loc[4]; static long g_open[4]; static long g_prep[4];
static int g_depth, g_calls, g_opens, g_preps, g_closes, g_resets, g_statusResets;
static std::string g_lastHost, g_lastUri, g_lastData; static unsigned short g_lastPort;
static int g_sendI, g_headI, g_docI;

struct Status {
    long hsServerCode; std::string hsLocation;
    std::string GetLocationHost() { return std::string("host:") + hsLocation; }
    std::string GetLocationURI() { return std::string("/uri:") + hsLocation; }
    unsigned short GetLocationPort() { return (unsigned short)(8000 + hsLocation.size()); }
    void Reset() { ++g_statusResets; }
};

struct Http {
    unsigned long CurrForwarding;
    long SendRequestAsync() { return g_send[g_sendI++]; }
    long ReceiveHeaderAsync() { return g_head[g_headI++]; }
    long ReceiveDocumentAsync() { return g_doc[g_docI++]; }
    long GetHeader(Status& s) { s.hsServerCode = g_code[g_depth]; s.hsLocation = g_loc[g_depth] ? g_loc[g_depth] : ""; return 0; }
    long Close() { ++g_closes; return 0; }
    void Reset() { ++g_resets; }
    long Open(const std::string& host, unsigned short port) { ++g_opens; g_lastHost = host; g_lastPort = port; return g_open[g_depth]; }
    long PrepareRequest(int type, const std::string& uri, void* headers, const std::string& data, unsigned long len)
    { ++g_preps; g_lastUri = uri; g_lastData = data; return (type == 0 && headers == 0 && len == 0) ? g_prep[g_depth] : -1; }
    long HelperGetDocument(bool redirected)
    {
        ++g_calls;
        long ret;
        Status status;
        if (!redirected)
            CurrForwarding = 0;
        do {
            ret = SendRequestAsync();
        } while (ret != NO_REQUEST && ret != REQUEST_SENT && ret != SEND_FAILED);
        if (ret == REQUEST_SENT) {
            do {
                ret = ReceiveHeaderAsync();
            } while (ret != HEADER_RECEIVED && ret != RECEIVE_FAILED && ret != TIMED_OUT);
            if (ret == HEADER_RECEIVED) {
                GetHeader(status);
                if (status.hsServerCode == 200) {
                    do {
                        ret = ReceiveDocumentAsync();
                    } while (ret != DOCUMENT_RECEIVED && ret != RECEIVE_FAILED && ret != TIMED_OUT);
                }
                else if ((unsigned long)status.hsServerCode >= 300 && (unsigned long)status.hsServerCode < 400 && status.hsLocation != "") {
                    Close();
                    Reset();
                    if (Open(status.GetLocationHost(), status.GetLocationPort()) == 0
                        && PrepareRequest(0, status.GetLocationURI(), 0, "", 0) == REQUEST_PREPARED) {
                        status.Reset();
                        ++g_depth;
                        ret = HelperGetDocument(true);
                    }
                }
            }
        }
        return ret;
    }
};

static int g_fail;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); ++g_fail; } } while (0)

static long run(Http& h, bool redirected)
{
    g_depth = g_calls = g_opens = g_preps = g_closes = g_resets = g_statusResets = 0; g_sendI = g_headI = g_docI = 0;
    g_lastHost = g_lastUri = g_lastData = ""; g_lastPort = 0;
    return h.HelperGetDocument(redirected);
}

int main()
{
    Http h;
    static const long sendOk[] = { 0, 1, 3, REQUEST_SENT, REQUEST_SENT, REQUEST_SENT };
    static const long headOk[] = { 1, 7, HEADER_RECEIVED, HEADER_RECEIVED };
    static const long docOk[] = { 5, 8, 2, DOCUMENT_RECEIVED };
    // forwarding counter: reset only on the first call
    g_send = sendOk; g_head = headOk; g_doc = docOk; g_code[0] = 200; g_loc[0] = 0;
    h.CurrForwarding = 9; CHECK(run(h, false) == DOCUMENT_RECEIVED); CHECK(h.CurrForwarding == 0); CHECK(g_sendI == 4 && g_headI == 3 && g_docI == 4);
    h.CurrForwarding = 9; CHECK(run(h, true) == DOCUMENT_RECEIVED); CHECK(h.CurrForwarding == 9);
    // send failures stop the send pump and are returned
    static const long sendNo[] = { 0, NO_REQUEST }, sendFail[] = { 1, SEND_FAILED };
    g_send = sendNo; CHECK(run(h, false) == NO_REQUEST); CHECK(g_headI == 0);
    g_send = sendFail; CHECK(run(h, false) == SEND_FAILED); CHECK(g_headI == 0);
    // header failures
    static const long headFail[] = { 2, RECEIVE_FAILED }, headTime[] = { TIMED_OUT };
    g_send = sendOk; g_head = headFail; CHECK(run(h, false) == RECEIVE_FAILED); CHECK(g_docI == 0 && g_closes == 0);
    g_head = headTime; CHECK(run(h, false) == TIMED_OUT);
    // document pump stops on its failures too
    static const long docFail[] = { 0, RECEIVE_FAILED }, docTime[] = { TIMED_OUT };
    g_head = headOk; g_doc = docFail; CHECK(run(h, false) == RECEIVE_FAILED);
    g_doc = docTime; CHECK(run(h, false) == TIMED_OUT);
    // non-redirect codes return the header status
    const long others[] = { 0, 199, 201, 299, 400, 404, 500, -1, -300 };
    for (unsigned i = 0; i < sizeof others / sizeof others[0]; ++i) {
        g_doc = docOk; g_code[0] = others[i]; g_loc[0] = "elsewhere";
        CHECK(run(h, false) == HEADER_RECEIVED); CHECK(g_closes == 0 && g_opens == 0 && g_docI == 0);
    }
    // 3xx with an empty Location: no redirect
    g_code[0] = 302; g_loc[0] = ""; CHECK(run(h, false) == HEADER_RECEIVED); CHECK(g_closes == 0 && g_opens == 0);
    // 3xx redirect, Open fails: closed and reset, PrepareRequest not called
    g_code[0] = 301; g_loc[0] = "abc"; g_open[0] = 3;
    CHECK(run(h, false) == HEADER_RECEIVED); CHECK(g_closes == 1 && g_resets == 1 && g_opens == 1 && g_preps == 0 && g_calls == 1);
    CHECK(g_lastHost == "host:abc" && g_lastPort == 8003);
    // 3xx redirect, prepare fails
    g_open[0] = 0; g_prep[0] = 2;
    CHECK(run(h, false) == HEADER_RECEIVED); CHECK(g_preps == 1 && g_statusResets == 0 && g_calls == 1);
    CHECK(g_lastUri == "/uri:abc" && g_lastData == "");
    // 3xx redirect followed: one recursion with redirected=true, its result returned
    g_code[0] = 300; g_loc[0] = "x"; g_open[0] = 0; g_prep[0] = REQUEST_PREPARED;
    g_code[1] = 200; g_loc[1] = 0;
    h.CurrForwarding = 4;
    CHECK(run(h, false) == DOCUMENT_RECEIVED); CHECK(g_calls == 2 && g_statusResets == 1 && h.CurrForwarding == 0);
    // two hops, the second ending on a 404
    g_code[0] = 399; g_loc[0] = "a"; g_open[0] = 0; g_prep[0] = REQUEST_PREPARED;
    g_code[1] = 307; g_loc[1] = "bb"; g_open[1] = 0; g_prep[1] = REQUEST_PREPARED;
    g_code[2] = 404; g_loc[2] = 0;
    CHECK(run(h, false) == HEADER_RECEIVED); CHECK(g_calls == 3 && g_closes == 2 && g_lastHost == "host:bb" && g_lastPort == 8002);
    if (g_fail) return 1;
    printf("008411d0_TEST PASS\n");
    return 0;
}