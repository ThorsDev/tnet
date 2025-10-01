#pragma once
#include "LogBase.hpp"
#include "RefPtr.hpp"
#include "Buffer.hpp"
#include <functional>

namespace tnet
{
	static void Connection_OnConnectionStatusChangedTrampoline(SteamNetConnectionStatusChangedCallback_t* info);

	class Context;
	class Connection : public RefCounted
	{
	public:
		Connection(RefPtr<Context> context, HSteamNetConnection connection);
		virtual ~Connection();

		bool ConnectToServer(const std::string& host, uint16_t port);
		bool ConnectP2P(const std::string& identity, uint16_t port);
		void Disconnect();

		bool IsConnected();

		const std::string& GetRemoteAddress() const;
		uint16_t GetRemotePort() const;

		bool IsValid() const { return m_Connection != k_HSteamNetConnection_Invalid; }
		HSteamNetConnection GetHandle() const { return m_Connection; }

	protected:
		friend void Connection_OnConnectionStatusChangedTrampoline(SteamNetConnectionStatusChangedCallback_t* info);
		void OnConnectionStatusChanged(SteamNetConnectionStatusChangedCallback_t* info);

	public:

		bool Send(ConstBuffer data, bool reliable = true);
		bool Send(const Buffer& data, bool reliable = true);
		void Recv(const ConstBuffer& buffer);

		void ProcessOutput();
		virtual uint32_t ProcessInput(const ConstBuffer& data);
		
	protected:
		void ObtainRemoteAddress();

	protected:
		virtual void OnConnect() {}
		virtual void OnDisconnect() {}
		virtual void OnConnectionFailure() {}

	protected:
		RefPtr<Context> m_Context = nullptr;

		HSteamNetConnection m_Connection = k_HSteamNetConnection_Invalid;
		SteamNetConnectionInfo_t m_ConnectionInfo;

		std::string m_Host;
		uint16_t m_Port;

		std::vector<uint8_t> m_RecvBuffer;
		std::vector<uint8_t> m_SendBuffer;
		std::vector<uint8_t> m_UnreliableSendBuffer;
	};

	using ConnPtr = RefPtr<Connection>;
	using ConnFactory = std::function<ConnPtr(RefPtr<Context>, HSteamNetConnection)>;
}