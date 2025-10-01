#include "Common.hpp"
#include "Context.hpp"
#include "Listener.hpp"

namespace tnet
{
	static RefPtr<Context> s_Context = nullptr;

	static void Listener_OnConnectionStatusChangedTrampoline(SteamNetConnectionStatusChangedCallback_t* info)
	{
		RefPtr<Listener> listener = s_Context->GetListener(info->m_info.m_hListenSocket);
		if (!listener)
			return;

		listener->OnConnectionStatusChanged(info);
	}

	Listener::Listener(RefPtr<Context> context, ListenerType type, ConnFactory factory)
		: m_Type(type), m_Context(context), m_ConnectionFactory(factory)
	{
		s_Context = context;
	}

	Listener::~Listener()
	{
		Close();
	}

	bool Listener::Open(const std::string& host, uint16_t port)
	{
		std::string strAddr = std::format("{}:{}", host, port);

		SteamNetworkingIPAddr addr;
		if (!addr.ParseString(strAddr.c_str()))
			return false;

		return Open_Impl(addr);
	}

	bool Listener::Open(uint16_t port)
	{
		SteamNetworkingIPAddr addr;
		addr.Clear();
		addr.m_port = port;

		return Open_Impl(addr);
	}

	void Listener::Close()
	{
		m_Context->UnregisterListener(this);

		m_Context->GetInternal()->CloseListenSocket(m_Socket);
		m_Socket = k_HSteamListenSocket_Invalid;

	}

	bool Listener::Open_Impl(const SteamNetworkingIPAddr& localAddr)
	{
		SteamNetworkingConfigValue_t options;
		options.SetPtr(k_ESteamNetworkingConfig_Callback_ConnectionStatusChanged, (void*)Listener_OnConnectionStatusChangedTrampoline);

		switch (m_Type)
		{
			case ListenerType::Normal: {
				m_Socket = m_Context->GetInternal()->CreateListenSocketIP(localAddr, 1, &options);
			} break;
			case ListenerType::P2P: {
				m_Socket = m_Context->GetInternal()->CreateListenSocketP2P(localAddr.m_port, 1, &options);
			} break;
			default:
				return false;
		}

		if (m_Socket != k_HSteamListenSocket_Invalid) {
			m_Context->RegisterListener(this);
			return true;
		}

		return false;
	}

	void Listener::OnConnectionStatusChanged(SteamNetConnectionStatusChangedCallback_t* status)
	{
		switch (status->m_info.m_eState)
		{
			case k_ESteamNetworkingConnectionState_None:
				break;

			case k_ESteamNetworkingConnectionState_ClosedByPeer:
			case k_ESteamNetworkingConnectionState_ProblemDetectedLocally:
			{
				TNET_LOG_DEBUG("Listener", "Connection closed: {} -> {}", (int)status->m_eOldState, (int)status->m_info.m_eState);

				RefPtr<Connection> conn = m_Context->GetConnection(status->m_hConn);
				if (conn) {
					conn->Disconnect();
				}
				else {
					m_Context->GetInternal()->CloseConnection(status->m_hConn, 0, nullptr, false);
				}

			} break;
			case k_ESteamNetworkingConnectionState_Connecting:
			{
				TNET_LOG_DEBUG("Listener", "Incoming connection...");

				auto* internalContext = m_Context->GetInternal();
				if (internalContext->AcceptConnection(status->m_hConn) != k_EResultOK)
				{
					TNET_LOG_ERROR("Listener", "Failed to accept incoming connection");
					internalContext->CloseConnection(status->m_hConn, 0, nullptr, false);
					break;
				}

				if (!internalContext->SetConnectionPollGroup(status->m_hConn, m_Context->GetPollGroup()))
				{
					TNET_LOG_ERROR("Listener", "Failed to set poll group for incoming connection");
					internalContext->CloseConnection(status->m_hConn, 0, nullptr, false);
					break;
				}

				RefPtr<Connection> conn = m_ConnectionFactory(m_Context, status->m_hConn);
				m_Context->RegisterConnection(conn);

				TNET_LOG_DEBUG("Listener", "Accepted incoming connection, also should be registered to conns.");

			} break;
			case k_ESteamNetworkingConnectionState_Connected: {
				TNET_LOG_DEBUG("Listener", "Connection established");
			} break;
		}
	}
}