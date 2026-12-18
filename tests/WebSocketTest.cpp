#include <gtest/gtest.h>
#include "WebSocket.h"

const std::string mask(4, '\0');

TEST(WebSocketTest, ShortFrame) {
    std::string expected("\x81\x85\x37\xfa\x21\x3d\x7f\x9f\x4d\x51\x58", 11);
    EXPECT_EQ(expected, WebSocket::makeFrame("Hello", "\x37\xfa\x21\x3d"));
}

TEST(WebSocketTest, TwoByteLength) {
    std::string frame = WebSocket::makeFrame(std::string(300, 'x'), mask);
    EXPECT_EQ(static_cast<char>(0x80 | 126), frame[1]);
    EXPECT_EQ(1, frame[2]);
    EXPECT_EQ(44, frame[3]);
}

TEST(WebSocketTest, FrameLength) {
    EXPECT_EQ(6u, WebSocket::makeFrame("", mask).size());
    EXPECT_EQ(6u + 50, WebSocket::makeFrame(std::string(50, 'x'), mask).size());
    EXPECT_EQ(6u + 125, WebSocket::makeFrame(std::string(125, 'x'), mask).size());
    EXPECT_EQ(8u + 126, WebSocket::makeFrame(std::string(126, 'x'), mask).size());
    EXPECT_EQ(8u + 1000, WebSocket::makeFrame(std::string(1000, 'x'), mask).size());
    EXPECT_EQ(8u + 65535, WebSocket::makeFrame(std::string(65535, 'x'), mask).size());
    EXPECT_THROW(WebSocket::makeFrame(std::string(65536, 'x'), mask), std::length_error);
    EXPECT_THROW(WebSocket::makeFrame(std::string(100000, 'x'), mask), std::length_error);
}

TEST(WebSocketTest, NoRelay) {
    EXPECT_THROW(WebSocket ws(1), std::runtime_error);
}
