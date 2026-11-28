#include "features.h"
#include "../ui/generated/generated_ui.hpp"
#include <cstring>

namespace fgc = figma_generated::controls;

namespace bench {
    static feature_state g_state{};

    feature_state& state() {
        return g_state;
    }

    static void copy_field(char* target, std::size_t capacity, const char* source) {
        if (!source) {
            target[0] = '\0';
            return;
        }
        std::size_t i = 0;
        for (; i + 1 < capacity && source[i]; ++i)
            target[i] = source[i];
        target[i] = '\0';
    }

    void sync_from_ui() {
        g_state.enabled = fgc::enable.value;
        g_state.boxes = fgc::boxes.value;
        g_state.name_tags = fgc::name_tags.value;
        g_state.health = fgc::health.value;
        g_state.armor = fgc::armor.value;
        g_state.range = fgc::range.value;
        g_state.loadout = fgc::loadout.value;
        g_state.edge_arrows = fgc::edge_arrows.value;
        g_state.spectators = fgc::spectators.value;
        g_state.body = fgc::body.value;
        g_state.outline = fgc::outline.value;
        g_state.highlight = fgc::highlight.value;
        g_state.motion = fgc::motion.value;
        g_state.hit_fx = fgc::hit_fx.value;

        copy_field(g_state.players, sizeof(g_state.players), fgc::players_field.buffer.data());
        copy_field(g_state.username, sizeof(g_state.username), fgc::username_input_field_field.buffer.data());
    }
}
