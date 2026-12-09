#ifndef THESIS_DERIBITFEED_H
#define THESIS_DERIBITFEED_H
#include <ostream>
#include <string>
#include "WebSocket.h"

class DeribitFeed {
    WebSocket& relay;
public:
    DeribitFeed(WebSocket& relay) : relay(relay) {}

    void subscribe(const std::string& option);
    int print(std::ostream& out);
};

#endif
