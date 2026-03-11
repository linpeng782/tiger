//CFileLogger.h :
#pragma once
#include <iostream>
#include <string>
#include <mutex>

class CFileLogger
{
public:
	CFileLogger();
	virtual ~CFileLogger();

	bool Open(const char *szLogFilePath);

	bool ReOpen();

	void WriteLog(const char *szLogInfo);

	void WriteLogV(const char *szFormat, ...);

	void Close();

private:
	std::string m_strLogFilePath;
	FILE *m_hFileOut;
	bool m_bAsyncMode;
	std::mutex m_mtxWriteLog;
};
