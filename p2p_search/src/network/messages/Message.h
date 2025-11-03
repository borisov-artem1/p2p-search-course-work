#pragma once
#include <cstdint>
#include <string>
#include <unordered_map>

enum class MsgType {
    BOOTSTARP_REQUEST,
    BOOTSTARP_RESPONSE,
    ANNOUNCE,
    SEARCH,
    SEARCH_HIT,
    PEX
};

struct Message
{
    MsgType type;
    std::string node_id;
    std::string ip_from;
    uint16_t port_from;
    uint8_t ttl;
    std::string payload_json;
    Message() : ttl(5) {};
};
