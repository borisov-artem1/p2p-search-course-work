#pragma once
#include <boost/asio/ip/udp.hpp>

#include "../../serialization/json.hpp"
#include "../socket/UdpSocket.h"


class MessageHandler {
public:
    using t_json = nlohmann::json;
    using t_endpoint = boost::asio::ip::udp::endpoint;
    using t_message_handler = std::function<void(const t_json&, const t_endpoint& endpoint)>;

    explicit MessageHandler(const std::shared_ptr<UdpSocket>& socket);

    void sendMessage(const t_json& msg, const std::string& host, int port);

    void setHandler(const std::string& type, t_message_handler& handler);

private:
    void onRawMessage(const std::string& message, const t_endpoint& endpoint);

    std::shared_ptr<UdpSocket> socket_;
    std::unordered_map<std::string, t_message_handler> handlers_;

};



