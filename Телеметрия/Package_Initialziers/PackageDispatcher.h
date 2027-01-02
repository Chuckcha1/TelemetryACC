#pragma once
#include <unordered_map>
#include <functional>
#include "Parsers.h"
class PackageDispatcher {
private:
    using Handler = std::function<void(const std::vector<uint8_t>&)>;

    RegPackageReader regReader_;
    RealTimeUpdateReader realTimeReader_;
    RealTimeCarUpdateReader realTimeCarReader_;
    EntryListReader entryListReader_;
    TrackDataReader trackDataReader_;
    EntryListCarReader entryListCarReader_;

    std::unordered_map<uint8_t, Handler> handlers_;

public:
    PackageDispatcher() {
        handlers_.emplace(1, [this](const auto& buffer) {
            regReader_.Initialize(buffer);
            });

        handlers_.emplace(2, [this](const auto& buffer) {
            realTimeReader_.Initialize(buffer);
            });

        handlers_.emplace(3, [this](const auto& buffer) {
            realTimeCarReader_.Initialize(buffer);
            });

        handlers_.emplace(4, [this](const auto& buffer) {
            entryListReader_.Initialize(buffer);
            });
        handlers_.emplace(5, [this](const auto& buffer) {
            trackDataReader_.Initialize(buffer);
            });
        handlers_.emplace(6, [this](const auto& buffer) {
            entryListCarReader_.Initialize(buffer);
            });
    }

    bool Dispatch(const std::vector<uint8_t>& buffer) {
        if (buffer.empty())
            return false;

        uint8_t key = buffer[0];

        auto it = handlers_.find(key);

        if (it == handlers_.end())
            return false;

        it->second(buffer);
        return true;
    }
};