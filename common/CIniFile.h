//CIniFile.h : cpp wrapper for iniparser
#pragma once
#include <string>

class CIniFile
{
public:
	CIniFile();
	virtual ~CIniFile();

	bool Open(const char *szIniFile);

	std::string GetString(const char *szSection, const char *szKey, const char *szDefault = "");

	int GetInt(const char *szSection, const char *szKey, int nDefault = 0);

	bool SetString(const char *szSection, const char *szKey, const char *szValue);

	bool SetInt(const char *szSection, const char *szKey, int nValue);

private:
	void Save();

private:
	std::string m_strIniFile;
	void *m_pIniDict;
};
