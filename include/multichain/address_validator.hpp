#pragma once

#include <algorithm>
#include <cctype>
#include <regex>
#include <string>

namespace multichain {

inline std::string to_lower_trim(const std::string& input) {
    size_t start = 0;
    while (start < input.size() && std::isspace(static_cast<unsigned char>(input[start]))) {
        ++start;
    }
    size_t end = input.size();
    while (end > start && std::isspace(static_cast<unsigned char>(input[end - 1]))) {
        --end;
    }
    std::string out = input.substr(start, end - start);
    std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return out;
}

inline std::string trim_copy(const std::string& input) {
    size_t start = 0;
    while (start < input.size() && std::isspace(static_cast<unsigned char>(input[start]))) {
        ++start;
    }
    size_t end = input.size();
    while (end > start && std::isspace(static_cast<unsigned char>(input[end - 1]))) {
        --end;
    }
    return input.substr(start, end - start);
}

inline bool is_valid_address(const std::string& network_raw, const std::string& address_raw) {
    const std::string net = to_lower_trim(network_raw);
    const std::string addr = trim_copy(address_raw);
    if (net.empty() || addr.empty()) {
        return false;
    }
    if (net == "eth" || net == "ethereum" || net == "bsc" || net == "polygon" ||
        net == "arb" || net == "arbitrum" || net == "base" || net == "op" ||
        net == "optimism" || net == "avax" || net == "evm") {
        static const std::regex re("^0x[0-9a-fA-F]{40}$");
        return std::regex_match(addr, re);
    }
    if (net == "btc" || net == "bitcoin") {
        static const std::regex re("^(bc1|[13])[a-zA-HJ-NP-Z0-9]{25,62}$");
        return std::regex_match(addr, re);
    }
    if (net == "ltc" || net == "litecoin") {
        static const std::regex re("^(ltc1|[LM3])[a-zA-HJ-NP-Z0-9]{25,62}$");
        return std::regex_match(addr, re);
    }
    if (net == "bch" || net == "bitcoincash") {
        static const std::regex re("^((bitcoincash:)?[qp][a-z0-9]{41}|[13][a-zA-HJ-NP-Z0-9]{25,34})$");
        return std::regex_match(addr, re);
    }
    if (net == "dash") {
        static const std::regex re("^[X7][1-9A-HJ-NP-Za-km-z]{33}$");
        return std::regex_match(addr, re);
    }
    if (net == "sol" || net == "solana") {
        static const std::regex re("^[1-9A-HJ-NP-Za-km-z]{32,44}$");
        return std::regex_match(addr, re);
    }
    if (net == "trx" || net == "tron") {
        static const std::regex re("^T[1-9A-HJ-NP-Za-km-z]{33}$");
        return std::regex_match(addr, re);
    }
    if (net == "xrp" || net == "ripple") {
        static const std::regex re("^r[1-9A-HJ-NP-Za-km-z]{24,34}$");
        return std::regex_match(addr, re);
    }
    if (net == "xlm" || net == "stellar") {
        static const std::regex re("^G[A-Z2-7]{55}$");
        return std::regex_match(addr, re);
    }
    if (net == "ton") {
        static const std::regex re("^(EQ|UQ)[A-Za-z0-9_-]{46}$");
        return std::regex_match(addr, re);
    }
    return false;
}

inline bool is_memo_required(const std::string& network_raw) {
    const std::string net = to_lower_trim(network_raw);
    return net == "xrp" || net == "ripple" || net == "xlm" || net == "stellar" ||
           net == "ton" || net == "eos" || net == "atom" || net == "cosmos" || net == "hbar";
}

}  // namespace multichain
