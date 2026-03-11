#include "CIniFile.h"
#include "iniparser.h"

CIniFile::CIniFile()
{
	m_pIniDict = nullptr;
}

CIniFile::~CIniFile()
{
	if (m_pIniDict)
	{
		iniparser_freedict((dictionary *)m_pIniDict);
		m_pIniDict = nullptr;
		m_strIniFile = "";
	}
}

bool CIniFile::Open(const char *szIniFile)
{
	if (!szIniFile || !szIniFile[0])
	{
		return false;
	}

	m_strIniFile = szIniFile;
	m_pIniDict = iniparser_load(m_strIniFile.c_str());
	return (m_pIniDict != nullptr);
}

std::string CIniFile::GetString(const char *szSection, const char *szKey, const char *szDefault /* ="" */)
{
	std::string strRet = szDefault;
	char szRealKey[256] = "";
	sprintf(szRealKey, "%s:%s", szSection, szKey);
	strRet = iniparser_getstring((const dictionary *)m_pIniDict, szRealKey, szDefault);
	return strRet;
}

bool CIniFile::SetString(const char *szSection, const char *szKey, const char *szValue)
{
	char szRealKey[256] = "";
	sprintf(szRealKey, "%s:%s", szSection, szKey);
	int nRet = iniparser_set((dictionary *)m_pIniDict, szRealKey, szValue);
	Save();
	return (nRet == 0);
}

int CIniFile::GetInt(const char *szSection, const char *szKey, int nDefault /* =0 */)
{
	char szRealKey[256] = "";
	sprintf(szRealKey, "%s:%s", szSection, szKey);
	return iniparser_getint((const dictionary *)m_pIniDict, szRealKey, nDefault);
}

bool CIniFile::SetInt(const char *szSection, const char *szKey, int nValue)
{
	char szValue[256] = "";
	sprintf(szValue, "%d", nValue);
	return SetString(szSection, szKey, szValue);
}

void CIniFile::Save()
{
	FILE *ini_file = fopen(m_strIniFile.c_str(), "w");
	if (ini_file)
	{
		iniparser_dump_ini((const dictionary *)m_pIniDict, ini_file);
		fclose(ini_file);
	}
	else
	{
		printf("Error Save ini:%s\n", m_strIniFile.c_str());
	}
}
