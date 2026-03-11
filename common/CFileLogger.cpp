//CFileLogger.cpp :
#include "CFileLogger.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include "MiscUtils.h"

CFileLogger::CFileLogger()
{
	m_strLogFilePath = "";
	m_bAsyncMode = false;
	m_hFileOut = nullptr;
}

CFileLogger::~CFileLogger()
{
	Close();
}

bool CFileLogger::Open(const char *szLogFilePath)
{
	if (!szLogFilePath || !szLogFilePath[0])
	{
		return false;
	}
	m_strLogFilePath = szLogFilePath;
	m_hFileOut = fopen(m_strLogFilePath.c_str(), "a");
	if (!m_hFileOut)
	{
		printf("Open log file failed! %s\n", szLogFilePath);
		return false;
	}
	return true;
}

bool CFileLogger::ReOpen()
{
	if (m_hFileOut)
	{
		return true;
	}
	m_hFileOut = fopen(m_strLogFilePath.c_str(), "a");
	if (!m_hFileOut)
	{
		printf("Open log file failed! %s\n", m_strLogFilePath.c_str());
		return false;
	}
	return true;
}

void CFileLogger::WriteLog(const char *szLogInfo)
{
	if (!szLogInfo || !szLogInfo[0])
	{
		return;
	}
	size_t nStrLen = strlen(szLogInfo);
	m_mtxWriteLog.lock();

	std::string strFullLog;
	if (szLogInfo[nStrLen - 1] != '\n')
	{
		strFullLog = StrFormat("%s: %s\n",GetDateTimeStr(false).c_str(), szLogInfo);
	}
	else
	{
		strFullLog = StrFormat("%s: %s",GetDateTimeStr(false).c_str(), szLogInfo);
	}
	fputs(strFullLog.c_str(), m_hFileOut);
	fflush(m_hFileOut);

	m_mtxWriteLog.unlock();
}

void CFileLogger::WriteLogV(const char *szFormat, ...)
{
	char szLogBuf[512] = "";
	va_list pArgs;
	va_start(pArgs, szFormat);
	vsnprintf(szLogBuf, sizeof(szLogBuf), szFormat, pArgs);
	va_end(pArgs);

	WriteLog(szLogBuf);
}

void CFileLogger::Close()
{
	if (!m_hFileOut)
	{
		return;
	}

	m_mtxWriteLog.lock();
	fflush(m_hFileOut);
	fclose(m_hFileOut);
	m_hFileOut = nullptr;
	m_mtxWriteLog.unlock();
}
