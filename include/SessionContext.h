#pragma once
#include <vector>
#include <string>
#include <cstdint>

struct SessionContext {
    std::vector<uint8_t> nwkSKey;
    std::vector<uint8_t> appSKey;
    uint32_t fCntUp;
    uint32_t fCntDown;
};

class SessionStorage {
public:
    static bool saveSessionContext(const SessionContext& ctx, const std::string& path);
    static bool loadSessionContext(SessionContext& ctx, const std::string& path);
};
