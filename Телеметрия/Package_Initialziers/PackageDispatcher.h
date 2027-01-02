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
            if (regReader_.ConnectionChecker() == -1) {
                throw std::runtime_error("Connection lost!");
                return -1;
            }
            regReader_.Displayer();
            });

        handlers_.emplace(2, [this](const auto& buffer) {
            realTimeReader_.Initialize(buffer);
            realTimeReader_.Displayer();
            });

        handlers_.emplace(3, [this](const auto& buffer) {
            realTimeCarReader_.Initialize(buffer);
            realTimeCarReader_.Displayer();
            });

        handlers_.emplace(4, [this](const auto& buffer) {
            entryListReader_.Initialize(buffer);
            entryListReader_.Displayer();
            });
        handlers_.emplace(5, [this](const auto& buffer) {
            trackDataReader_.Initialize(buffer);
            trackDataReader_.Displayer();
            });
        handlers_.emplace(6, [this](const auto& buffer) {
            entryListCarReader_.Initialize(buffer);
            entryListCarReader_.Displayer();
            });
    }

    bool Dispatch(const std::vector<uint8_t>& buffer) {
        if (buffer.empty())
            return false;

        uint8_t key = buffer[0];

        auto it = handlers_.find(key);

        if (it == handlers_.end())
            return false;

        try {
            it->second(buffer);
        }
        catch (const std::exception& error) {
            throw std::runtime_error(
                "Packet ID: " + std::to_string(key) +
                ", Size: " + std::to_string(buffer.size()) +
                ". " + error.what()
            );
        }
        return true;
    }
};