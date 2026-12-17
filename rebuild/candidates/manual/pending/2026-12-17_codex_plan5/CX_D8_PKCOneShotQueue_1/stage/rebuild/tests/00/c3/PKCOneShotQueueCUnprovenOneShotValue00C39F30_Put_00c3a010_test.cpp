#include <stdio.h>
#include <string.h>
#ifndef _MSC_VER
#define __fastcall
#endif
extern char* _afxPchNil;typedef void(__fastcall* AssertHook)(const char*);extern AssertHook g_pfnAssertHook;
class CString{public:char* m_pchData;CString():m_pchData(_afxPchNil){}~CString();CString& __fastcall operator<<(const char*);CString& __fastcall operator<<(long);};struct CDebugBreak{CDebugBreak();};
class CInstanceFormatMessage{public:unsigned int Words[3];};
template<class T>class PKCOneShotQueue{public:T Value;int Filled;virtual T Take();virtual void Put(const T&);virtual int HasValue(){return Filled!=0;}virtual int Count(){return Filled;}};
template<class T>void PKCOneShotQueue<T>::Put(const T& input){if(Filled){{CString text;text << "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCOneShotQueue.h" << "(" << (long)35 << ") : " << "Already filled this queue!" << "\n";if(g_pfnAssertHook)g_pfnAssertHook(text.m_pchData);}CDebugBreak();}Value=input;Filled=1;}
template void PKCOneShotQueue<CInstanceFormatMessage>::Put(const CInstanceFormatMessage&);
template<class T>T PKCOneShotQueue<T>::Take(){T value;return value;}
char* _afxPchNil=(char*)"";AssertHook g_pfnAssertHook;static int bad,logged,destroyed,broken;static char text[512];static PKCOneShotQueue<CInstanceFormatMessage>* current;CString& CString::operator<<(const char* p){if(m_pchData==_afxPchNil)text[0]=0;strcat(text,p);m_pchData=text;return *this;}CString& CString::operator<<(long n){char b[32];sprintf(b,"%ld",n);return (*this)<<b;}CString::~CString(){++destroyed;}CDebugBreak::CDebugBreak(){if(destroyed!=broken+1)bad=1;++broken;}static void __fastcall Log(const char* p){++logged;if(strcmp(p,"d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCOneShotQueue.h(35) : Already filled this queue!\n"))bad=1;}int main(){PKCOneShotQueue<CInstanceFormatMessage> queue;current=&queue;CInstanceFormatMessage value;for(int i=0;i<3;++i){queue.Value.Words[i]=100+i;value.Words[i]=900+i;}g_pfnAssertHook=Log;queue.Filled=0;queue.Put(value);if(logged||destroyed||broken||bad||queue.Filled!=1)goto fail;for(int i=0;i<3;++i)if(queue.Value.Words[i]!=900+i)goto fail;queue.Filled=1;queue.Put(value);if(logged!=1||destroyed!=1||broken!=1||bad)goto fail;g_pfnAssertHook=0;queue.Filled=1;queue.Put(value);if(logged!=1||destroyed!=2||broken!=2||bad)goto fail;puts("00c3a010_TEST PASS");return 0;fail:puts("00c3a010_TEST FAIL");return 1;}