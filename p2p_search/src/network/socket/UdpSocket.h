#pragma once
#include <boost/asio.hpp>
#include <functional>


class UdpSocket {
public:
    using MessageHandler = std::function<void(const std::string&, const boost::asio::ip::udp::endpoint&)>;
    UdpSocket(boost::asio::io_context& ioc, unsigned short listen_port);

    void startRecv();

    void send(const std::string& message, const std::string& host, unsigned short port);

    void setMessageHandler(MessageHandler handler);

private:
    void handleRecieve(const boost::system::error_code& error, std::size_t bytes_transferred);

    boost::asio::ip::udp::socket socket_;
    boost::asio::ip::udp::endpoint remote_endpoint_;
    std::array<char, 2048> recv_buffer_;
    MessageHandler message_handler_;

};

