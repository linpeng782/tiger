//ApiCommon.h :
#ifndef _API_COMMON_H_ 
#define _API_COMMON_H_ 
#pragma once

enum class SourceType : int
{
	SOURCE_NULL		= 0, 
	BINANCE_SPOT	= 1, 
	BINANCE_FUTURE	= 2, 
};

const int SIZE_16	= 16;
const int SIZE_24	= 24;
const int SIZE_32	= 32;
const int SIZE_64	= 64;
const int SIZE_128	= 128;
const int SIZE_256	= 256;
const int SIZE_512	= 512;
const int SIZE_1K	= 1024;
const int SIZE_2K	= 2048;
const int SIZE_4K	= 4096;
const int SIZE_8K	= 8192;

using TString16	 = char[SIZE_16];
using TString32  = char[SIZE_32];
using TString64  = char[SIZE_64];
using TString128 = char[SIZE_128];
using TString256 = char[SIZE_256];
using TString512 = char[SIZE_512];
using TString1K  = char[SIZE_1K];
using TString2K  = char[SIZE_2K];
using TString4K  = char[SIZE_4K];
using TString8K  = char[SIZE_8K];

const double EPS_CRYPTO = 1e-7;

struct PriceQtyItem
{
	double Price;
	double Quantity;
};

#endif //end _API_COMMON_H_