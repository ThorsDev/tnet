#include "Common.hpp"
#include "Context.hpp"
#include "Connection.hpp"

namespace tnet
{
	Connection::Connection(RefPtr<Context> ctx, HSteamNetConnection connection)
		: m_Connection(connection), m_Context(ctx)
	{
		if (IsValid())
			ObtainRemoteAddress();
	}

	Connection::~Connection()
	{
		Disconnect();

		m_Context->UnregisterConnection(this);
	}

	bool Connection::ConnectTo(const std::string& host, uint16_t port)
	{
		m_Host = host;
		m_Port = port;

		std::string strAddr = std::format("{}:{}", host, port);
		
		SteamNetworkingIPAddr address;
		if (!address.ParseString(strAddr.c_str()))
			return false;

		RefPtr<Connection> self = RefPtr<Connection>(this);
		auto statusChangeFn = [&self](SteamNetConnectionStatusChangedCallback_t* info) 
		{ 
			self->OnConnectionStatusChanged(info);
		};

		SteamNetworkingConfigValue_t options;
		options.SetPtr(k_ESteamNetworkingConfig_Callback_ConnectionStatusChanged, (void*)&statusChangeFn);

		m_Connection = m_Context->GetInternal()->ConnectByIPAddress(address, 1, &options);
		
		if (IsValid())
		{
			m_Context->RegisterListener(this);
			return true;
		}

		return false;
	}

	void Connection::Disconnect()
	{
		m_Context->GetInternal()->CloseConnection(m_Connection, 0, "Closed by local host", false);
		m_Connection = k_HSteamNetConnection_Invalid;

		m_Context->UnregisterListener(this);
		m_Context->UnregisterConnection(this);
		
		OnDisconnect();
	}

	bool Connection::IsConnected()
	{
		m_Context->GetInternal()->GetConnectionInfo(m_Connection, &m_ConnectionInfo);
		return m_ConnectionInfo.m_eState == k_ESteamNetworkingConnectionState_Connected;
	}

	const std::string& Connection::GetRemoteAddress() const
	{
		return m_Host;
	}

	uint16_t Connection::GetRemotePort() const
	{
		return m_Port;
	}

	void Connection::OnConnectionStatusChanged(SteamNetConnectionStatusChangedCallback_t* status)
	{
		switch (status->m_info.m_eState)
		{
			case k_ESteamNetworkingConnectionState_None:
				break;

			case k_ESteamNetworkingConnectionState_ClosedByPeer:
			case k_ESteamNetworkingConnectionState_ProblemDetectedLocally:
			{
				OnConnectionFailure();
				Disconnect();
			} break;
			case k_ESteamNetworkingConnectionState_Connecting:
			{

			} break;
			case k_ESteamNetworkingConnectionState_Connected:
			{
				OnConnect();
			} break;
		}
	}

	void Connection::Send(const void* data, uint32_t size)
	{
		if (!IsValid())
			return;

		// TODO(thors): Check for k_cbMaxSteamNetworkingSocketsMessageSizeSend
		m_Context->GetInternal()->SendMessageToConnection(m_Connection, data, size, k_nSteamNetworkingSend_Reliable, nullptr);
	}

	void Connection::Recv(const ConstBuffer& buffer) {}

	void Connection::ObtainRemoteAddress()
	{
		m_Context->GetInternal()->GetConnectionInfo(m_Connection, &m_ConnectionInfo);

		m_Host.resize(SteamNetworkingIPAddr::k_cchMaxString);
		m_ConnectionInfo.m_addrRemote.ToString(m_Host.data(), m_Host.size(), false);

		m_Port = m_ConnectionInfo.m_addrRemote.m_port;
	}
}