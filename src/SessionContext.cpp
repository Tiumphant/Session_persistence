#include "SessionContext.h"
#include <fstream>

bool SessionStorage::saveSessionContext(const SessionContext& ctx, const std::string& path) {
    std::ofstream out(path, std::ios::binary);
    if (!out.is_open()) return false;

    uint32_t nwkSize = ctx.nwkSKey.size();
    uint32_t appSize = ctx.appSKey.size();

    out.write(reinterpret_cast<char*>(&nwkSize), sizeof(nwkSize));
    out.write(reinterpret_cast<const char*>(ctx.nwkSKey.data()), nwkSize);

    out.write(reinterpret_cast<char*>(&appSize), sizeof(appSize));
    out.write(reinterpret_cast<const char*>(ctx.appSKey.data()), appSize);

    out.write(reinterpret_cast<const char*>(&ctx.fCntUp), sizeof(ctx.fCntUp));
    out.write(reinterpret_cast<const char*>(&ctx.fCntDown), sizeof(ctx.fCntDown));

    out.close();
    return true;
}

bool SessionStorage::loadSessionContext(SessionContext& ctx, const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in.is_open()) return false;

    uint32_t nwkSize = 0;
    uint32_t appSize = 0;

    in.read(reinterpret_cast<char*>(&nwkSize), sizeof(nwkSize));
    ctx.nwkSKey.resize(nwkSize);
    in.read(reinterpret_cast<char*>(ctx.nwkSKey.data()), nwkSize);

    in.read(reinterpret_cast<char*>(&appSize), sizeof(appSize));
    ctx.appSKey.resize(appSize);
    in.read(reinterpret_cast<char*>(ctx.appSKey.data()), appSize);

    in.read(reinterpret_cast<char*>(&ctx.fCntUp), sizeof(ctx.fCntUp));
    in.read(reinterpret_cast<char*>(&ctx.fCntDown), sizeof(ctx.fCntDown));

    in.close();
    return true;
}
