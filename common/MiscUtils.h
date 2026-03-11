//MiscUtils.h :
#pragma once
#include <unistd.h>
#include <stdarg.h>
#include <cstring>
#include <string>
#include <vector>
#include <cmath>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include "MacroDef.h"

typedef unsigned long long cycles_t;

std::string GetExeDir();

static inline void MakeDir(const char* dir)
{
	if (access(dir, F_OK) < 0)
	{
		mkdir(dir, S_IRWXU | S_IRWXG | S_IROTH | S_IWOTH);
	}
}

static inline void MakeDirR(const char* dir)
{
	char cmd_buf[256] = "mkdir -p ";
	strcat(cmd_buf, dir);
	system(cmd_buf);
}

static inline std::string StrFormat(const char *szFormat, ...)
{
	char szBuffer[1024];
	va_list args;
	va_start(args, szFormat);
	vsnprintf(szBuffer, sizeof(szBuffer), szFormat, args);
	va_end(args);
	std::string strOut = szBuffer;
	return strOut;
}

static inline std::string StrTrim(const std::string &strInput)
{
	std::string strRet;
	//first not space or '\t'
	std::string::size_type pos_begin = strInput.find_first_not_of(" \t");
	if (pos_begin == std::string::npos)
	{
		return strInput;
	}

	//last not of space or '\t'
	std::string::size_type pos_end = strInput.find_last_not_of(" \t");
	if (pos_end == std::string::npos)
	{
		return strInput;
	}

	strRet = strInput.substr(pos_begin, pos_end - pos_begin + 1); //add last char
	return strRet;
}

std::string StrToUpper(const std::string &strInput);

std::string StrToLower(const std::string &strInput);

bool ReadTextFile(const char* szTextFile, std::vector<std::string>& rVecOutput);

void StrSplit(const char *szInput, const char *szSeparator, std::vector<std::string> &rVecOutput);

std::string StrReplace(const char *pszSrc, const char *pszOld, const char *pszNew);

// BKDR Hash Function
unsigned int BKDRHash(const char *str);

// SDBM Hash Function
unsigned int SDBMHash(const char *str);

// "yyyy-mm-dd hh:mm:ss"
static inline std::string GetDateTimeStr_S()
{
	struct timeval tv;
	gettimeofday(&tv, nullptr);
	struct tm *p_local_tm = localtime(&tv.tv_sec);
	std::string strRet = StrFormat("%04d-%02d-%02d %02d:%02d:%02d",
			p_local_tm->tm_year + 1900, p_local_tm->tm_mon + 1, p_local_tm->tm_mday,
			p_local_tm->tm_hour, p_local_tm->tm_min, p_local_tm->tm_sec);
	
	return strRet;
}

// yyyy-mm-dd hh:mm:ss.xxx(bTruncateToMS==true) or yyyy-mm-dd hh:mm:ss.xxxxxx(bTruncateToMS==false)
static inline std::string GetDateTimeStr(bool bTruncateToMS = false)
{
	struct timeval tv;
	gettimeofday(&tv, nullptr);
	struct tm *p_local_tm = localtime(&tv.tv_sec);
	std::string strRet;
	if (bTruncateToMS) //ms
	{
		strRet = StrFormat("%04d-%02d-%02d %02d:%02d:%02d.%03d",
			p_local_tm->tm_year + 1900, p_local_tm->tm_mon + 1, p_local_tm->tm_mday,
			p_local_tm->tm_hour, p_local_tm->tm_min, p_local_tm->tm_sec, tv.tv_usec / 1000);
	}
	else //us
	{
		strRet = StrFormat("%04d-%02d-%02d %02d:%02d:%02d.%06d",
			p_local_tm->tm_year + 1900, p_local_tm->tm_mon + 1, p_local_tm->tm_mday,
			p_local_tm->tm_hour, p_local_tm->tm_min, p_local_tm->tm_sec, tv.tv_usec);
	}
	return strRet;
}

// yyyy-mm-dd
static inline std::string GetDateStr(const char *szSeparator = "-")
{
	time_t sec_time = time(nullptr);
	struct tm *ptm = localtime(&sec_time);

	std::string strRet;
	if (ptm)
	{
		strRet = StrFormat("%02d%s%02d%s%02d",
			ptm->tm_year + 1900, szSeparator, ptm->tm_mon + 1, szSeparator, ptm->tm_mday);
	}
	return strRet;
}


// yyyymmdd
static inline int GetDateInt()
{
	time_t sec_time = time(nullptr);
	struct tm *ptm = localtime(&sec_time);

	int nDateRet = 0; //yyyymmdd
	if (ptm)
	{
		nDateRet = (ptm->tm_year + 1900) * 10000 + (ptm->tm_mon + 1) * 100 + ptm->tm_mday;
	}
	return nDateRet;
}

// ddhhmmss
static inline int GetDateHHMMSS()
{
	time_t sec_time = time(nullptr);
	struct tm *ptm = localtime(&sec_time);
	int nRet = 0;
	if (ptm)
	{
		nRet = ptm->tm_mday * 1000000 + ptm->tm_hour * 10000 + ptm->tm_min * 100 + ptm->tm_sec;
	}
	return nRet;
}



// DateInt -> string
static inline std::string DateInt2Str(int nDateInt)
{
	return StrFormat("%d", nDateInt);
}


// hh:mm:ss
static inline std::string GetTimeStr_S(const char *szSeparator = ":")
{
	time_t sec_time = time(nullptr);
	struct tm *ptm = localtime(&sec_time);

	std::string strRet;
	if (ptm)
	{
		strRet = StrFormat("%02d%s%02d%s%02d",
			ptm->tm_hour, szSeparator, ptm->tm_min, szSeparator, ptm->tm_sec);
	}
	return strRet;
}


// hhmmss
static inline int GetTimeInt_S()
{
	time_t sec_time = time(nullptr);
	struct tm *ptm = localtime(&sec_time);

	int nTimeRet = 0; //hhmmss
	if (ptm)
	{
		nTimeRet = ptm->tm_hour * 10000 + ptm->tm_min * 100 + ptm->tm_sec;
	}
	return nTimeRet;
}


// TimeInt -> string
static inline std::string TimeInt2Str(int nTimeInt)
{
	return StrFormat("%d", nTimeInt);
}

// Decode Time
static inline void DecodeHHMMSS(int hhmmss, int &hh, int &mm, int &ss)
{
	hh = hhmmss / 10000;
	mm = hhmmss % 10000 / 100;
	ss = hhmmss % 100;
}

// HHMMSS -> seconds
static inline int HHMMSS_2_Seconds(int hhmmss)
{
	int hh = 0;
	int mm = 0;
	int ss = 0;
	DecodeHHMMSS(hhmmss, hh, mm, ss);
	return (hh * 3600 + mm * 60 + ss);
}

// hhmmss add seconds
static inline int HHMMSS_AddSeconds(int hhmmss, int nSeconds)
{
	int hh = 0;
	int mm = 0;
	int ss = 0;
	DecodeHHMMSS(hhmmss, hh, mm, ss);

	int ahh = nSeconds / 3600;
	int amm = nSeconds % 3600 / 60;
	int ass = nSeconds % 60;

	int sCarry = 0;
	int tmpSumS = ss + ass;
	if (tmpSumS >= 60)
	{
		tmpSumS -= 60;
		sCarry = 1;
	}

	int mCarry = 0;
	int tmpSumM = mm + amm + sCarry;
	if (tmpSumM >= 60)
	{
		tmpSumM -= 60;
		mCarry = 1;
	}

	int tmpSumH = hh + ahh + mCarry;
	if (tmpSumH >= 24)
	{
		tmpSumH -= 24;
	}

	return tmpSumH * 10000 + tmpSumM * 100 + tmpSumS;
}

int gb2312_to_utf8(const char *sourcebuf, size_t sourcelen, char *destbuf, size_t destlen);

static inline bool is_equal(double x, double y)	{ return fabs(x - y) < EPSILON ; }

//取开机以来的时钟周期数(非多核安全)
static inline cycles_t rdtsc()
{
	cycles_t result;
	__asm__ __volatile__("rdtsc" : "=A" (result));
	return result;
}

//取开机以来的时钟周期数(多核安全)
static inline cycles_t rdtscp()
{
	unsigned int lo, hi;
	__asm__ __volatile__(
		"rdtscp" : "=a"(lo), "=d"(hi)
	);
	return ((cycles_t)lo) | (((cycles_t)hi) << 32);
}

//取当前的纳秒时间, UTC1970-1-1 0:0:0开始计时,中间时刻如果系统时间被用户该成其他,则对应的时间相应改变
inline long long GetCurNanoTime()
{
	struct timespec cur_time = { 0, 0 };
	clock_gettime(CLOCK_REALTIME, &cur_time);
	return  (cur_time.tv_sec * 1000000000 + cur_time.tv_nsec);
}

// get unix timestamp in seconds
static inline long GetUnixTimestamp()
{
	return time(nullptr);
}

// get unix timestamp in millSeconds
static inline long GetUnixTimestampMS()
{
	struct timeval time_now {};
	gettimeofday(&time_now, nullptr);
	return time_now.tv_sec * 1000 + time_now.tv_usec / 1000;
}