#pragma once
#include "LogBase.hpp"
#include "RefPtr.hpp"
#include "Buffer.hpp"
#include <functional>

namespace tnet
{
	class Context;
	class Connection : public RefCounted
	{
	public:
		Connection(RefPtr<Context> context, HSteamNetConnection connection);
		virtual ~Connection();

		bool ConnectTo(const std::string& host, uint16_t port);
		void Disconnect();

		bool IsConnected();

		const std::string& GetRemoteAddress() const;
		uint16_t GetRemotePort() const;

		bool IsValid() const { return m_Connection != k_HSteamNetConnection_Invalid; }
		HSteamNetConnection GetHandle() const { return m_Connection; }

	public:
		void OnConnectionStatusChanged(SteamNetConnectionStatusChangedCallback_t* info);

	public:
		void Send(const void* data, uint32_t size);
		virtual void Recv(const ConstBuffer& buffer);
		
	protected:
		void ObtainRemoteAddress();

	protected:
		virtual uint32_t ProcessData(const ConstBuffer& buffer) { return 0; }
		virtual void OnConnect() {}
		virtual void OnDisconnect() {}
		virtual void OnConnectionFailure() {}

	protected:
		RefPtr<Context> m_Context = nullptr;

		HSteamNetConnection m_Connection = k_HSteamNetConnection_Invalid;
		SteamNetConnectionInfo_t m_ConnectionInfo;

		std::string m_Host;
		uint16_t m_Port;
	};

	using ConnPtr = RefPtr<Connection>;
	using ConnFactory = std::function<ConnPtr(RefPtr<Context>, HSteamNetConnection)>;
}