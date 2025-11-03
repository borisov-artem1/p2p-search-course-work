cmake_minimum_required(VERSION 3.30)
project(computer_network_course_project)

set(CMAKE_CXX_STANDARD 20)

find_package(GTest REQUIRED)
include_directories(${GTEST_INCLUDE_DIRS})

find_package(Boost REQUIRED COMPONENTS system thread)
find_package(spdlog REQUIRED)

include_directories(${Boost_INCLUDE_DIRS} ${PROJECT_SOURCE_DIR}/include)

add_executable(computer_network_course_project
        #p2p_search/src/main.cpp
        p2p_search/src/utils/logger.h
        p2p_search/src/utils/UUID.cpp
        p2p_search/src/utils/UUID.h
        p2p_search/src/bootstrap/BootstrapServer.cpp
        p2p_search/src/bootstrap/BootstrapServer.h
        p2p_search/src/core/announce/AnnounceService.cpp
        p2p_search/src/core/announce/AnnounceService.h
        p2p_search/src/core/discovery/DiscoveryService.cpp
        p2p_search/src/core/discovery/DiscoveryService.h
        p2p_search/src/core/exchange/PeerExchange.cpp
        p2p_search/src/core/exchange/PeerExchange.h
        p2p_search/src/core/storage/PeerInfo.h
        p2p_search/src/core/storage/PeerTable.cpp
        p2p_search/src/core/storage/PeerTable.h
        p2p_search/src/core/storage/ResourceTable.h
        p2p_search/src/network/messages/Message.cpp
        p2p_search/src/network/messages/Message.h
        p2p_search/src/network/messages/MessageHandler.cpp
        p2p_search/src/network/messages/MessageHandler.h
        p2p_search/src/network/socket/UdpSocket.cpp
        p2p_search/src/network/socket/UdpSocket.h
        p2p_search/src/peer/PeerNode.cpp
        p2p_search/src/peer/PeerNode.h
        p2p_search/src/serialization/json.hpp
        p2p_search/src/serialization/JsonCodec.cpp
        p2p_search/src/serialization/JsonCodec.h
        p2p_search/tests/tests.cpp
        p2p_search/tests/UdpSocketTest.h
        p2p_search/src/utils/ConfigParse.h
)

target_link_libraries(computer_network_course_project
        ${GTEST_LIBRARIES}
        Boost::system
        Boost::thread
        pthread
        spdlog::spdlog
)