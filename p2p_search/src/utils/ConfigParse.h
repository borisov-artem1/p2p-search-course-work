#pragma once
#include "../serialization/json.hpp"

class PLogConfig
{
public:
    PLogConfig(const std::string& path)
    {

    }

private:



    struct PeerInfo
    {

        std::chrono::steady_clock::time_point last_seen;
        std::chrono::steady_clock::time_point joined_time;
    };

};

/*
* {
  "bootstrap_nodes": [
    {"address": "127.0.0.1", "port": 8888}
  ],
  "listen_port": 0,
  "announce_interval_seconds": 30,
  "peer_exchange_interval_seconds": 60,
  "max_neighbors": 50,
  "search_ttl": 5,
  "peer_timeout_seconds": 180
}
*/

class PPeerConfig
{
public:
    explicit PPeerConfig(const std::string& path);

private:
    std::string p_id;
    std::string p_address;
    uint16_t p_listen_port;
    std::string b_address;
    uint16_t b_port;
    std::chrono::seconds p_announce_interval_seconds;
    std::chrono::seconds p_peer_exchange_interval_seconds;
    uint8_t p_max_neighbors;
    uint8_t p_search_ttl;
    std::chrono::seconds p_peer_timeout_seconds;
};

class PBootstrapConfig
{
public:
    explicit PBootstrapConfig(const std::string& path);
private:

};