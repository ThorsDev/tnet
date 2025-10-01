#include "Common.hpp"
#include "Context.hpp"
#include "Connection.hpp"

namespace tnet
{
	Context::Context(const ContextParameters& params)
		: m_Parameters(params)
	{
		Init();
	}

	Context::~Context()
	{
		Stop();
	}

	void Context::Start()
	{
		m_IsRunning = true;

		m_ContextThread = std::thread([this]() { this->ThreadFunc(); });
	}

	void Context::Stop()
	{
		m_IsRunning = false;

		if (m_ContextThread.joinable())
			m_ContextThread.join();
	}

	bool Context::IsValid() const
	{
		return m_IsValid;
	}

	bool Context::IsRunning() const
	{
		return m_IsRunning;
	}

	HSteamNetPollGroup Context::GetPollGroup() const
	{
		return m_PollGroup;
	}

	ISteamNetworkingSockets* Context::GetInternal() const
	{
		return m_Context;
	}

	RefPtr<Connection> Context::GetConnection(HSteamNetConnection handle)
	{
		auto it = m_Connections.find(handle);
		if (it != m_Connections.end())
			return it->second;

		return nullptr;
	}

	void Context::RegisterListener(RefPtr<Connection> listener)
	{
		if (!listener || !listener->IsValid())
			return;

		auto f = m_Listeners.find(listener->GetHandle());
		if (f != m_Listeners.end())
			return;

		m_Listeners[listener->GetHandle()] = listener;
	}

	void Context::UnregisterListener(RefPtr<Connection> listener)
	{
		if (!listener || !listener->IsValid())
			return;

		auto f = m_Listeners.find(listener->GetHandle());
		if (f == m_Listeners.end())
			return;

		m_Listeners.erase(f);
	}

	void Context::RegisterConnection(RefPtr<Connection> connection)
	{
		if (!connection || !connection->IsValid())
			return;
		
		auto f = m_Connections.find(connection->GetHandle());
		if (f != m_Connections.end())
			return;

		m_Connections[connection->GetHandle()] = connection;
	}

	void Context::UnregisterConnection(RefPtr<Connection> connection)
	{
		if (!connection || !connection->IsValid())
			return;
		
		auto f = m_Connections.find(connection->GetHandle());
		if (f == m_Connections.end())
			return;
		
		m_Connections.erase(f);
	}

	void Context::Init()
	{
		m_Identity.Clear();
		m_Identity.SetGenericString(m_Parameters.Identity.c_str());

		SteamDatagramErrMsg errMsg;
		if (!GameNetworkingSockets_Init(&m_Identity, errMsg))
		{
			TNET_LOG_FATAL("Context", "GameNetworkingSockets_Init failed. {}", errMsg);
			return;
		}

		m_Context = SteamNetworkingSockets();

		if (m_Parameters.CreatePollGroup)
		{
			m_PollGroup = m_Context->CreatePollGroup();
			
			if (m_PollGroup == k_HSteamNetPollGroup_Invalid)
			{
				TNET_LOG_FATAL("Context", "GameNetworkingSockets_Init failed. {}", errMsg);
				return;
			}
		}

		m_IsValid = true;
	}

	void Context::Shutdown()
	{
		m_Context = nullptr;
		GameNetworkingSockets_Kill();
	}

	void Context::ThreadFunc()
	{
		while (m_IsRunning)
		{
			PollIncomingMessages();
			m_Context->RunCallbacks();

			std::this_thread::sleep_for(std::chrono::milliseconds(1));
		}
	}

	void Context::PollIncomingMessages()
	{
		ISteamNetworkingMessage* pIncomingMsg = nullptr;
		int nMessageCount = 0;

		for (auto& [handle, conn] : m_Listeners)
		{
			nMessageCount = m_Context->ReceiveMessagesOnConnection(handle, &pIncomingMsg, 1);
			if (nMessageCount == 0)
				continue;

			if (nMessageCount < 0)
			{
				TNET_LOG_ERROR("Context", "Error checking for messages: (nMessageCount({}) < 0)", nMessageCount);
				m_IsRunning = false;
			}

			conn->Recv(ConstBuffer(pIncomingMsg->m_pData, pIncomingMsg->m_cbSize));
			pIncomingMsg->Release();
		}

		if (m_Parameters.CreatePollGroup)
		{
			nMessageCount = m_Context->ReceiveMessagesOnPollGroup(m_PollGroup, &pIncomingMsg, 1);
			if (nMessageCount == 0)
				return;

			auto itClient = m_Connections.find(pIncomingMsg->m_conn);
			if (itClient == m_Connections.end())
			{
				TNET_LOG_WARN("Context", "Dropping message from unknown connection {}", pIncomingMsg->m_conn);
				pIncomingMsg->Release();
				return;
			}

			itClient->second->Recv(ConstBuffer(pIncomingMsg->m_pData, pIncomingMsg->m_cbSize));
			pIncomingMsg->Release();
		}
	}
}