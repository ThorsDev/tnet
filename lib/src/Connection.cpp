#include "Common.hpp"
#include "Context.hpp"
#include "Connection.hpp"

namespace tnet
{
	static RefPtr<Context> s_Context = nullptr;

	static void Connection_OnConnectionStatusChangedTrampoline(SteamNetConnectionStatusChangedCallback_t* info)
	{
		RefPtr<Connection> conn = s_Context->GetConnection(info->m_hConn);
		if (!conn)
			return;

		conn->OnConnectionStatusChanged(info);
	}

	Connection::Connection(RefPtr<Context> ctx, HSteamNetConnection connection)
		: m_Connection(connection), m_Context(ctx)
	{
		if (IsValid())
			ObtainRemoteAddress();

		if (!s_Context)
			s_Context = ctx;
	}

	Connection::~Connection()
	{
		Disconnect();

		m_Context->UnregisterConnection(this);
	}

	bool Connection::ConnectToServer(const std::string& host, uint16_t port)
	{
		m_Host = host;
		m_Port = port;

		std::string strAddr = std::format("{}:{}", host, port);
		
		SteamNetworkingIPAddr address;
		if (!address.ParseString(strAddr.c_str()))
			return false;

		SteamNetworkingConfigValue_t options;
		options.SetPtr(k_ESteamNetworkingConfig_Callback_ConnectionStatusChanged, (void*)Connection_OnConnectionStatusChangedTrampoline);

		m_Connection = m_Context->GetInternal()->ConnectByIPAddress(address, 1, &options);

		if (IsValid())
		{
			m_Context->RegisterListenerConnection(this);
			return true;
		}

		return false;
	}

	bool Connection::ConnectP2P(const std::string& stIdentity, uint16_t port)
	{
		SteamNetworkingIdentity identity;
		identity.Clear();
		identity.SetGenericString(stIdentity.c_str());

		SteamNetworkingConfigValue_t options;
		options.SetPtr(k_ESteamNetworkingConfig_Callback_ConnectionStatusChanged, (void*)Connection_OnConnectionStatusChangedTrampoline);

		m_Connection = m_Context->GetInternal()->ConnectP2P(identity, port, 1, &options);

		if (IsValid())
		{
			m_Context->RegisterListenerConnection(this);
			return true;
		}

		return false;
	}

	void Connection::Disconnect()
	{
		m_Context->GetInternal()->CloseConnection(m_Connection, 0, "Closed by local host", false);
		m_Connection = k_HSteamNetConnection_Invalid;

		m_Context->UnregisterListenerConnection(this);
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
				TNET_LOG_INFO("Connection", "Connecting...");
			} break;
			case k_ESteamNetworkingConnectionState_Connected:
			{
				OnConnect();
			} break;
		}
	}

	bool Connection::Send(ConstBuffer data, bool reliable)
	{
		if (!IsValid())
			return false;

		if (!IsConnected())
			return false;


		// We're buffering the output here, so our packets always come after each other.
		if (reliable)
			m_SendBuffer.insert(m_SendBuffer.end(), (uint8_t*)data.Data(), (uint8_t*)data.Data() + data.Size());
		else
			m_UnreliableSendBuffer.insert(m_UnreliableSendBuffer.end(), (uint8_t*)data.Data(), (uint8_t*)data.Data() + data.Size());
		
		//// TODO(thors): Check for k_cbMaxSteamNetworkingSocketsMessageSizeSend
		int nSendFlags = reliable ? k_nSteamNetworkingSend_Reliable : k_nSteamNetworkingSend_Unreliable;

		EResult res = m_Context->GetInternal()->SendMessageToConnection(m_Connection, data.Data(), data.Size(), nSendFlags, nullptr);
	
		return res == k_EResultOK;
	}

	bool Connection::Send(const Buffer& data, bool reliable)
	{
		return Send(ConstBuffer(data.Data, data.Size), reliable);
	}

	void Connection::Recv(const ConstBuffer& buffer) 
	{
		// When we receive the data we must do a copy to the recv buffer,
		// because if for some reason we have large amounts of data coming in (more than the api supports)
		// it might cut down the end of the packet.

		if (buffer.Size() >= k_cbMaxSteamNetworkingSocketsMessageSizeSend / 2)
		{
			// Our process data must return how much data it processed so it can progressively clear out
			// the recv buffer, if the processed amount is smaller than the received data size
			// it will keep the leftover data.

			m_RecvBuffer.insert(m_RecvBuffer.end(), (uint8_t*)buffer.Data(), (uint8_t*)buffer.Data() + buffer.Size());

			const auto processed = ProcessInput(ConstBuffer(m_RecvBuffer.data(), m_RecvBuffer.size()));

			if (processed != 0)
			{
				m_RecvBuffer.erase(m_RecvBuffer.begin(), m_RecvBuffer.begin() + processed);
			}
		}
		else
		{
			// If our buffer size is smaller than k_cbMaxSteamNetworkingSocketsMessageSizeSend we're just gonna process the data,
			// we don't need to batch them together.

			const auto processed = ProcessInput(buffer);
			//assert(processed == buffer.Size() && "Not all data processed from the received packet.");
		}
	}

	void Connection::ProcessOutput()
	{
		// It's not the smartest solution, but we assume that our reliable packets are not depending on unreliable packets and vica versa

		if (!m_SendBuffer.empty())
		{
			const size_t kReliableSendSize = std::min((size_t)(k_cbMaxSteamNetworkingSocketsMessageSizeSend / 2), m_SendBuffer.size());
			m_Context->GetInternal()->SendMessageToConnection(m_Connection, m_SendBuffer.data(), kReliableSendSize, k_nSteamNetworkingSend_Reliable, nullptr);
			m_SendBuffer.erase(m_SendBuffer.begin(), m_SendBuffer.begin() + kReliableSendSize);
		}

		if (!m_UnreliableSendBuffer.empty())
		{
			const size_t kUnreliableSendSize = std::min((size_t)(k_cbMaxSteamNetworkingSocketsMessageSizeSend / 2), m_UnreliableSendBuffer.size());
			m_Context->GetInternal()->SendMessageToConnection(m_Connection, m_UnreliableSendBuffer.data(), kUnreliableSendSize, k_nSteamNetworkingSend_Unreliable, nullptr);
			m_UnreliableSendBuffer.erase(m_UnreliableSendBuffer.begin(), m_UnreliableSendBuffer.begin() + kUnreliableSendSize);
		}
	}

	uint32_t Connection::ProcessInput(const ConstBuffer& data)
	{
		return 0;
	}

	void Connection::ObtainRemoteAddress()
	{
		m_Context->GetInternal()->GetConnectionInfo(m_Connection, &m_ConnectionInfo);

		m_Host.resize(SteamNetworkingIPAddr::k_cchMaxString);
		m_ConnectionInfo.m_addrRemote.ToString(m_Host.data(), m_Host.size(), false);

		m_Port = m_ConnectionInfo.m_addrRemote.m_port;
	}
}