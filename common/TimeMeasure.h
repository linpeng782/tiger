// TimeMeasure.h : measure code execution time
#pragma once
#include <sys/time.h>

class CTimeMeasure
{
public:
	CTimeMeasure()
	{
		m_start_t = { 0, 0 };
		m_end_t = { 0, 0 };
		MarkBegin();
	}

	~CTimeMeasure() {}

inline void MarkBegin()
	{
		gettimeofday(&m_start_t, nullptr);
	}

inline long MarkEnd()
	{
		gettimeofday(&m_end_t, nullptr);
		m_nTimeConsumeUS = 1000000 * (m_end_t.tv_sec - m_start_t.tv_sec) + (m_end_t.tv_usec - m_start_t.tv_usec);
		return m_nTimeConsumeUS;
	}

inline long GetTimeConsume_US() { return m_nTimeConsumeUS; }

inline long GetTimeConsume_MS() { return m_nTimeConsumeUS / 1000; }

inline double GetTimeConsume_S() { return m_nTimeConsumeUS / 1000000.0; }

private:
	struct timeval m_start_t;
	struct timeval m_end_t;
	long m_nTimeConsumeUS;
};
