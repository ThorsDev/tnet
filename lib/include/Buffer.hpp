#pragma once

#include <memory>
#include <string.h>
#include <cassert>

namespace tnet {

	struct Buffer
	{
		void* Data;
		uint64_t Size;

		Buffer()
			: Data(nullptr), Size(0)
		{
		}

		Buffer(const void* data, uint64_t size)
			: Data((void*)data), Size(size)
		{
		}

		Buffer(const Buffer& other, uint64_t size)
			: Data(other.Data), Size(size)
		{
		}

		static Buffer Copy(const Buffer& other)
		{
			Buffer buffer;
			buffer.Allocate(other.Size);
			memcpy(buffer.Data, other.Data, other.Size);
			return buffer;
		}

		static Buffer Copy(const void* data, uint64_t size)
		{
			Buffer buffer;
			buffer.Allocate(size);
			memcpy(buffer.Data, data, size);
			return buffer;
		}

		void Allocate(uint64_t size)
		{
			delete[](uint8_t*)Data;
			Data = nullptr;

			if (size == 0)
				return;

			Data = new uint8_t[size];
			Size = size;
		}

		void Release()
		{
			delete[](uint8_t*)Data;
			Data = nullptr;
			Size = 0;
		}

		void ZeroInitialize()
		{
			if (Data)
				memset(Data, 0, Size);
		}

		template<typename T>
		T& Read(uint64_t offset = 0)
		{
			return *(T*)((uint32_t*)Data + offset);
		}

		template<typename T>
		const T& Read(uint64_t offset = 0) const
		{
			return *(T*)((uint32_t*)Data + offset);
		}

		uint8_t* ReadBytes(uint64_t size, uint64_t offset) const
		{
			//WL_CORE_ASSERT(offset + size <= Size, "Buffer overflow!");
			uint8_t* buffer = new uint8_t[size];
			memcpy(buffer, (uint8_t*)Data + offset, size);
			return buffer;
		}

		void Write(const void* data, uint64_t size, uint64_t offset = 0)
		{
			//WL_CORE_ASSERT(offset + size <= Size, "Buffer overflow!");
			memcpy((uint8_t*)Data + offset, data, size);
		}

		operator bool() const
		{
			return Data;
		}

		uint8_t& operator[](int index)
		{
			return ((uint8_t*)Data)[index];
		}

		uint8_t operator[](int index) const
		{
			return ((uint8_t*)Data)[index];
		}

		template<typename T>
		T* As() const
		{
			return (T*)Data;
		}

		inline uint64_t GetSize() const { return Size; }
	};

	struct ConstBuffer
	{
	public:
		ConstBuffer(const void* data, size_t size)
			: m_Data(data), m_Size(size)
		{}

		ConstBuffer(const ConstBuffer& other)
			: m_Data(other.m_Data), m_Size(other.m_Size)
		{ }

		const void* Data() const { return m_Data; }
		size_t Size() const { return m_Size; }

		ConstBuffer& operator+(size_t size)
		{
			assert(m_Size - size >= 0 && "Const buffer size overflow");

			m_Data = (uint8_t*)m_Data + size;
			m_Size -= size;
			return *this;
		}

		ConstBuffer& operator+=(size_t size)
		{
			assert(m_Size - size >= 0 && "Const buffer size overflow");

			m_Data = (uint8_t*)m_Data + size;
			m_Size -= size;
			return *this;
		}

		template<typename T>
		const T* Cast() const
		{
			assert(m_Size >= sizeof(T) && "Const buffer cast size overflow");
			return reinterpret_cast<const T*>(m_Data);
		}

	protected:
		const void* m_Data = nullptr;
		size_t m_Size = 0;
	};
}