#include "WebSocket.h"
#include <algorithm>
#include <random>
#include <stdexcept>

namespace {
std::string randomBytes(int size) {
    static std::random_device device;
    std::string bytes;
    for (int i = 0; i < size; i++) bytes += static_cast<char>(device() & 0xFF);
    return bytes;
}

std::string base64(const std::string& bytes) {
    const char* alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    std::string text;
    for (size_t i = 0; i < bytes.size(); i += 3) {
        size_t n = std::min<size_t>(3, bytes.size() - i);
        int group = 0;
        for (size_t j = 0; j < 3; j++) {
            group = group*256 + (j < n ? static_cast<unsigned char>(bytes[i + j]) : 0);
        }
        for (size_t j = 0; j < 4; j++) {
            text += j <= n ? alphabet[(group >> (18 - 6*j)) & 0x3F] : '=';
        }
    }
    return text;
}
}

WebSocket::WebSocket(int port) {
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    relaySocket = socket(AF_INET, SOCK_STREAM, 0);
    if (connect(relaySocket, reinterpret_cast<sockaddr*>(&address), sizeof(address)) != 0) {
        closesocket(relaySocket);
        throw std::runtime_error("error");
    }

    std::string handshake;
    for (std::string line : {"GET / HTTP/1.1",
                             "Host: 127.0.0.1",
                             "Upgrade: websocket",
                             "Connection: Upgrade",
                             "Sec-WebSocket-Version: 13"}) {
        handshake += line + "\r\n";
    }
    handshake += "Sec-WebSocket-Key: " + base64(randomBytes(16)) + "\r\n\r\n";
    write(handshake);

    std::string handshakeReply;
    while (!handshakeReply.ends_with("\r\n\r\n")) handshakeReply += read(1);
    if (!handshakeReply.starts_with("HTTP/1.1 101")) {
        closesocket(relaySocket);
        throw std::runtime_error("error");
    }
}

WebSocket::~WebSocket() {
    closesocket(relaySocket);
}

void WebSocket::send(const std::string& message) {
    write(makeFrame(message, randomBytes(4)));
}

std::optional<std::string> WebSocket::receive() {
    while (true) {
        std::string header = read(2);
        int opcode = header[0] & 0x0F;
        int length = header[1] & 0x7F;
        if (length == 126 || length == 127) {
            std::string bytes = read(length == 126 ? 2 : 8);
            length = 0;
            for (unsigned char c : bytes) length = length*256 + c;
        }
        std::string payload = read(length);

        if (opcode == 1) return payload;
        if (opcode == 8) return std::nullopt;
        if (opcode == 9) {
            std::string pong = makeFrame(payload, randomBytes(4));
            pong[0] = static_cast<char>(0x8A);
            write(pong);
        }
    }
}

std::string WebSocket::makeFrame(const std::string& message, const std::string& mask) {
    if (message.size() > 65535) throw std::length_error("error");
    if (mask.size() != 4) throw std::invalid_argument("mask must be 4 bytes");

    std::string frame;
    frame += static_cast<char>(0x81);
    if (message.size() < 126) {
        frame += static_cast<char>(0x80 | message.size());
    } else {
        frame += static_cast<char>(0x80 | 126);
        frame += static_cast<char>(message.size() >> 8);
        frame += static_cast<char>(message.size() & 0xFF);
    }
    frame += mask;
    for (size_t i = 0; i < message.size(); i++) {
        frame += static_cast<char>(message[i] ^ mask[i % 4]);
    }
    return frame;
}

void WebSocket::write(const std::string& bytes) {
    int size = static_cast<int>(bytes.size());
    if (::send(relaySocket, bytes.data(), size, 0) != size) {
        throw std::runtime_error("sending error");
    }
}

std::string WebSocket::read(int size) {
    std::string bytes(size, '\0');
    if (size > 0 && recv(relaySocket, bytes.data(), size, MSG_WAITALL) != size) {
        throw std::runtime_error("reading error");
    }
    return bytes;
}
