#pragma once

#ifndef IMGUI_DEFINE_MATH_OPERATORS
#define IMGUI_DEFINE_MATH_OPERATORS
#endif

#include <imgui.h>
#include "generated_fonts.hpp"
#include "lazyui_runtime.hpp"

namespace figma_generated
{
    ImVec2 frame_size( );
    void render( );

    namespace controls
    {
        extern lazyui::switch_state enable;
        extern lazyui::switch_state boxes;
        extern lazyui::switch_state name_tags;
        extern lazyui::switch_state health;
        extern lazyui::switch_state armor;
        extern lazyui::switch_state range;
        extern lazyui::switch_state loadout;
        extern lazyui::switch_state edge_arrows;
        extern lazyui::switch_state spectators;
        extern lazyui::switch_state body;
        extern lazyui::switch_state outline;
        extern lazyui::switch_state highlight;
        extern lazyui::switch_state motion;
        extern lazyui::switch_state hit_fx;
        extern lazyui::combo_state control_50_0;
        extern lazyui::combo_state combo_players_dropdown_field;
        extern lazyui::selection_state< 5 > memory_app_window;
        extern lazyui::field_state example_field;
        extern lazyui::field_state username_input_field_field;
        extern lazyui::field_state password_input_field_field;
        extern lazyui::field_state players_field;
        extern lazyui::button_state baseline_discord_button;
        extern lazyui::button_state login_button;
    }
}
