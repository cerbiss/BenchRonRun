#pragma once
#include <cstdint>

namespace bench {
    /* The UI writes into figma_generated::controls. This snapshot is the only
     * place feature code reads from, so a later feature pass never has to
     * reach into the generated UI source. */
    struct feature_state {
        bool boxes{};
        bool name_tags{};
        bool health{};
        bool armor{};
        bool range{};
        bool loadout{};
        bool edge_arrows{};
        bool spectators{};
        bool body{};
        bool outline{};
        bool highlight{};
        bool motion{};
        bool hit_fx{};
        bool enabled{};
        char players[256]{};
        char username[256]{};
    };

    feature_state& state();
    void sync_from_ui();
}
