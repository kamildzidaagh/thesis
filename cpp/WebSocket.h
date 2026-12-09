#ifndef THESIS_WEBSOCKET_H
#define THESIS_WEBSOCKET_H
#include <winsock2.h>
#include <optional>
#include <string>

class WebSocket {
    SOCKET relaySocket;
public:
    WebSocket(int port);
    ~WebSocket();

    void send(const std::string& message);
    std::optional<std::string> receive();

    static std::string makeFrame(const std::string& message, const std::string& mask);

private:
    void write(const std::string& bytes);
    std::string read(int size);
};

#endif
