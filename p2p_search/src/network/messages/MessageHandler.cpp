#include "MessageHandler.h"
#include "../../utils/logger.h"

MessageHandler::MessageHandler(const std::shared_ptr<UdpSocket>& socket) : socket_(socket)
{
    socket_->setMessageHandler([this](const std::string& rawString, const t_endpoint& endpoint)
    {
        onRawMessage(rawString, endpoint);
    });
}


void MessageHandler::setHandler(const std::string& type, t_message_handler& handler)
{
    if (handler)
    {
        handlers_[type] = std::move(handler);
    }
}

void MessageHandler::onRawMessage(const std::string& message, const t_endpoint& endpoint)
{
    try
    {
        auto json = t_json::parse(message);
        if (json.is_null())
        {
            throw std::runtime_error("MessageHandler::onRawMessage - json is null");
        }
    } catch (const std::exception& ex)
    {

    }
}


void MessageHandler::sendMessage(const t_json& msg, const std::string& host, int port)
{
    socket_->send(msg, host, port);
}
