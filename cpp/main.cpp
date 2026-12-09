#include <iostream>
#include <string>

#include "DeribitFeed.h"
#include "WebSocket.h"

int main(int argc, char* argv[]) {
    if (argc != 2) {
        std::cerr << "error" << std::endl;
        return 2;
    }

    try {
        WebSocket relay(9100);
        DeribitFeed deribitFeed(relay);
        deribitFeed.subscribe(argv[1]);
        deribitFeed.print(std::cout);
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    return 0;
}
