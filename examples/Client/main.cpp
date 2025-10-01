#include <iostream>
#include <tnet.hpp>

enum Headers : uint16_t
{
	Ping,
	Pong,

	HeavyDutyTest,
};

struct PacketHeader
{
	uint16_t id = 0;
	uint32_t size = 0;
};

struct Packet
{
	PacketHeader header = {};
	std::vector<uint8_t> body = {};

	uint32_t Size() const { return header.size; }
	tnet::ConstBuffer Data() const { return tnet::ConstBuffer(body.data(), body.size()); }

	void Write(const void* data, size_t size)
	{
		size_t offset = body.size();
		body.resize(offset + size);
		std::memcpy(body.data() + offset, data, size);

		header.size = body.size();
	}

};

struct ConstPacket
{
	PacketHeader header = {};
	tnet::ConstBuffer body;

	ConstPacket(const PacketHeader& header, const tnet::ConstBuffer& body)
		: header(header), body(body)
	{}

	ConstPacket(const PacketHeader& header, const tnet::ConstBuffer& body, size_t size)
		: header(header), body(body.Data(), size)
	{
	}

	uint32_t Size() const { return header.size; }
	const tnet::ConstBuffer& Data() const { return body; }
};

struct TPacketHeavyDuty
{
	uint8_t data[k_cbMaxSteamNetworkingSocketsMessageSizeSend / 2];
};

class MyLogger : public tnet::LogBase
{
public:
	MyLogger() : tnet::LogBase() {}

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

class Client : public tnet::Connection
{
public:
	Client(tnet::RefPtr<tnet::Context> ctx)
		: tnet::Connection(ctx, k_HSteamNetConnection_Invalid)
	{}

	virtual ~Client()
	{ }

	virtual uint32_t ProcessInput(const tnet::ConstBuffer& buffer) override
	{
		tnet::ConstBuffer cur(buffer);

		while (cur.Size() >= sizeof(PacketHeader))
		{
			const PacketHeader* header = cur.Cast<PacketHeader>();

			if (cur.Size() - sizeof(PacketHeader) < header->size)
				break;

			cur += sizeof(PacketHeader);

			ConstPacket packet(*header, cur, header->size);
			HandlePacket(packet);

			if (!IsConnected())
				break;

			cur += header->size;
		}

		return buffer.Size() - cur.Size();
	}

protected:
	void HandlePacket(const ConstPacket& packet)
	{ 
		switch (packet.header.id)
		{
			case Headers::Pong: {
				TNET_LOG_INFO("Client", "Pong received!");
			} break;
			default:
				break;
		}
	}

protected:
	virtual void OnConnect() override
	{
		TNET_LOG_INFO("Client", "Successfully connected to server.");
	}

	virtual void OnDisconnect() override
	{
		TNET_LOG_INFO("Client", "Disconnected from the server.");
	}

	virtual void OnConnectionFailure() override
	{
		TNET_LOG_ERROR("Client", "Failed to connect to the server");
	}
};

int main()
{
	MyLogger logger;
	logger.Log(tnet::ELogLevel::Info, "Main", "Starting client...");

	tnet::ContextParameters params;
	params.Identity = "MyClient";

	tnet::RefPtr<tnet::Context> context = tnet::RefPtr<tnet::Context>::Create(params);
	context->Start();

	tnet::RefPtr<Client> client = tnet::RefPtr<Client>::Create(context);

	if (!client->ConnectToServer("127.0.0.1", 27015))
	{
		std::cerr << "Failed to connect to server 127.0.0.1:27015\n";
		return EXIT_FAILURE;
	}

	TPacketHeavyDuty heavyDutyPacket;
	for (int i = 0; i < k_cbMaxSteamNetworkingSocketsMessageSizeSend / 2; ++i)
	{
		heavyDutyPacket.data[i] = (uint8_t)(i % 255);
	}

	Packet pack;
	pack.header.id = Headers::HeavyDutyTest;
	pack.Write(&heavyDutyPacket, sizeof(TPacketHeavyDuty));

	tnet::Buffer buffer;
	buffer.Allocate(sizeof(PacketHeader) + pack.Size());
	buffer.Write(&pack.header, sizeof(PacketHeader));
	buffer.Write(pack.Data().Data(), pack.Size(), sizeof(PacketHeader));

	while (true)
	{
		TNET_LOG_DEBUG("Main", "Sending heavy duty data");
		client->Send(buffer);

		std::this_thread::sleep_for(std::chrono::seconds(3));
	}
	
	client->Disconnect();
	context->Stop();

	return EXIT_SUCCESS;
}