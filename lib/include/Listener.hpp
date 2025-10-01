#pragma once
#include "LogBase.hpp"
#include "RefPtr.hpp"
#include "Common.hpp"
#include "Context.hpp"
#include "Connection.hpp"

namespace tnet
{
	enum class ListenerType
	{
		Normal,
		P2P
	};

	static void Listener_OnConnectionStatusChangedTrampoline(SteamNetConnectionStatusChangedCallback_t* info);

	class Listener : public RefCounted
	{
	public:
		Listener(RefPtr<Context> context, ListenerType type, ConnFactory factory);
		virtual ~Listener();

		bool IsOpen() const { return m_Socket != k_HSteamListenSocket_Invalid; }

		bool Open(const std::string& host, uint16_t port);
		bool Open(uint16_t port);
		void Close();

	protected:
		friend class Context;
		HSteamListenSocket GetInternal() const { return m_Socket; }

	protected:
		bool Open_Impl(const SteamNetworkingIPAddr& localAddr);

	protected:
		friend void Listener_OnConnectionStatusChangedTrampoline(SteamNetConnectionStatusChangedCallback_t* info);
		void OnConnectionStatusChanged(SteamNetConnectionStatusChangedCallback_t* info);

	private:
		ListenerType m_Type = ListenerType::Normal;

		RefPtr<Context> m_Context = nullptr;
		HSteamListenSocket m_Socket = k_HSteamListenSocket_Invalid;

		ConnFactory m_ConnectionFactory = nullptr;
	};
}