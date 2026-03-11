//SimpleQueue.h : 基于std::deque和std::mutex的queue
#pragma once
#include <deque>
#include <mutex>

template <class ItemType>
class CSimpleQueue
{
public:
	CSimpleQueue() = default;

	//  newSize elements with default value 
	CSimpleQueue(size_t newSize) 
	{
		m_queue.resize(newSize);
	}

	// newSize elements filled with item
	CSimpleQueue(size_t newSize, const ItemType& item)
	{
		m_queue.resize(newSize, item);
	}

	void Reserve(size_t size)
	{
		std::lock_guard<std::mutex> lock_guard(m_mtx_queue);
		m_queue.resize(size);
		m_queue.clear();
	}

	void EnQueue(const ItemType& item)
	{
		std::lock_guard<std::mutex> lock_guard(m_mtx_queue);
		m_queue.push_back(item);
	}

	bool DeQueue(ItemType& item)
	{
		std::lock_guard<std::mutex> lock_guard(m_mtx_queue);
		if (!m_queue.empty())
		{
			item = m_queue.front();
			m_queue.pop_front();
			return true;
		}

		return false;
	}

	ItemType& operator[](size_t i)
	{
		std::lock_guard<std::mutex> lock_guard(m_mtx_queue);
		return m_queue[i];
	}

	bool IsEmpty() const noexcept
	{ 
		std::lock_guard<std::mutex> lock_guard(m_mtx_queue);
		return m_queue.empty(); 
	}

	size_t Size() const noexcept
	{ 
		return m_queue.size();
	}

private:
	mutable std::mutex m_mtx_queue;
	std::deque<ItemType> m_queue;
	
};

