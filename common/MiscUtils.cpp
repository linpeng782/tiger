//MiscUtils.cpp :
#include <unistd.h>
#include "MiscUtils.h"
#include <fmt/format.h>
#include <regex>
#include <iconv.h> 
#include <chrono>
#include <iomanip>
#include <algorithm>

using namespace std::chrono;

char my_to_lower(char ch)
{
	if (ch >= 'A' && ch <= 'Z')
	{
		return ch + 32;
	}
	else
	{
		return ch;
	}
}

std::string GetExeDir()
{
	const int BUF_SIZE = 1024;
	char path[BUF_SIZE] = "";
	ssize_t cnt = readlink("/proc/self/exe", path, BUF_SIZE);
	if (cnt < 0 || cnt >= 1024)
	{
		return "";
	}

	//printf("\nreadlink:%s\n", path);

	for (ssize_t i = cnt; i >= 0; --i)
	{
		if (path[i] == '/')
		{
			path[i + 1] = '\0';
			break;
		}
	}

	return std::string(path);
}







std::string StrToUpper(const std::string &strInput)
{
	//std::string strRet;
	//std::transform(strInput.begin(), strInput.end(), strRet.begin(), ::toupper);
	//return strRet;

	std::string strRet = strInput;
	for (size_t i = 0; i < strRet.length(); i++)
	{
		strRet[i] = ::toupper(strRet[i]);
	}
	return strRet;
}

std::string StrToLower(const std::string &strInput)
{
	//std::string strRet;
	//std::transform(strInput.begin(), strInput.end(), strRet.begin(), ::tolower);
	//return strRet;

	std::string strRet = strInput;
	for (size_t i = 0; i < strRet.length(); i++)
	{
		strRet[i] = ::tolower(strRet[i]);
	}
	return strRet;
}


// read text file 
bool ReadTextFile(const char* szTextFile, std::vector<std::string>& rVecOutput)
{
	if (!szTextFile || !szTextFile[0])
	{
		return false;
	}

	FILE* file_in = fopen(szTextFile, "r");
	if (!file_in)
	{
		return false;
	}

	char line[1024] = "";
	while (fgets(line, 1024, file_in))
	{
		int nLen = strlen(line);
		if (nLen > 0 && line[nLen - 1] == '\n')
		{
			line[nLen - 1] = 0;
		}
		rVecOutput.push_back(line);
	}
	fclose(file_in);
	return true;

}

void StrSplit(const char *szInput, const char *szSeparator, std::vector<std::string> &rVecOutput)
{
	if (!szInput || !szInput[0] || !szSeparator || !szSeparator[0])
	{
		return;
	}

	rVecOutput.clear();
	std::string strInput(szInput);
	std::string::size_type len = strInput.size();

	if (strInput[len - 1] == '\n' || strInput[len - 1] == '\r' || strInput[len - 1] == '\t')
	{
		strInput.erase(strInput.end() - 1);
	}

	std::string::size_type StartPos = 0;
	std::string::size_type StopPos = 0;

	while (true)
	{
		StopPos = (strInput.find(szSeparator, StartPos));
		if (StopPos == std::string::npos)
		{
			rVecOutput.push_back(StrTrim(strInput.substr(StartPos)));
			break;
		}
		else if (StopPos == StartPos)
		{
			rVecOutput.push_back("");
			StartPos = StopPos + 1;
			continue;
		}

		rVecOutput.push_back(StrTrim(strInput.substr(StartPos, StopPos - StartPos)));
		StartPos = StopPos + strlen(szSeparator);
	}
}

std::string StrReplace(const char *pszSrc, const char *pszOld, const char *pszNew)
{
	std::string strContent, strTemp;
	strContent.assign(pszSrc);
	std::string::size_type nPos = 0;
	while (true)
	{
		nPos = strContent.find(pszOld, nPos);
		strTemp = strContent.substr(nPos + strlen(pszOld), strContent.length());
		if (nPos == std::string::npos)
		{
			break;
		}
		strContent.replace(nPos, strContent.length(), pszNew);
		strContent.append(strTemp);
		nPos += strlen(pszNew) - strlen(pszOld) + 1; //avoid dead loop
	}
	return strContent;
}


// BKDR Hash Function
unsigned int BKDRHash(const char *str)
{
	unsigned int seed = 131; // 31 131 1313 13131 131313 etc..
	unsigned int hash = 0;
	while (*str)
	{
		hash = hash * seed + (*str++);
	}
	return (hash & 0x7FFFFFFF);
}

// SDBM Hash Function
unsigned int SDBMHash(const char *str)
{
	unsigned int hash = 0;
	while (*str)
	{
		// equivalent to: hash = 65599*hash + (*str++);
		hash = (*str++) + (hash << 6) + (hash << 16) - hash;
	}
	return (hash & 0x7FFFFFFF);
}

int gb2312_to_utf8(const char *sourcebuf, size_t sourcelen, char *destbuf, size_t destlen)
{
	iconv_t cd;   
	if ((cd = iconv_open("utf-8", "gb2312")) == 0)
	{
		return -1;
	}
	memset(destbuf, 0, destlen);
	char **source = (char **)&sourcebuf;
	char **dest = &destbuf;
	if (-1 == iconv(cd, source, &sourcelen, dest, &destlen))
	{
		return -1;
	}
	iconv_close(cd);
	return 0;
}


