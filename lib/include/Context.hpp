#pragma once
#include "RefPtr.hpp"
#include <unordered_map>

namespace tnet
{
	struct ContextParameters
	{
		std::string Identity;
		bool CreatePollGroup;
	};

	class Connection;
	class Listener;

	class Context : public RefCounted
	{
	public:
		Context(const ContextParameters& params);
		virtual ~Context();

		void Start();
		void Stop();

		bool IsValid() const;
		bool IsRunning() const;

		HSteamNetPollGroup GetPollGroup() const;
		ISteamNetworkingSockets* GetInternal() const;

		RefPtr<Connection> GetConnection(HSteamNetConnection handle);
		RefPtr<Listener> GetListener(HSteamListenSocket handle);

	public:
		void RegisterListener(RefPtr<Listener> listener);
		void UnregisterListener(RefPtr<Listener> listener);

		void RegisterListenerConnection(RefPtr<Connection> listener);
		void UnregisterListenerConnection(RefPtr<Connection> listener);

		void RegisterConnection(RefPtr<Connection> connection);
		void UnregisterConnection(RefPtr<Connection> connection);

	private:
		void Init();
		void Shutdown();

		void ThreadFunc();

	protected:
		void PollIncomingMessages();

	private:
		SteamNetworkingIdentity m_Identity;
		ContextParameters m_Parameters;

		std::thread m_ContextThread;
		ISteamNetworkingSockets* m_Context = nullptr;

		HSteamNetPollGroup m_PollGroup = 0u;

		std::unordered_map<HSteamNetConnection, RefPtr<Connection>> m_Connections;
		std::unordered_map<HSteamNetConnection, RefPtr<Connection>> m_ListenerConnections;

		std::unordered_map<HSteamListenSocket, RefPtr<Listener>> m_Listeners;

	private:
		bool m_IsRunning = false;
		bool m_IsValid = false;

	private:
		std::mutex m_ConnMutex;
	};
}