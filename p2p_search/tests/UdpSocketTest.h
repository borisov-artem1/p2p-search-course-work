#pragma once
#include <boost/asio.hpp>
#include <gtest/gtest.h>

class UdpSocketTest : public ::testing::Test {
protected:
    void SetUp() override
    {
        ioC.reset();
    }

    void TearDown() override
    {
        ioC.stop();
        if (ioThread.joinable()) ioThread.join();
    }

    void startIoContext()
    {
        ioThread = std::thread([this]
        {
            ioC.run();
        });
    }

    boost::asio::io_context ioC;
    std::thread ioThread;

};