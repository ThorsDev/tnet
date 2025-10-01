#include <iostream>
#include <tnet.hpp>

class MyLogger : public tnet::LogBase 
{
protected:
	virtual void Log_Impl(tnet::ELogLevel level, std::string_view tag, const std::string& msg) override
	{
		std::string levelStr;
		switch (level)
		{
			case tnet::ELogLevel::Trace: levelStr = "TRACE"; break;
			case tnet::ELogLevel::Debug: levelStr = "DEBUG"; break;
			case tnet::ELogLevel::Info:  levelStr = "INFO";  break;
			case tnet::ELogLevel::Warn:  levelStr = "WARN";  break;
			case tnet::ELogLevel::Error: levelStr = "ERROR"; break;
			case tnet::ELogLevel::Fatal: levelStr = "FATAL"; break;
		}

		std::cout << "[" << levelStr << "] [" << tag << "] " << msg << "\n";
	}
};

int main()
{
	tnet::ContextParameters params;
	params.Identity = "MyServer";
	params.CreatePollGroup = true;

	tnet::RefPtr<tnet::Context> context = tnet::RefPtr<tnet::Context>::Create(params);
	context->Start();

	tnet::RefPtr<tnet::Listener> listener = tnet::RefPtr<tnet::Listener>::Create(context, tnet::ListenerType::Normal);
	if (!listener->Open(27015)) {
		std::cerr << "Failed to open listener on port 27015\n";
		return EXIT_FAILURE;
	}

	while (true)
	{
		std::this_thread::sleep_for(std::chrono::milliseconds(10));
	}

	context->Stop();

	return EXIT_SUCCESS;
}