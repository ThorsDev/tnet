#include <iostream>
#include <tnet.hpp>

enum Headers : uint16_t
{
	Ping,
	Pong,

	HeavyDutyTest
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
	{
	}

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

class Desc : public tnet::Connection
{
public:
	Desc(tnet::RefPtr<tnet::Context> ctx, HSteamNetConnection conn)
		: tnet::Connection(ctx, conn)
	{
	}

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
			case Headers::Ping: {
				TNET_LOG_INFO("Desc", "Ping received!");

				Packet pack;
				pack.header.id = Headers::Pong;
				Send(tnet::ConstBuffer(&pack, sizeof(PacketHeader) + pack.header.size));

			} break;
			case Headers::HeavyDutyTest: {
				const TPacketHeavyDuty* heavyDuty = packet.Data().Cast<TPacketHeavyDuty>();

				TNET_LOG_DEBUG("Desc", "Received heavy duty data. Size: {}", packet.Data().Size());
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

int main(int argc, char** argv)
{
	if (argc < 2)
	{
		std::cerr << "Usage: " << argv[0] << " <server name> <P2P>\n";
		return EXIT_FAILURE;
	}

	MyLogger logger;
	TNET_LOG_INFO("Main", "Starting server...");

	tnet::ContextParameters params;
	params.Identity = argv[1];
	params.CreatePollGroup = true;

	tnet::RefPtr<tnet::Context> context = tnet::RefPtr<tnet::Context>::Create(params);
	context->Start();

	auto descFactory = [](tnet::RefPtr<tnet::Context> ctx, HSteamNetConnection conn) -> tnet::RefPtr<tnet::Connection>
	{
		return tnet::RefPtr<Desc>::Create(ctx, conn);
	};

	tnet::RefPtr<tnet::Listener> listener = tnet::RefPtr<tnet::Listener>::Create(context, tnet::ListenerType::P2P, descFactory);
	if (!listener->Open(1111)) {
		std::cerr << "Failed to open listener on port 27015\n";
		return EXIT_FAILURE;
	}

	tnet::RefPtr<Desc> desc = tnet::RefPtr<Desc>::Create(context, k_HSteamNetConnection_Invalid);
	if (argc > 2)
	{
		if (!desc->ConnectP2P(argv[2], 1111))
		{
			std::cerr << "Failed to connect to peer " << argv[2] << ":1111\n";
			return EXIT_FAILURE;
		}
	}

	while (true)
	{
		if (desc->IsValid() && desc->IsConnected())
		{
			Packet pack;
			pack.header.id = Headers::Ping;
			desc->Send(tnet::ConstBuffer(&pack, sizeof(PacketHeader) + pack.header.size));
		}

		std::this_thread::sleep_for(std::chrono::milliseconds(10));
	}

	context->Stop();

	return EXIT_SUCCESS;
}