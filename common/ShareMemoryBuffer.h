#pragma once

#include <functional>
#include <iconv.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <stdint.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <stdlib.h>
#include <string>

enum class MsgType
{
    Msg_NULL = 0,
    Msg_Future_Pos = 5,
    Msg_Future_Quote = 6,
    Msg_Stock_Order = 7,
    Msg_Tranc = 8,
    Msg_Order = 9,
    Msg_Quote = 10,
    Msg_RtnOrder,
    Msg_RtnTrade,
    Msg_RtnCancel,
    Msg_Error,

    Msg_OrderInsert,
    Msg_OrderCancel,
	Msg_QryPosition,
	Msg_RspQryPosition,
	Msg_RtnPosition
};

struct ShmMsg
{
    MsgType msgType;
    unsigned int index;
    char data[1024];
};

class ShareMemoryBuffer
{
public:
    ShareMemoryBuffer() = delete;
    ShareMemoryBuffer(const ShareMemoryBuffer &other) = delete;
    ShareMemoryBuffer &operator=(const ShareMemoryBuffer &other) = delete;

    static ShareMemoryBuffer *create_memory(const char *path, bool is_exist = false, bool is_update_write_ptr = false)
    {
        int fd = open(path, O_RDWR | O_CREAT, (mode_t)0664);
        if (fd < 0)
        {
            abort();
        }

        auto file_size = sizeof(ShmMsg) * MaxShmMsgCount;
        if (!is_exist)
        {
            ftruncate(fd, file_size);
        }

        void *ptr = mmap(0, file_size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
        
        if (ptr == MAP_FAILED)
        {
            close(fd);
            abort();
        }

        if(madvise(ptr, file_size, MADV_RANDOM) != 0 && mlock(ptr, file_size) != 0){
            munmap(ptr, file_size);
            close(fd);
            abort();
        }

        auto buffer_ptr = (ShareMemoryBuffer *)ptr;
        if (!is_exist)
        {
            memset(ptr, 0, file_size);
        }
        if (is_update_write_ptr)
        {
            buffer_ptr->update_write_ptr();
        }
        close(fd);

        return buffer_ptr;
    }

    template <typename Type>
    inline void push_msg(Type *new_data, MsgType msg_type)
    {
        // 拷贝数据
        memcpy(next_write_ptr->data, new_data, sizeof(Type));

        // 标识消息类型
        next_write_ptr->msgType = msg_type;

        // 更新索引
        next_write_ptr->index = ++index;

        // 更新下一次写入数据位置
        ++next_write_ptr;
        if (next_write_ptr >= msgArr + MaxShmMsgCount)
        {
			msgArr[0].index = 0;
			msgArr[0].msgType = MsgType::Msg_NULL;
            next_write_ptr = msgArr;
        }
        else
        {
            next_write_ptr->index = 0;
            next_write_ptr->msgType = MsgType::Msg_NULL;
        }
    }

	
	inline void read_one(ShmMsg& msg)
	{
		if (!init_flag)
		{
			_cur_index = get_index();
			_msg_rd_ptr = get_last_ptr(); // 下一次要读取的位置

			init_flag = true;
		}
		
		if (hasNewData(_cur_index))
		{
			// 读取数据
			if (_msg_rd_ptr->index == 0 || _msg_rd_ptr->msgType == MsgType::Msg_NULL)
			{
				return;
			}

			msg = *_msg_rd_ptr;

			// 指针、索引移动至下一个，准备接收新数据
			_cur_index = _msg_rd_ptr->index;
			++_msg_rd_ptr;
			if (_msg_rd_ptr >= msgArr + MaxShmMsgCount)
			{
				_msg_rd_ptr = msgArr;
			}
		}
		else
		{
			asm("nop");
		}

	}
	

    static void set_callback(const char *path, std::function<void(ShmMsg *)> callback)
    {
        ShareMemoryBuffer *buffer = ShareMemoryBuffer::create_memory(path, true);

        unsigned int cur_index = buffer->get_index();
		ShmMsg *msg_rd_ptr = buffer->get_last_ptr(); // 下一次要读取的位置

        while (1)
        {
            if (buffer->hasNewData(cur_index))
            {
                // 读取数据
                if (msg_rd_ptr->index == 0 || msg_rd_ptr->msgType == MsgType::Msg_NULL)
                {
                    continue;
                }
                callback(msg_rd_ptr);

                // 指针、索引移动至下一个，准备接收新数据
                cur_index = msg_rd_ptr->index;
                ++msg_rd_ptr;
                if (msg_rd_ptr >= buffer->msgArr + MaxShmMsgCount)
                {
					msg_rd_ptr = buffer->msgArr;
                }
            }
			else
			{
				asm("nop");
			}
        }
    }

    ShmMsg *get_last_data()
    {
        return msgArr + index % MaxShmMsgCount - 1;
    }

    
private:

    unsigned int get_index() // 获取当前最新的 index
    {
        return index;
    }
    inline bool hasNewData(const unsigned int &cur_index)
    {
        return index > cur_index;
    }

    ShmMsg *get_last_ptr()
    {
        return msgArr + index % MaxShmMsgCount - 1;
    }

    void update_write_ptr()
    {
        next_write_ptr = msgArr + get_index() % MaxShmMsgCount;
    }

private:
    static const int MaxShmMsgCount = 100000;
	
    unsigned int index;
	unsigned int _cur_index;
	bool init_flag = false;
	ShmMsg *next_write_ptr;
	ShmMsg *_msg_rd_ptr;
	ShmMsg msgArr[MaxShmMsgCount]; // !should be in last 

};
