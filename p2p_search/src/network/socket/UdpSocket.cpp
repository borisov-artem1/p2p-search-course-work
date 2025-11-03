//
// Created by artemborisov on 10/12/25.
//

#include "UdpSocket.h"

#include <iostream>

using udp = boost::asio::ip::udp;

UdpSocket::UdpSocket(boost::asio::io_context& ioc, unsigned short listen_port)
    : socket_(ioc, udp::endpoint(udp::v4(), listen_port))
{
    startRecv();
}

void UdpSocket::startRecv()
{
    socket_.async_receive_from(
        boost::asio::buffer(recv_buffer_), remote_endpoint_,
        [this](auto error, auto bytes_received)
        {
            handleRecieve(error, bytes_received);
        });
}

void UdpSocket::handleRecieve(const boost::system::error_code& error, size_t bytes_received)
{
    if (!error && bytes_received > 0)
    {
        std::string message(recv_buffer_.data(), bytes_received);
        if (message_handler_)
        {
            message_handler_(message, remote_endpoint_);
        }
    }

    startRecv();
}

void UdpSocket::send(const std::string& message, const std::string& host, unsigned short port)
{
    udp::endpoint endpoint(boost::asio::ip::make_address(host), port);
    socket_.async_send_to(
        boost::asio::buffer(message), endpoint,
        [](const boost::system::error_code& error, auto bytes_sent)
        {
            if (error)
            {
                std::cerr << "Sending error: " << error.message() << std::endl;
            }
        });
}

void UdpSocket::setMessageHandler(MessageHandler handler)
{
    message_handler_ = std::move(handler);
}




