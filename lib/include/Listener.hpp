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

	class Listener : public RefCounted
	{
	public:
		Listener(RefPtr<Context> context, ListenerType type);
		virtual ~Listener();

		bool Open(const std::string& host, uint16_t port);
		bool Open(uint16_t port);
		void Close();

	protected:
		bool Open_Impl(const SteamNetworkingIPAddr& localAddr);

	protected:
		friend struct FuncOnListenerStatusChanged;
		void ConnectionStatusChanged(SteamNetConnectionStatusChangedCallback_t* info);

	private:
		ListenerType m_Type = ListenerType::Normal;

		RefPtr<Context> m_Context = nullptr;
		HSteamListenSocket m_Socket = k_HSteamListenSocket_Invalid;
	};
}