#pragma once
#include "Common.hpp"
#include <cassert>

namespace tnet
{
	enum class ELogLevel
	{
		Trace,
		Debug,
		Info,
		Warn,
		Error,
		Fatal
	};

	class LogBase
	{
	public:
		LogBase()
		{
			assert(!s_Instance && "Log instance already initialized");
			s_Instance = this;
		}

		virtual ~LogBase() = default;

		template<typename... Args>
		static void Log(ELogLevel level, std::string_view tag, std::format_string<Args...> fmt, Args&&... args)
		{
			assert(s_Instance && "Log instance is not initialized");
			s_Instance->Log_Impl(level, tag, std::format(fmt, std::forward<Args>(args)...));
		}

	protected:
		virtual void Log_Impl(ELogLevel level, std::string_view tag, const std::string& msg) = 0;

	private:
		inline static LogBase* s_Instance = nullptr;
	};
}

#define TNET_LOG_TRACE(tag, fmt, ...) tnet::LogBase::Log(tnet::ELogLevel::Trace, tag, fmt, ##__VA_ARGS__)
#ifdef _DEBUG
#define TNET_LOG_DEBUG(tag, fmt, ...) tnet::LogBase::Log(tnet::ELogLevel::Debug, tag, fmt, ##__VA_ARGS__)
#else
#define TNET_LOG_DEBUG(tag, fmt, ...)
#endif
#define TNET_LOG_INFO(tag, fmt, ...)  tnet::LogBase::Log(tnet::ELogLevel::Info,  tag, fmt, ##__VA_ARGS__)
#define TNET_LOG_WARN(tag, fmt, ...)  tnet::LogBase::Log(tnet::ELogLevel::Warn,  tag, fmt, ##__VA_ARGS__)
#define TNET_LOG_ERROR(tag, fmt, ...) tnet::LogBase::Log(tnet::ELogLevel::Error, tag, fmt, ##__VA_ARGS__)
#define TNET_LOG_FATAL(tag, fmt, ...) tnet::LogBase::Log(tnet::ELogLevel::Fatal, tag, fmt, ##__VA_ARGS__)