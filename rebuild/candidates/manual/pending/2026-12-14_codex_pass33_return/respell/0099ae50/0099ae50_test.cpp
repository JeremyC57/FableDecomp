#define FABLE_TEST_LINK_SUBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWAVELOADER_PASS22_EXCEPTIONS
#include "fable_string.h"
#include "engine/CBBBFileException.h"
#include <stdio.h>
#include <string.h>
static int strings, conversions, copies;
static const char* last;
inline CCharString::CCharString(const char* s,long)
    : PStringData(reinterpret_cast<CCharStringData*>(const_cast<char*>(s))) { ++strings; }
inline CCharString::CCharString(const CCharString& text)
    : PStringData(text.PStringData) { ++strings; ++copies; }
inline CCharString::~CCharString() { --strings; }
inline CCharString::operator const char*() const {
    ++conversions;
    return last=reinterpret_cast<const char*>(PStringData);
}
struct FileError : CBBBFileException {
    FileError(const CCharString& text,EFileExceptionType code) : CBBBFileException(text,code) {}
    int Code() const { return Type; }
};
int main() {
    for (int i=0; i<13; ++i) {
        const char* text=i ? "Cannot seek past end of file" : "";
        {
            CCharString message(text,-1);
            CCharString sample(message);
            if (strcmp(static_cast<const char*>(sample),text)) return 1;
            copies=conversions=0;
            last=0;
            FileError error(message,static_cast<CBBBFileException::EFileExceptionType>(i));
            if (error.Code()!=i || conversions!=1 || !last || strcmp(last,text)) return 2;
            if (copies!=1 || strings!=2) return 3;
        }
        if (strings) return 4;
    }
    puts("0099ae50_TEST PASS 13 error codes, text conversion and by-value release");
    return 0;
}
