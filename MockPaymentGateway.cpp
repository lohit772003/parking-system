#include "MockPaymentGateway.h"
#include <sstream>

std::string MockPaymentGateway::authorize(double amount, const std::string& idempotency) {
    // If idempotency key exists, return an existing auth id (simulate)
    for (const auto &p : authorized) {
        if (p.second == amount) {
            return std::to_string((long long) (p.second * 1000));
        }
    }
    std::string authId = "AUTH" + std::to_string(authorized.size()+1);
    authorized[authId] = amount;
    return authId;
}

std::string MockPaymentGateway::capture(const std::string& authId) {
    auto it = authorized.find(authId);
    if (it == authorized.end()) return "FAIL";
    std::string receipt = "RECEIPT" + authId;
    authorized.erase(it);
    return receipt;
}
