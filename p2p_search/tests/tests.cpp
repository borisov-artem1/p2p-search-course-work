#include <gtest/gtest.h>
#include "UdpSocketTest.h"
#include "../src/network/socket/UdpSocket.h"


TEST_F(UdpSocketTest, BasicSendAndReceive)
{
    const unsigned short PORT1 = 12345;
    const unsigned short PORT2 = 12346;

    const std::string TEST_MESSAGE = "Hello World!";

    std::atomic message_received{false};

    std::string received_message;

    UdpSocket receiver(ioC, PORT1);
    UdpSocket sender(ioC, PORT2);

    receiver.setMesageHandler([&](const std::string &message, const boost::asio::ip::udp::endpoint &endpoint)
    {
        received_message = message;
        message_received = true;
    });

    startIoContext();

    std::this_thread::sleep_for(std::chrono::milliseconds(100));

    sender.send(TEST_MESSAGE, "127.0.0.1", PORT1);

    auto start = std::chrono::steady_clock::now();

    while (!message_received && std::chrono::steady_clock::now() - start < std::chrono::seconds(2))
    {
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }

    EXPECT_TRUE(message_received);
    EXPECT_EQ(received_message, TEST_MESSAGE);

}

int main(int argc, char **argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
