#pragma once
#include <string>
#include <utility>
#include <map>
#include <Geode/loader/Mod.hpp>
#include <Geode/loader/EventExport.hpp>
#include <Geode/utils/StringMap.hpp>
#ifdef MY_MOD_ID
#undef MY_MOD_ID
#endif
#define MY_MOD_ID "km7dev.server_api"
struct ServerUpdatingEvent : ::geode::Event<ServerUpdatingEvent, bool(const ::geode::Mod*, const ::std::string&)> { using Event::Event; };
namespace ServerAPIEvents {
using ServerRegistry = ::std::map<int, ::std::pair<::std::string, int>>;
struct Server { int id; ::std::string url; int priority; };
GEODE_EVENT_EXPORT(Server, getCurrentServer, (), ());
GEODE_EVENT_EXPORT(Server, getServerById, (int id), (id));
GEODE_EVENT_EXPORT(Server, registerServer, (::std::string url, int priority = 0, ::geode::Mod* sender = ::geode::Mod::get()), (::std::move(url), priority, sender));
GEODE_EVENT_EXPORT(void, updateServer, (int id, ::std::string url, int priority, ::geode::Mod* sender = ::geode::Mod::get()), (id, ::std::move(url), priority, sender));
inline void updateServer(Server server, ::geode::Mod* sender = ::geode::Mod::get()) { updateServer(server.id, ::std::move(server.url), server.priority, sender); }
inline void updateServer(int id, ::std::string url, ::geode::Mod* sender = ::geode::Mod::get()) { updateServer(id, ::std::move(url), 0, sender); }
inline void updateServer(int id, int priority, ::geode::Mod* sender = ::geode::Mod::get()) { updateServer(id, "", priority, sender); }
GEODE_EVENT_EXPORT(void, removeServer, (int id, ::geode::Mod* sender = ::geode::Mod::get()), (id, sender));
GEODE_EVENT_EXPORT(::std::string, getBaseUrl, (), ());
GEODE_EVENT_EXPORT(::std::string, getSecondaryUrl, (), ());
GEODE_EVENT_EXPORT(ServerRegistry, getRegisteredServers, (), ());
/// Returns true when the selected server is a non-vanilla GDPS endpoint.
GEODE_EVENT_EXPORT(bool, isGDPS, (), ());
}
namespace ServerAPITrust {
enum class TrustLevel { Untrusted = 0, Trusted, HighlyTrusted };
GEODE_EVENT_EXPORT(::geode::utils::StringMap<TrustLevel>, getTrustedMods, (), ());
inline TrustLevel trustLevelFor(::geode::ZStringView modID) { auto trustedMods = getTrustedMods(); auto it = trustedMods.find(modID); return it == trustedMods.end() ? TrustLevel::Untrusted : it->second; }
inline TrustLevel trustLevelFor(::geode::Mod* mod) { return trustLevelFor(mod->getID()); }
inline bool isHighlyTrusted(::geode::ZStringView modID) { return trustLevelFor(modID) == TrustLevel::HighlyTrusted; }
inline bool isHighlyTrusted(::geode::Mod* mod) { return isHighlyTrusted(mod->getID()); }
inline bool isTrusted(::geode::ZStringView modID) { return trustLevelFor(modID) >= TrustLevel::Trusted; }
inline bool isTrusted(::geode::Mod* mod) { return isTrusted(mod->getID()); }
}
#undef MY_MOD_ID
