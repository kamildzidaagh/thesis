#include "DeribitFeed.h"

void DeribitFeed::subscribe(const std::string& option) {
    relay.send(R"({"jsonrpc":"2.0","id":1,"method":"public/subscribe","params":{"channels":[)"
               R"("deribit_price_index.btc_usd","deribit_volatility_index.btc_usd","ticker.)"
               + option + R"(.100ms"]}})");
}

int DeribitFeed::print(std::ostream& out) {
    int printed = 0;
    while (auto message = relay.receive()) {
        out << *message << std::endl;
        if (!out) break;
        printed++;
    }
    return printed;
}
