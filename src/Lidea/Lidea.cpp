#include "Lidea.hpp"

#include "Globals.hpp"

Lidea::Lidea() {
    std::shared_ptr<SignalHub> signal_hub = SIGNAL_HUB.lock();
    if (!signal_hub) {
        LOG_ERROR("Failed to lock SIGNAL_HUB.");
        return;
    }

    _sync_all_connection = signal_hub->signal_sync_all().connect(
        sigc::mem_fun(*this, &Lidea::on_sync_all)
    );
    _sync_one_connection = signal_hub->signal_sync_one().connect(
        sigc::mem_fun(*this, &Lidea::on_sync_one)
    );
    LOG_INFO("Lidea initialized.");
}

void Lidea::on_sync_all() {
    LOG_INFO("Syncing all items...");
    // Implementation for syncing all items
}

void Lidea::on_sync_one(const std::string& item) {
    LOG_INFO("Syncing item: {}", item);
    // Implementation for syncing a single item
}
