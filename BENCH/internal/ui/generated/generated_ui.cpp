#include <lazy.h>

#include "generated_ui.hpp"
#include "generated_assets.hpp"
#include "generated_theme.hpp"
#include "lazyui_runtime.hpp"

#include <array>
#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <iterator>
#include <string>

namespace figma_generated
{
    namespace controls
    {
        using namespace lazyui;

        switch_state enable{ false, 0.f, 0.f };
        switch_state boxes{ false, 0.f, 0.f };
        switch_state name_tags{ false, 0.f, 0.f };
        switch_state health{ false, 0.f, 0.f };
        switch_state armor{ false, 0.f, 0.f };
        switch_state range{ false, 0.f, 0.f };
        switch_state loadout{ false, 0.f, 0.f };
        switch_state edge_arrows{ false, 0.f, 0.f };
        switch_state spectators{ false, 0.f, 0.f };
        switch_state body{ false, 0.f, 0.f };
        switch_state outline{ false, 0.f, 0.f };
        switch_state highlight{ false, 0.f, 0.f };
        switch_state motion{ false, 0.f, 0.f };
        switch_state hit_fx{ false, 0.f, 0.f };
        const char* const control_50_0_options[] = { "Player 1" };
        combo_state control_50_0{ };
        const char* const combo_players_dropdown_field_options[] = { "Player 1" };
        combo_state combo_players_dropdown_field{ };
        selection_state< 5 > memory_app_window{ 4, 0.f, 161.72f };
        const ImVec4 memory_app_window_slots[5] = {
            ImVec4{ 36.28f, 48.49f, 161.72f, 30.f },
            ImVec4{ 36.28f, 140.75f, 161.72f, 30.f },
            ImVec4{ 36.28f, 180.945f, 161.72f, 30.f },
            ImVec4{ 36.28f, 223.5473f, 161.72f, 30.f },
            ImVec4{ 36.28f, 304.f, 161.72f, 30.f }
        };
        field_state example_field{ };
        field_state username_input_field_field{ };
        field_state password_input_field_field{ };
        field_state players_field{ };
        button_state baseline_discord_button{ };
        button_state login_button{ };

        slider_state example_slider{ 0.5f, 0.5f, 0.f, false, false };
    }

    namespace
    {
        using namespace lazyui;
        using namespace controls;

        constexpr ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoBackground;

        struct embedded_image
        {
            const unsigned char* data;
            std::size_t size;
        };

        const embedded_image image_sources[] = {
            { assets::subtle_dark_interface_background_texture_bytes, assets::subtle_dark_interface_background_texture_bytes_size },
            { assets::sidebar_crown_logo_bytes, assets::sidebar_crown_logo_bytes_size },
            { assets::picture_detail_bytes, assets::picture_detail_bytes_size },
            { assets::picture_detail_2_bytes, assets::picture_detail_2_bytes_size },
            { assets::picture_detail_3_bytes, assets::picture_detail_3_bytes_size },
            { assets::picture_detail_4_bytes, assets::picture_detail_4_bytes_size },
            { assets::example_slider_filled_part_bytes, assets::example_slider_filled_part_bytes_size },
            { assets::picture_detail_5_bytes, assets::picture_detail_5_bytes_size },
            { assets::picture_detail_6_bytes, assets::picture_detail_6_bytes_size },
            { assets::picture_detail_7_bytes, assets::picture_detail_7_bytes_size },
            { assets::login_panel_dark_abstract_background_texture_bytes, assets::login_panel_dark_abstract_background_texture_bytes_size },
            { assets::login_crown_logo_bytes, assets::login_crown_logo_bytes_size }
        };

        std::array< c_image, std::size( image_sources ) > images;

        c_blureffect framework_blur_effect;

        void load_images( )
        {
            for ( std::size_t index = 0; index < images.size( ); ++index )
                if ( !images[index].ready( ) )
                    ( void )images[index].load( lazyui::app.device, image_sources[index].data, image_sources[index].size );
        }

        bool ensure_framework_blur( )
        {
            if ( framework_blur_effect.ready( ) && framework_blur_effect.matches_display( ImGui::GetIO( ).DisplaySize ) )
                return true;
            return framework_blur_effect.setup( lazyui::app.device, lazyui::app.device_context, lazyui::app.swap_chain );
        }

        namespace text
        {
            const text_glyph memory[] = {
                { 0x004D, 0.f, 14.53f }, { 0x0065, 13.975f, 14.53f }, { 0x006D, 22.91f, 14.53f }, { 0x006F, 36.599f, 14.53f },
                { 0x0072, 45.799f, 14.53f }, { 0x0079, 51.907f, 14.53f }
            };

            const text_glyph roblox[] = {
                { 0x0052, -0.004f, 8.81f }, { 0x006F, 5.976f, 8.81f }, { 0x0062, 11.366f, 8.81f }, { 0x006C, 16.705f, 8.81f },
                { 0x006F, 19.126f, 8.81f }, { 0x0078, 24.419f, 8.81f }
            };

            const text_glyph combat[] = {
                { 0x0043, -0.003f, 9.69f }, { 0x004F, 7.365f, 9.69f }, { 0x004D, 15.05f, 9.69f }, { 0x0042, 24.274f, 9.69f },
                { 0x0041, 30.866f, 9.69f }, { 0x0054, 38.141f, 9.69f }
            };

            const text_glyph aimbot[] = {
                { 0x0041, -0.001f, 11.14f }, { 0x0069, 8.153f, 11.14f }, { 0x006D, 11.05f, 11.14f }, { 0x0062, 21.264f, 11.14f },
                { 0x006F, 28.373f, 11.14f }, { 0x0074, 35.319f, 11.14f }
            };

            const text_glyph manipulation[] = {
                { 0x004D, -0.001f, 11.14f }, { 0x0061, 10.674f, 11.14f }, { 0x006E, 17.385f, 11.14f }, { 0x0069, 24.483f, 11.14f },
                { 0x0070, 27.56f, 11.14f }, { 0x0075, 34.849f, 11.14f }, { 0x006C, 41.947f, 11.14f }, { 0x0061, 45.025f, 11.14f },
                { 0x0074, 51.735f, 11.14f }, { 0x0069, 55.829f, 11.14f }, { 0x006F, 58.906f, 11.14f }, { 0x006E, 66.032f, 11.14f }
            };

            const text_glyph triggerbot[] = {
                { 0x0054, 0.004f, 11.14f }, { 0x0072, 7.512f, 11.14f }, { 0x0069, 11.959f, 11.14f }, { 0x0067, 14.857f, 11.14f },
                { 0x0067, 21.983f, 11.14f }, { 0x0065, 29.108f, 11.14f }, { 0x0072, 35.863f, 11.14f }, { 0x0062, 40.311f, 11.14f },
                { 0x006F, 47.42f, 11.14f }, { 0x0074, 54.366f, 11.14f }
            };

            const text_glyph general[] = {
                { 0x0047, 0.001f, 9.69f }, { 0x0045, 7.376f, 9.69f }, { 0x004E, 13.307f, 9.69f }, { 0x0045, 20.77f, 9.69f },
                { 0x0052, 26.701f, 9.69f }, { 0x0041, 33.08f, 9.69f }, { 0x004C, 40.07f, 9.69f }
            };

            const text_glyph visuals[] = {
                { 0x0056, 0.004f, 12.06f }, { 0x0069, 7.972f, 12.06f }, { 0x0073, 10.924f, 12.06f }, { 0x0075, 17.248f, 12.06f },
                { 0x0061, 24.28f, 12.06f }, { 0x006C, 30.94f, 12.06f }, { 0x0073, 34.24f, 12.06f }
            };

            const text_glyph username[] = {
                { 0x0055, -0.004f, 10.66f }, { 0x0073, 7.929f, 10.66f }, { 0x0065, 13.643f, 10.66f }, { 0x0072, 19.895f, 10.66f },
                { 0x006E, 23.938f, 10.66f }, { 0x0061, 30.346f, 10.66f }, { 0x006D, 36.382f, 10.66f }, { 0x0065, 45.942f, 10.66f }
            };

            const text_glyph lifetime[] = {
                { 0x004C, 0.003f, 9.28f }, { 0x0069, 4.943f, 9.28f }, { 0x0066, 7.032f, 9.28f }, { 0x0065, 9.985f, 9.28f },
                { 0x0074, 14.882f, 9.28f }, { 0x0069, 17.752f, 9.28f }, { 0x006D, 19.841f, 9.28f }, { 0x0065, 28.092f, 9.28f }
            };

            const text_glyph visuals_2[] = {
                { 0x0056, 0.f, 12.06f }, { 0x0069, 7.968f, 12.06f }, { 0x0073, 10.92f, 12.06f }, { 0x0075, 17.244f, 12.06f },
                { 0x0061, 24.276f, 12.06f }, { 0x006C, 30.936f, 12.06f }, { 0x0073, 34.236f, 12.06f }
            };

            const text_glyph players[] = {
                { 0x0050, -0.005f, 11.63f }, { 0x006C, 7.465f, 11.63f }, { 0x0061, 10.258f, 11.63f }, { 0x0079, 16.843f, 11.63f },
                { 0x0065, 23.515f, 11.63f }, { 0x0072, 30.334f, 11.63f }, { 0x0073, 34.744f, 11.63f }
            };

            const text_glyph world[] = {
                { 0x0057, -0.004f, 11.14f }, { 0x006F, 11.529f, 11.14f }, { 0x0072, 18.476f, 11.14f }, { 0x006C, 22.923f, 11.14f },
                { 0x0064, 25.82f, 11.14f }
            };

            const text_glyph main[] = {
                { 0x004D, 0.003f, 13.06f }, { 0x0061, 11.409f, 13.06f }, { 0x0069, 18.655f, 13.06f }, { 0x006E, 22.04f, 13.06f }
            };

            const text_glyph enable[] = {
                { 0x0045, 0.f, 11.14f }, { 0x006E, 7.055f, 11.14f }, { 0x0061, 14.093f, 11.14f }, { 0x0062, 20.743f, 11.14f },
                { 0x006C, 27.972f, 11.14f }, { 0x0065, 30.989f, 11.14f }
            };

            const text_glyph boxes[] = {
                { 0x0042, 0.001f, 11.56f }, { 0x006F, 8.177f, 11.56f }, { 0x0078, 14.628f, 11.56f }, { 0x0065, 21.298f, 11.56f },
                { 0x0073, 28.117f, 11.56f }
            };

            const text_glyph player[] = {
                { 0x0050, 0.003f, 13.07f }, { 0x006C, 8.265f, 13.07f }, { 0x0061, 11.73f, 13.07f }, { 0x0079, 18.51f, 13.07f },
                { 0x0065, 25.186f, 13.07f }, { 0x0072, 32.369f, 13.07f }
            };

            const text_glyph name_tags[] = {
                { 0x006E, 0.004f, 11.14f }, { 0x0061, 7.042f, 11.14f }, { 0x006D, 13.692f, 11.14f }, { 0x0065, 24.026f, 11.14f },
                { 0x0020, 30.901f, 11.14f }, { 0x0074, 34.087f, 11.14f }, { 0x0061, 38.121f, 11.14f }, { 0x0067, 44.772f, 11.14f },
                { 0x0073, 52.017f, 11.14f }
            };

            const text_glyph health[] = {
                { 0x0068, 0.002f, 11.14f }, { 0x0065, 7.13f, 11.14f }, { 0x0061, 14.095f, 11.14f }, { 0x006C, 20.835f, 11.14f },
                { 0x0074, 23.943f, 11.14f }, { 0x0068, 28.067f, 11.14f }
            };

            const text_glyph armor[] = {
                { 0x0061, 0.f, 11.14f }, { 0x0072, 6.531f, 11.14f }, { 0x006D, 10.978f, 11.14f }, { 0x006F, 21.192f, 11.14f },
                { 0x0072, 28.138f, 11.14f }
            };

            const text_glyph info[] = {
                { 0x0049, 0.002f, 12.11f }, { 0x006E, 3.582f, 12.11f }, { 0x0066, 11.35f, 12.11f }, { 0x006F, 16.328f, 12.11f }
            };

            const text_glyph range[] = {
                { 0x0072, 0.005f, 11.14f }, { 0x0061, 4.452f, 11.14f }, { 0x006E, 10.983f, 11.14f }, { 0x0067, 17.901f, 11.14f },
                { 0x0065, 25.026f, 11.14f }
            };

            const text_glyph loadout[] = {
                { 0x006C, 0.f, 11.14f }, { 0x006F, 3.007f, 11.14f }, { 0x0061, 10.063f, 11.14f }, { 0x0064, 16.704f, 11.14f },
                { 0x006F, 23.923f, 11.14f }, { 0x0075, 30.979f, 11.14f }, { 0x0074, 38.007f, 11.14f }
            };

            const text_glyph edge_arrows[] = {
                { 0x0065, 0.001f, 11.62f }, { 0x0064, 6.8f, 11.62f }, { 0x0067, 13.968f, 11.62f }, { 0x0065, 21.153f, 11.62f },
                { 0x0020, 27.952f, 11.62f }, { 0x0061, 30.901f, 11.62f }, { 0x0072, 37.466f, 11.62f }, { 0x0072, 41.856f, 11.62f },
                { 0x006F, 46.247f, 11.62f }, { 0x0077, 53.245f, 11.62f }, { 0x0073, 62.944f, 11.62f }
            };

            const text_glyph extras[] = {
                { 0x0045, 0.003f, 12.11f }, { 0x0078, 7.426f, 12.11f }, { 0x0074, 14.507f, 12.11f }, { 0x0072, 18.915f, 12.11f },
                { 0x0061, 23.835f, 12.11f }, { 0x0073, 30.922f, 12.11f }
            };

            const text_glyph spectators[] = {
                { 0x0073, -0.004f, 11.14f }, { 0x0070, 6.381f, 11.14f }, { 0x0065, 13.336f, 11.14f }, { 0x0063, 19.973f, 11.14f },
                { 0x0074, 26.447f, 11.14f }, { 0x0061, 30.653f, 11.14f }, { 0x0074, 37.332f, 11.14f }, { 0x006F, 41.397f, 11.14f },
                { 0x0072, 48.416f, 11.14f }, { 0x0073, 52.868f, 11.14f }
            };

            const text_glyph other[] = {
                { 0x004F, -0.002f, 12.11f }, { 0x0074, 9.605f, 12.11f }, { 0x0068, 14.018f, 12.11f }, { 0x0065, 21.672f, 12.11f },
                { 0x0072, 29.063f, 12.11f }
            };

            const text_glyph example[] = {
                { 0x0045, 0.003f, 11.14f }, { 0x0078, 6.937f, 11.14f }, { 0x0061, 13.344f, 11.14f }, { 0x006D, 19.875f, 11.14f },
                { 0x0070, 30.089f, 11.14f }, { 0x006C, 37.198f, 11.14f }, { 0x0065, 40.095f, 11.14f }
            };

            const text_glyph text_50_0[] = {
                { 0x0035, -0.002f, 10.67f }, { 0x0030, 6.864f, 10.67f }, { 0x002E, 13.73f, 10.67f }, { 0x0030, 17.255f, 10.67f }
            };

            const text_glyph player_1[] = {
                { 0x0050, -0.004f, 10.66f }, { 0x006C, 6.954f, 10.66f }, { 0x0061, 9.625f, 10.66f }, { 0x0079, 15.772f, 10.66f },
                { 0x0065, 21.999f, 10.66f }, { 0x0072, 28.361f, 10.66f }, { 0x0020, 32.515f, 10.66f }, { 0x0031, 35.347f, 10.66f }
            };

            const text_glyph target[] = {
                { 0x0054, -0.005f, 11.14f }, { 0x0061, 7.683f, 11.14f }, { 0x0072, 14.393f, 11.14f }, { 0x0067, 19.02f, 11.14f },
                { 0x0065, 26.326f, 11.14f }, { 0x0074, 33.261f, 11.14f }
            };

            const text_glyph player_1_2[] = {
                { 0x0050, 0.002f, 10.65f }, { 0x006C, 6.91f, 10.65f }, { 0x0061, 9.531f, 10.65f }, { 0x0079, 15.628f, 10.65f },
                { 0x0065, 21.805f, 10.65f }, { 0x0072, 28.117f, 10.65f }, { 0x0020, 32.221f, 10.65f }, { 0x0031, 35.003f, 10.65f }
            };

            const text_glyph players_2[] = {
                { 0x0050, -0.004f, 11.63f }, { 0x006C, 7.465f, 11.63f }, { 0x0061, 10.259f, 11.63f }, { 0x0079, 16.843f, 11.63f },
                { 0x0065, 23.516f, 11.63f }, { 0x0072, 30.334f, 11.63f }, { 0x0073, 34.745f, 11.63f }
            };

            const text_glyph example_2[] = {
                { 0x0045, 0.005f, 10.66f }, { 0x0078, 6.438f, 10.66f }, { 0x0061, 12.366f, 10.66f }, { 0x006D, 18.413f, 10.66f },
                { 0x0070, 27.983f, 10.66f }, { 0x006C, 34.583f, 10.66f }, { 0x0065, 37.154f, 10.66f }
            };

            const text_glyph enter_text[] = {
                { 0x0045, -0.001f, 10.66f }, { 0x006E, 6.462f, 10.66f }, { 0x0074, 12.91f, 10.66f }, { 0x0065, 16.483f, 10.66f },
                { 0x0072, 22.775f, 10.66f }, { 0x0020, 26.859f, 10.66f }, { 0x0074, 29.621f, 10.66f }, { 0x0065, 33.195f, 10.66f },
                { 0x0078, 39.486f, 10.66f }, { 0x0074, 45.445f, 10.66f }
            };

            const text_glyph visuals_3[] = {
                { 0x0056, -0.004f, 12.56f }, { 0x0069, 8.546f, 12.56f }, { 0x0073, 11.783f, 12.56f }, { 0x0075, 18.571f, 12.56f },
                { 0x0061, 26.033f, 12.56f }, { 0x006C, 33.158f, 12.56f }, { 0x0073, 36.771f, 12.56f }
            };

            const text_glyph body[] = {
                { 0x0062, -0.001f, 11.14f }, { 0x006F, 7.108f, 11.14f }, { 0x0064, 14.054f, 11.14f }, { 0x0079, 21.163f, 11.14f }
            };

            const text_glyph outline[] = {
                { 0x006F, -0.004f, 11.63f }, { 0x0075, 7.075f, 11.63f }, { 0x0074, 14.123f, 11.63f }, { 0x006C, 18.037f, 11.63f },
                { 0x0069, 20.891f, 11.63f }, { 0x006E, 23.744f, 11.63f }, { 0x0065, 30.793f, 11.63f }
            };

            const text_glyph highlight[] = {
                { 0x0068, 0.003f, 11.14f }, { 0x0069, 6.921f, 11.14f }, { 0x0067, 9.818f, 11.14f }, { 0x0068, 16.944f, 11.14f },
                { 0x006C, 23.862f, 11.14f }, { 0x0069, 26.759f, 11.14f }, { 0x0067, 29.657f, 11.14f }, { 0x0068, 36.782f, 11.14f },
                { 0x0074, 43.7f, 11.14f }
            };

            const text_glyph effects[] = {
                { 0x0045, 0.003f, 12.11f }, { 0x0066, 7.366f, 12.11f }, { 0x0066, 12.11f, 12.11f }, { 0x0065, 16.855f, 12.11f },
                { 0x0063, 24.071f, 12.11f }, { 0x0074, 31.196f, 12.11f }, { 0x0073, 35.543f, 12.11f }
            };

            const text_glyph motion[] = {
                { 0x006D, -0.003f, 11.14f }, { 0x006F, 10.212f, 11.14f }, { 0x0074, 17.158f, 11.14f }, { 0x0069, 21.071f, 11.14f },
                { 0x006F, 23.969f, 11.14f }, { 0x006E, 30.915f, 11.14f }
            };

            const text_glyph hit_fx[] = {
                { 0x0068, 0.005f, 11.14f }, { 0x0069, 6.923f, 11.14f }, { 0x0074, 9.82f, 11.14f }, { 0x0020, 13.734f, 11.14f },
                { 0x0066, 16.8f, 11.14f }, { 0x0078, 21.163f, 11.14f }
            };

            const text_glyph memory_2[] = {
                { 0x004D, -0.004f, 18.41f }, { 0x0065, 17.837f, 18.41f }, { 0x006D, 29.295f, 18.41f }, { 0x006F, 46.775f, 18.41f },
                { 0x0072, 58.567f, 18.41f }, { 0x0079, 66.444f, 18.41f }
            };

            const text_glyph loader[] = {
                { 0x004C, 0.004f, 11.63f }, { 0x006F, 6.339f, 11.63f }, { 0x0061, 13.137f, 11.63f }, { 0x0064, 19.502f, 11.63f },
                { 0x0065, 26.47f, 11.63f }, { 0x0072, 33.069f, 11.63f }
            };

            const text_glyph username_2[] = {
                { 0x0055, -0.004f, 10.65f }, { 0x0073, 7.978f, 10.65f }, { 0x0065, 13.743f, 10.65f }, { 0x0072, 20.044f, 10.65f },
                { 0x006E, 24.138f, 10.65f }, { 0x0061, 30.595f, 10.65f }, { 0x006D, 36.682f, 10.65f }, { 0x0065, 46.292f, 10.65f }
            };

            const text_glyph password[] = {
                { 0x0050, -0.001f, 10.65f }, { 0x0061, 6.827f, 10.65f }, { 0x0073, 12.843f, 10.65f }, { 0x0073, 18.538f, 10.65f },
                { 0x0077, 24.232f, 10.65f }, { 0x006F, 33.122f, 10.65f }, { 0x0072, 39.536f, 10.65f }, { 0x0064, 43.56f, 10.65f }
            };

            const text_glyph login[] = {
                { 0x004C, 0.f, 10.66f }, { 0x006F, 6.22f, 10.66f }, { 0x0067, 12.864f, 10.66f }, { 0x0069, 19.68f, 10.66f },
                { 0x006E, 22.452f, 10.66f }
            };
        }

        bool g_authenticated = false;
        float g_backdrop_alpha = 1.f;
        std::string g_login_status;
        bool g_login_status_is_error = false;
        double g_login_status_until = 0.0;

        void set_login_status( const std::string& text, bool is_error )
        {
            g_login_status = text;
            g_login_status_is_error = is_error;
            g_login_status_until = ImGui::GetTime( ) + 3.5;
        }

        bool iequals( const std::string& a, const char* b )
        {
            std::size_t n = std::strlen( b );
            if ( a.size( ) != n ) return false;
            for ( std::size_t i = 0; i < n; ++i )
                if ( std::tolower( ( unsigned char )a[i] ) != std::tolower( ( unsigned char )b[i] ) )
                    return false;
            return true;
        }

        std::string field_text( const lazyui::field_state& f )
        {
            const char* p = f.buffer.data( );
            std::size_t n = 0;
            while ( n < f.buffer.size( ) && p[n] ) ++n;
            return std::string( p, n );
        }

        void try_login( )
        {
            std::string user = field_text( controls::username_input_field_field );
            std::string pass = field_text( controls::password_input_field_field );
            if ( user.empty( ) )        { set_login_status( "Enter a username", true ); return; }
            if ( pass.empty( ) )        { set_login_status( "Enter a password", true ); return; }
            if ( !iequals( user, "Glitch" ) || pass != "Glitch" )
            {
                set_login_status( "Invalid credentials", true );
                return;
            }
            set_login_status( "Welcome, Glitch", false );
            g_authenticated = true;

            controls::memory_app_window.selected = 3;
        }

        constexpr float kLoginCenterDx = -439.5f;
        constexpr float kLoginCenterDy =  140.5f;

        ImVec2 login_origin_offset( )
        {
            return g_authenticated ? ImVec2{ 0.f, 0.f }
                                   : ImVec2{ kLoginCenterDx, kLoginCenterDy };
        }

        void update_controls( ImVec2 origin )
        {
            begin_pointer_frame( );

            if ( !g_authenticated )
            {
                controls::memory_app_window.selected = 4;
                controls::memory_app_window.amount[4]
                    = animate( controls::memory_app_window.amount[4], 1.f, 10.f );
                for ( int i = 0; i < 4; ++i )
                {
                    controls::memory_app_window.amount[i]
                        = animate( controls::memory_app_window.amount[i], 0.f, 12.f );
                    controls::memory_app_window.hover[i] = 0.f;
                }

                const ImVec2 login_org = origin + login_origin_offset( );
                update_button( login_button,
                    login_org + ImVec2{ 941.f, 269.f },
                    login_org + ImVec2{ 1337.f, 301.f } );
                if ( login_button.clicked ) try_login( );

                const bool user_focus = username_input_field_field.focus > 0.5f;
                const bool pass_focus = password_input_field_field.focus > 0.5f;
                if ( ( user_focus || pass_focus )
                    && ImGui::IsKeyPressed( ImGuiKey_Enter, false ) )
                    try_login( );
                update_window_drag( pointer.claimed || pointer.popup_open, false );
                return;
            }

            update_switch( enable, origin + ImVec2{ 228.07f, 165.f }, origin + ImVec2{ 527.4f, 193.f } );
            update_switch( boxes, origin + ImVec2{ 227.97f, 206.f }, origin + ImVec2{ 527.39f, 234.f } );
            update_switch( name_tags, origin + ImVec2{ 228.01f, 311.f }, origin + ImVec2{ 528.f, 339.f } );
            update_switch( health, origin + ImVec2{ 227.99f, 352.f }, origin + ImVec2{ 528.f, 380.f } );
            update_switch( armor, origin + ImVec2{ 227.96f, 393.f }, origin + ImVec2{ 527.4f, 421.f } );
            update_switch( range, origin + ImVec2{ 228.02f, 498.f }, origin + ImVec2{ 528.f, 526.f } );
            update_switch( loadout, origin + ImVec2{ 228.01f, 539.f }, origin + ImVec2{ 527.41f, 567.f } );
            update_switch( edge_arrows, origin + ImVec2{ 227.92f, 580.f }, origin + ImVec2{ 528.f, 608.f } );
            update_switch( spectators, origin + ImVec2{ 228.23f, 685.f }, origin + ImVec2{ 528.f, 713.f } );
            update_switch( body, origin + ImVec2{ 567.95f, 449.f }, origin + ImVec2{ 867.46f, 477.f } );
            update_switch( outline, origin + ImVec2{ 567.99f, 490.f }, origin + ImVec2{ 868.f, 518.f } );
            update_switch( highlight, origin + ImVec2{ 568.16f, 531.f }, origin + ImVec2{ 867.4f, 559.f } );
            update_switch( motion, origin + ImVec2{ 568.07f, 636.f }, origin + ImVec2{ 867.34f, 664.f } );
            update_switch( hit_fx, origin + ImVec2{ 567.98f, 677.f }, origin + ImVec2{ 867.39f, 705.f } );

            update_slider( example_slider,
                origin + ImVec2{ 637.f, 178.31f },
                origin + ImVec2{ 791.f, 184.f },
                origin + ImVec2{ 637.f, 170.f },
                origin + ImVec2{ 791.f, 192.f } );
            update_combo( control_50_0, origin + ImVec2{ 716.f, 209.f }, origin + ImVec2{ 864.f, 241.f }, static_cast< int >( IM_ARRAYSIZE( control_50_0_options ) ) );
            update_combo( combo_players_dropdown_field, origin + ImVec2{ 716.f, 253.f }, origin + ImVec2{ 864.f, 285.f }, static_cast< int >( IM_ARRAYSIZE( combo_players_dropdown_field_options ) ) );
            update_selection( memory_app_window, memory_app_window_slots, origin, true, 304.f, 161.72f );
            ( void )update_button( baseline_discord_button, origin + ImVec2{ 41.59f, 675.54f }, origin + ImVec2{ 64.46f, 698.46f } );

            if ( memory_app_window.selected == 4 )
            {
                ( void )update_button( login_button, origin + ImVec2{ 941.f, 269.f }, origin + ImVec2{ 1337.f, 301.f } );
            }
        }

        void draw_sidebar( ImDrawList* draw, ImVec2 origin )
        {
            add_rounded_rect_filled( draw, origin + ImVec2{ 23.f, 35.f }, origin + ImVec2{ 891.f, 716.f }, corner_radii{ 13.f, 13.f, 13.f, 13.f }, theme::fill_09090b );
            draw_image( draw, 0, origin + ImVec2{ 206.f, 95.f }, origin + ImVec2{ 891.f, 716.f }, ImVec2{ 0.f, 0.f }, ImVec2{ 1.f, 1.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, IM_COL32_WHITE );
            add_rounded_rect_filled( draw, origin + ImVec2{ 23.f, 35.f }, origin + ImVec2{ 206.f, 716.f }, corner_radii{ 12.f, 12.f, 12.f, 12.f }, theme::fill_09090a );
            add_rounded_rect_filled( draw, origin + ImVec2{ 205.f, 36.f }, origin + ImVec2{ 206.f, 715.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_09090a );
            add_rounded_rect_filled( draw, origin + ImVec2{ 206.f, 35.f }, origin + ImVec2{ 891.f, 95.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_0a0a0b );
            add_rounded_rect_filled( draw, origin + ImVec2{ 206.f, 94.f }, origin + ImVec2{ 891.f, 95.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_0a0a0b );
            draw_image( draw, 1, origin + ImVec2{ 49.f, 56.f }, origin + ImVec2{ 88.f, 81.f }, ImVec2{ 0.f, 0.f }, ImVec2{ 1.f, 1.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, IM_COL32_WHITE );
            add_rounded_rect_filled( draw, origin + ImVec2{ 36.28f, 48.49f }, origin + ImVec2{ 198.f, 78.49f }, corner_radii{ 7.f, 7.f, 7.f, 7.f }, fade( theme::fill_111112, ImMax( memory_app_window.amount[0], memory_app_window.hover[0] * 0.4f ) ) );
            draw_glyph_run( draw, text_fonts::inter_700_15, origin + ImVec2{ 103.03f, 53.51f }, mix_color( mix_color( theme::text_82828b, theme::color_f0f0f5, memory_app_window.amount[0] ), theme::color_f0f0f5, memory_app_window.hover[0] * ( 1.f - memory_app_window.amount[0] ) ), text::memory );
            draw_glyph_run( draw, text_fonts::roboto_500_9_5, origin + ImVec2{ 102.95f, 73.36f }, theme::color_64646d, text::roblox );
            draw_glyph_run( draw, text_fonts::inter_600_10, origin + ImVec2{ 40.77f, 119.32f }, theme::text_5a5a63, text::combat );
            add_rounded_rect_filled( draw, origin + ImVec2{ 36.28f, 140.75f }, origin + ImVec2{ 198.f, 170.75f }, corner_radii{ 7.f, 7.f, 7.f, 7.f }, fade( theme::fill_111112, ImMax( memory_app_window.amount[1], memory_app_window.hover[1] * 0.4f ) ) );
            draw_generated_icon( draw, origin + ImVec2{ 45.78f, 147.75f }, mix_color( mix_color( theme::color_64646d, theme::icon_ba91fd, memory_app_window.amount[1] ), theme::icon_ba91fd, memory_app_window.hover[1] * ( 1.f - memory_app_window.amount[1] ) ), icons::target_fill_glyph );
            draw_glyph_run( draw, text_fonts::inter_500_11_5, origin + ImVec2{ 73.89f, 149.83f }, mix_color( mix_color( theme::text_82828b, theme::color_f0f0f5, memory_app_window.amount[1] ), theme::color_f0f0f5, memory_app_window.hover[1] * ( 1.f - memory_app_window.amount[1] ) ), text::aimbot );
            add_rounded_rect_filled( draw, origin + ImVec2{ 36.28f, 180.945f }, origin + ImVec2{ 198.f, 210.945f }, corner_radii{ 7.f, 7.f, 7.f, 7.f }, fade( theme::fill_111112, ImMax( memory_app_window.amount[2], memory_app_window.hover[2] * 0.4f ) ) );
            draw_generated_icon( draw, origin + ImVec2{ 44.05f, 186.17f }, mix_color( mix_color( theme::icon_66666f, theme::icon_ba91fd, memory_app_window.amount[2] ), theme::icon_ba91fd, memory_app_window.hover[2] * ( 1.f - memory_app_window.amount[2] ) ), icons::sharp_edit_glyph );
            draw_glyph_run( draw, text_fonts::inter_500_11_5, origin + ImVec2{ 74.04f, 190.88f }, mix_color( mix_color( theme::text_82828b, theme::color_f0f0f5, memory_app_window.amount[2] ), theme::color_f0f0f5, memory_app_window.hover[2] * ( 1.f - memory_app_window.amount[2] ) ), text::manipulation );
            add_rounded_rect_filled( draw, origin + ImVec2{ 36.28f, 223.5473f }, origin + ImVec2{ 198.f, 253.5473f }, corner_radii{ 7.f, 7.f, 7.f, 7.f }, fade( theme::fill_111112, ImMax( memory_app_window.amount[3], memory_app_window.hover[3] * 0.4f ) ) );
            draw_generated_icon( draw, origin + ImVec2{ 44.67f, 231.35f }, mix_color( mix_color( theme::icon_66666f, theme::icon_ba91fd, memory_app_window.amount[3] ), theme::icon_ba91fd, memory_app_window.hover[3] * ( 1.f - memory_app_window.amount[3] ) ), icons::baseline_mouse_glyph );
            draw_glyph_run( draw, text_fonts::inter_500_11_5, origin + ImVec2{ 73.91f, 231.83f }, mix_color( mix_color( theme::text_82828b, theme::color_f0f0f5, memory_app_window.amount[3] ), theme::color_f0f0f5, memory_app_window.hover[3] * ( 1.f - memory_app_window.amount[3] ) ), text::triggerbot );
            draw_glyph_run( draw, text_fonts::inter_500_10, origin + ImVec2{ 40.92f, 277.32f }, theme::text_5a5a63, text::general );
            add_rounded_rect_filled( draw, origin + ImVec2{ 36.28f, 304.f }, origin + ImVec2{ 198.f, 334.f }, corner_radii{ 7.f, 7.f, 7.f, 7.f }, fade( theme::fill_111112, ImMax( memory_app_window.amount[4], memory_app_window.hover[4] * 0.4f ) ) );
            draw_generated_icon( draw, origin + ImVec2{ 46.52f, 306.85f }, mix_color( theme::color_64646d, theme::icon_ba91fd, memory_app_window.amount[4] ), icons::view_filled_glyph );
            draw_glyph_run( draw, text_fonts::geist_500_12, origin + ImVec2{ 73.86f, 306.87f }, mix_color( theme::text_82828b, theme::color_f0f0f5, memory_app_window.amount[4] ), text::visuals );
            add_rounded_rect_filled( draw, origin + ImVec2{ 22.36f, 659.f }, origin + ImVec2{ 207.f, 660.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_1c1c20 );
            add_rounded_rect_filled( draw, origin + ImVec2{ 41.59f, 675.54f }, origin + ImVec2{ 64.46f, 698.46f }, corner_radii{ 11.435f, 11.435f, 11.435f, 11.435f }, mix_color( mix_color( theme::fill_5865f2, theme::fill_6470f3, baseline_discord_button.hover ), theme::fill_4d59d5, baseline_discord_button.press ) );
            draw_generated_icon( draw, origin + ImVec2{ 44.78f, 679.32f }, theme::color_ffffff, icons::baseline_discord_glyph );
            draw_glyph_run( draw, text_fonts::inter_500_11, origin + ImVec2{ 73.99f, 674.41f }, theme::text_e0e0e4, text::username );
            draw_glyph_run( draw, text_fonts::roboto_500_10, origin + ImVec2{ 73.96f, 687.97f }, theme::text_5a5a62, text::lifetime );
            draw_generated_icon( draw, origin + ImVec2{ 172.56f, 679.58f }, theme::icon_73737d, icons::gear_glyph );
            draw_generated_icon( draw, origin + ImVec2{ 223.52f, 57.84f }, mix_color( mix_color( theme::color_64646d, theme::icon_ba91fd, memory_app_window.amount[0] ), theme::icon_ba91fd, memory_app_window.hover[0] * ( 1.f - memory_app_window.amount[0] ) ), icons::view_filled_glyph );
            draw_glyph_run( draw, text_fonts::geist_500_12, origin + ImVec2{ 247.87f, 57.87f }, theme::color_f0f0f5, text::visuals_2 );
            draw_generated_icon( draw, origin + ImVec2{ 299.98f, 58.92f }, theme::icon_6f6f79, icons::chevron_right_glyph );
            draw_generated_icon( draw, origin + ImVec2{ 329.29f, 59.36f }, theme::icon_ba91fd, icons::users_glyph );
            draw_glyph_run( draw, text_fonts::inter_500_12, origin + ImVec2{ 354.04f, 58.47f }, theme::color_f0f0f5, text::players );
            draw_generated_icon( draw, origin + ImVec2{ 423.73f, 57.83f }, theme::icon_94949e, icons::world_2_fill_glyph );
            draw_glyph_run( draw, text_fonts::inter_500_11_5, origin + ImVec2{ 446.11f, 58.86f }, theme::text_6e6e78, text::world );
            draw_generated_icon( draw, origin + ImVec2{ 862.2f, 58.31f }, theme::icon_92929b, icons::search_glyph );
            add_rounded_rect_filled( draw, origin + ImVec2{ 214.f, 115.f }, origin + ImVec2{ 542.f, 248.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::color_0b0b0d );
            add_rounded_rect_filled( draw, origin + ImVec2{ 215.f, 158.f }, origin + ImVec2{ 541.f, 159.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_0f0f11 );
            draw_generated_icon( draw, origin + ImVec2{ 232.21f, 130.44f }, theme::icon_a17edb, icons::sliders_glyph );
            draw_glyph_run( draw, text_fonts::geist_600_13, origin + ImVec2{ 253.76f, 128.66f }, theme::text_dfdfe4, text::main );
            draw_glyph_run( draw, text_fonts::inter_500_11_5, origin + ImVec2{ 232.07f, 172.87f }, theme::color_f0f0f5, text::enable );
            draw_generated_icon( draw, origin + ImVec2{ 468.03f, 173.74f }, theme::color_f0f0f5, icons::dots_glyph );
            add_rounded_rect_filled( draw, origin + ImVec2{ 488.f, 169.f }, origin + ImVec2{ 523.4f, 189.f }, corner_radii{ 7.66f, 7.66f, 7.66f, 7.66f }, mix_color( theme::fill_101013, theme::fill_b990fc, enable.anim ) );
            add_ellipse_filled( draw, origin + ImVec2{ 498.f + 15.4f * enable.anim, 179.f }, ImVec2{ 6.77f, 6.77f }, theme::fill_f4f4f7 );
            draw_image( draw, 2, origin + ImVec2{ 489.f, 170.f }, origin + ImVec2{ 507.f, 188.f }, ImVec2{ 0.f, 0.f }, ImVec2{ 1.f, 1.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, IM_COL32_WHITE );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 488.5f, 169.5f }, origin + ImVec2{ 522.9f, 188.5f }, corner_radii{ 7.16f, 7.16f, 7.16f, 7.16f }, mix_color( theme::border_1a1a1d, theme::border_3b334c, enable.anim ), 1.f );
            add_rounded_rect_filled( draw, origin + ImVec2{ 231.f, 200.f }, origin + ImVec2{ 525.f, 201.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_111113 );
            draw_glyph_run( draw, text_fonts::geist_500_11_5, origin + ImVec2{ 231.97f, 213.33f }, theme::color_f0f0f5, text::boxes );
            add_rounded_rect_filled( draw, origin + ImVec2{ 450.f, 213.f }, origin + ImVec2{ 464.f, 227.f }, corner_radii{ 5.f, 5.f, 5.f, 5.f }, theme::fill_ba91fc );
            draw_generated_icon( draw, origin + ImVec2{ 467.9f, 212.25f }, theme::icon_e6e6eb, icons::right_fill_glyph );
            add_rounded_rect_filled( draw, origin + ImVec2{ 488.f, 210.f }, origin + ImVec2{ 523.39f, 230.f }, corner_radii{ 8.f, 8.f, 8.f, 8.f }, mix_color( theme::fill_101013, theme::fill_b990fc, boxes.anim ) );
            add_ellipse_filled( draw, origin + ImVec2{ 498.f + 15.39f * boxes.anim, 220.f }, ImVec2{ 6.77f, 6.77f }, theme::fill_f4f4f7 );
            draw_image( draw, 3, origin + ImVec2{ 489.f, 211.f }, origin + ImVec2{ 507.f, 229.f }, ImVec2{ 0.f, 0.f }, ImVec2{ 1.f, 1.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, IM_COL32_WHITE );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 488.5f, 210.5f }, origin + ImVec2{ 522.89f, 229.5f }, corner_radii{ 7.5f, 7.5f, 7.5f, 7.5f }, mix_color( theme::border_1a1a1d, theme::border_3b334c, boxes.anim ), 1.f );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 214.5f, 115.5f }, origin + ImVec2{ 541.5f, 247.5f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::border_161619, 1.f );
            add_rounded_rect_filled( draw, origin + ImVec2{ 214.f, 261.f }, origin + ImVec2{ 542.f, 434.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_0b0b0c );
            add_rounded_rect_filled( draw, origin + ImVec2{ 214.f, 305.f }, origin + ImVec2{ 541.f, 306.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_111114 );
            draw_generated_icon( draw, origin + ImVec2{ 231.99f, 276.29f }, theme::icon_ba91fd, icons::users_2_glyph );
            draw_glyph_run( draw, text_fonts::geist_600_13, origin + ImVec2{ 258.78f, 274.79f }, theme::text_e5e5ea, text::player );
            draw_glyph_run( draw, text_fonts::inter_500_11_5, origin + ImVec2{ 232.01f, 318.84f }, theme::color_f0f0f5, text::name_tags );
            add_rounded_rect_filled( draw, origin + ImVec2{ 488.f, 315.f }, origin + ImVec2{ 524.f, 335.f }, corner_radii{ 10.f, 10.f, 10.f, 10.f }, mix_color( theme::fill_101013, theme::fill_b990fc, name_tags.anim ) );
            add_ellipse_filled( draw, origin + ImVec2{ 497.835f + 16.33f * name_tags.anim, 325.11f }, ImVec2{ 6.835f, 6.89f }, theme::fill_f5f5f8 );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 488.5f, 315.5f }, origin + ImVec2{ 523.5f, 334.5f }, corner_radii{ 9.5f, 9.5f, 9.5f, 9.5f }, mix_color( theme::border_1a1a1d, theme::border_3b334c, name_tags.anim ), 1.f );
            add_rounded_rect_filled( draw, origin + ImVec2{ 231.f, 346.f }, origin + ImVec2{ 525.f, 347.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_101013 );
            draw_glyph_run( draw, text_fonts::inter_500_11_5, origin + ImVec2{ 231.99f, 359.87f }, theme::color_f0f0f5, text::health );
            add_rounded_rect_filled( draw, origin + ImVec2{ 488.f, 356.f }, origin + ImVec2{ 524.f, 376.f }, corner_radii{ 10.f, 10.f, 10.f, 10.f }, mix_color( theme::fill_101013, theme::fill_b990fc, health.anim ) );
            add_ellipse_filled( draw, origin + ImVec2{ 497.835f + 16.33f * health.anim, 366.11f }, ImVec2{ 6.835f, 6.89f }, theme::fill_f5f5f8 );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 488.5f, 356.5f }, origin + ImVec2{ 523.5f, 375.5f }, corner_radii{ 9.5f, 9.5f, 9.5f, 9.5f }, mix_color( theme::border_1a1a1d, theme::border_3b334c, health.anim ), 1.f );
            add_rounded_rect_filled( draw, origin + ImVec2{ 231.f, 387.f }, origin + ImVec2{ 525.f, 388.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_101012 );
            draw_glyph_run( draw, text_fonts::inter_500_11_5, origin + ImVec2{ 231.96f, 400.87f }, theme::color_f0f0f5, text::armor );
            add_rounded_rect_filled( draw, origin + ImVec2{ 488.f, 397.f }, origin + ImVec2{ 523.4f, 417.f }, corner_radii{ 8.f, 8.f, 8.f, 8.f }, mix_color( theme::fill_101013, theme::fill_b990fc, armor.anim ) );
            add_ellipse_filled( draw, origin + ImVec2{ 498.f + 15.4f * armor.anim, 407.f }, ImVec2{ 6.77f, 6.77f }, theme::fill_f4f4f7 );
            draw_image( draw, 4, origin + ImVec2{ 489.f, 398.f }, origin + ImVec2{ 507.f, 416.f }, ImVec2{ 0.f, 0.f }, ImVec2{ 1.f, 1.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, IM_COL32_WHITE );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 488.5f, 397.5f }, origin + ImVec2{ 522.9f, 416.5f }, corner_radii{ 7.5f, 7.5f, 7.5f, 7.5f }, mix_color( theme::border_1a1a1d, theme::border_3b334c, armor.anim ), 1.f );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 214.5f, 261.5f }, origin + ImVec2{ 541.5f, 433.5f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::border_141417, 1.f );
            add_rounded_rect_filled( draw, origin + ImVec2{ 214.f, 492.f }, origin + ImVec2{ 542.f, 621.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::color_0c0c0d );
            add_rounded_rect_filled( draw, origin + ImVec2{ 214.78f, 492.f }, origin + ImVec2{ 541.f, 493.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_131316 );
            draw_generated_icon( draw, origin + ImVec2{ 229.58f, 459.22f }, theme::icon_ba91fd, icons::gamepad_bold_glyph );
            draw_glyph_run( draw, text_fonts::inter_600_12_5, origin + ImVec2{ 258.85f, 462.63f }, theme::text_dfdfe4, text::info );
            draw_glyph_run( draw, text_fonts::inter_500_11_5, origin + ImVec2{ 232.02f, 505.86f }, theme::color_f0f0f5, text::range );
            add_rounded_rect_filled( draw, origin + ImVec2{ 488.f, 502.f }, origin + ImVec2{ 524.f, 522.f }, corner_radii{ 10.f, 10.f, 10.f, 10.f }, mix_color( theme::fill_101013, theme::fill_b990fc, range.anim ) );
            add_ellipse_filled( draw, origin + ImVec2{ 497.835f + 16.33f * range.anim, 512.11f }, ImVec2{ 6.835f, 6.89f }, theme::fill_f5f5f8 );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 488.5f, 502.5f }, origin + ImVec2{ 523.5f, 521.5f }, corner_radii{ 9.5f, 9.5f, 9.5f, 9.5f }, mix_color( theme::border_1a1a1d, theme::border_3b334c, range.anim ), 1.f );
            add_rounded_rect_filled( draw, origin + ImVec2{ 231.f, 534.f }, origin + ImVec2{ 525.f, 535.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::color_0c0c0d );
            draw_glyph_run( draw, text_fonts::inter_500_11_5, origin + ImVec2{ 232.01f, 546.87f }, theme::color_f0f0f5, text::loadout );
            add_rounded_rect_filled( draw, origin + ImVec2{ 488.f, 543.f }, origin + ImVec2{ 523.41f, 563.f }, corner_radii{ 7.7f, 7.7f, 7.7f, 7.7f }, mix_color( theme::fill_101013, theme::fill_b990fc, loadout.anim ) );
            add_ellipse_filled( draw, origin + ImVec2{ 498.f + 15.41f * loadout.anim, 553.f }, ImVec2{ 6.77f, 6.77f }, theme::fill_f4f4f7 );
            draw_image( draw, 5, origin + ImVec2{ 489.f, 544.f }, origin + ImVec2{ 507.f, 562.f }, ImVec2{ 0.f, 0.f }, ImVec2{ 1.f, 1.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, IM_COL32_WHITE );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 488.5f, 543.5f }, origin + ImVec2{ 522.91f, 562.5f }, corner_radii{ 7.2f, 7.2f, 7.2f, 7.2f }, mix_color( theme::border_1a1a1d, theme::border_3b334c, loadout.anim ), 1.f );
            add_rounded_rect_filled( draw, origin + ImVec2{ 231.f, 575.f }, origin + ImVec2{ 525.f, 576.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_0b0b0c );
            draw_glyph_run( draw, text_fonts::inter_500_12, origin + ImVec2{ 231.92f, 587.5f }, mix_color( theme::color_f0f0f5, theme::color_dedee3, ImMax( edge_arrows.anim, edge_arrows.hover * 0.35f ) ), text::edge_arrows );
            add_rounded_rect_filled( draw, origin + ImVec2{ 488.f, 584.f }, origin + ImVec2{ 524.f, 604.f }, corner_radii{ 10.f, 10.f, 10.f, 10.f }, mix_color( theme::fill_101013, theme::fill_b990fc, edge_arrows.anim ) );
            add_ellipse_filled( draw, origin + ImVec2{ 497.835f + 16.33f * edge_arrows.anim, 594.11f }, ImVec2{ 6.835f, 6.89f }, theme::fill_f5f5f8 );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 488.5f, 584.5f }, origin + ImVec2{ 523.5f, 603.5f }, corner_radii{ 9.5f, 9.5f, 9.5f, 9.5f }, mix_color( theme::border_1a1a1d, theme::border_3b334c, edge_arrows.anim ), 1.f );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 214.5f, 492.5f }, origin + ImVec2{ 541.5f, 620.5f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::border_121215, 1.f );
            add_rounded_rect_filled( draw, origin + ImVec2{ 214.f, 635.f }, origin + ImVec2{ 542.f, 708.f }, corner_radii{ 10.33f, 10.33f, 10.33f, 10.33f }, theme::fill_0e0e10 );
            add_rounded_rect_filled( draw, origin + ImVec2{ 215.f, 679.f }, origin + ImVec2{ 541.f, 680.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_111114 );
            draw_generated_icon( draw, origin + ImVec2{ 230.31f, 648.96f }, theme::icon_ba91fd, icons::settings_bold_glyph );
            draw_glyph_run( draw, text_fonts::inter_700_12_5, origin + ImVec2{ 254.25f, 649.56f }, theme::text_dfdfe4, text::extras );
            draw_glyph_run( draw, text_fonts::roboto_500_12, origin + ImVec2{ 232.23f, 692.86f }, mix_color( theme::color_f0f0f5, theme::text_e3e3e8, ImMax( spectators.anim, spectators.hover * 0.35f ) ), text::spectators );
            add_rounded_rect_filled( draw, origin + ImVec2{ 488.f, 689.f }, origin + ImVec2{ 524.f, 709.f }, corner_radii{ 10.f, 10.f, 10.f, 10.f }, mix_color( theme::fill_101013, theme::fill_b990fc, spectators.anim ) );
            add_ellipse_filled( draw, origin + ImVec2{ 497.835f + 16.33f * spectators.anim, 699.11f }, ImVec2{ 6.835f, 6.89f }, theme::fill_f5f5f8 );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 488.5f, 689.5f }, origin + ImVec2{ 523.5f, 708.5f }, corner_radii{ 9.5f, 9.5f, 9.5f, 9.5f }, mix_color( theme::border_1a1a1d, theme::border_3b334c, spectators.anim ), 1.f );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 214.5f, 635.5f }, origin + ImVec2{ 541.5f, 707.5f }, corner_radii{ 9.83f, 9.83f, 9.83f, 9.83f }, theme::color_141418, 1.f );
            add_rounded_rect_filled( draw, origin + ImVec2{ 554.f, 163.f }, origin + ImVec2{ 882.f, 385.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::color_0c0c0d );
            add_rounded_rect_filled( draw, origin + ImVec2{ 555.f, 158.f }, origin + ImVec2{ 881.f, 159.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_0f0f12 );
            draw_generated_icon( draw, origin + ImVec2{ 571.82f, 129.84f }, theme::icon_ba91fd, icons::dots_2_glyph );
            draw_glyph_run( draw, text_fonts::inter_600_12_5, origin + ImVec2{ 592.83f, 129.58f }, theme::text_ededf2, text::other );
            draw_glyph_run( draw, text_fonts::inter_500_11_5, origin + ImVec2{ 572.02f, 173.85f }, theme::color_f0f0f5, text::example );
            {
                constexpr float slider_left = 637.f;
                constexpr float slider_right = 791.f;
                constexpr float thumb_w = 13.44f;
                const float run = slider_right - slider_left - thumb_w;
                const float thumb_x = slider_left + example_slider.shown * run;
                const float fill_right = thumb_x + thumb_w * 0.5f;
                add_rounded_rect_filled( draw, origin + ImVec2{ slider_left, 178.31f }, origin + ImVec2{ slider_right, 184.f }, corner_radii{ 2.f, 2.f, 2.f, 2.f }, theme::fill_1e1e20 );
                draw_image( draw, 6, origin + ImVec2{ slider_left, 179.f }, origin + ImVec2{ fill_right, 183.f }, ImVec2{ 0.f, 0.f }, ImVec2{ 1.f, 1.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, IM_COL32_WHITE );
                add_rounded_rect_filled( draw, origin + ImVec2{ thumb_x, 178.f }, origin + ImVec2{ thumb_x + thumb_w, 184.f }, corner_radii{ 2.f, 2.f, 2.f, 2.f }, theme::color_ffffff );
                add_rounded_rect_filled( draw, origin + ImVec2{ 805.f, 167.f }, origin + ImVec2{ 864.f, 194.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_0e0e10 );
                char slider_value_text[16];
                std::snprintf( slider_value_text, sizeof( slider_value_text ), "%.1f", example_slider.shown * 100.f );
                draw_text_box( draw, text_fonts::roboto_500_11_5, origin + ImVec2{ 805.f, 167.f }, origin + ImVec2{ 864.f, 194.f }, 1, 1, theme::color_d0d0d4, slider_value_text );
            }
            add_rounded_rect_stroke( draw, origin + ImVec2{ 805.5f, 167.5f }, origin + ImVec2{ 863.5f, 193.5f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::border_131317, 1.f );
            add_rounded_rect_filled( draw, origin + ImVec2{ 716.f, 209.f }, origin + ImVec2{ 864.f, 241.f }, corner_radii{ 11.f, 11.f, 11.f, 11.f }, theme::color_0b0b0d );
            if ( control_50_0.selected == 0 ) draw_glyph_run( draw, text_fonts::inter_500_11, origin + ImVec2{ 727.99f, 218.53f }, theme::color_d5d5da, text::player_1 );
            if ( control_50_0.selected != 0 ) draw_text_line( draw, text_fonts::inter_500_11, origin + ImVec2{ 727.99f, 229.19f }, 0, theme::color_d5d5da, control_50_0_options[control_50_0.selected] );
            {
                const int first_vertex = draw->VtxBuffer.Size;
                draw_generated_icon( draw, origin + ImVec2{ 842.f, 218.16f }, theme::icon_c5c5c9, icons::chevron_down_glyph );
                rotate_vertices( draw, first_vertex, origin + ImVec2{ 849.5f, 225.66f }, control_50_0.anim * IM_PI );
            }
            add_rounded_rect_stroke( draw, origin + ImVec2{ 716.5f, 209.5f }, origin + ImVec2{ 863.5f, 240.5f }, corner_radii{ 10.5f, 10.5f, 10.5f, 10.5f }, mix_color( theme::color_141418, theme::color_141418, ImMax( control_50_0.anim, control_50_0.hover ) ), 1.f );
            draw_glyph_run( draw, text_fonts::inter_500_11_5, origin + ImVec2{ 571.93f, 217.85f }, theme::text_e8e8ed, text::target );
            add_rounded_rect_filled( draw, origin + ImVec2{ 716.f, 253.f }, origin + ImVec2{ 864.f, 285.f }, corner_radii{ 11.f, 11.f, 11.f, 11.f }, theme::color_0b0b0d );
            if ( combo_players_dropdown_field.selected == 0 ) draw_glyph_run( draw, text_fonts::inter_500_11, origin + ImVec2{ 727.73f, 262.56f }, theme::color_dedee3, text::player_1_2 );
            if ( combo_players_dropdown_field.selected != 0 ) draw_text_line( draw, text_fonts::inter_500_11, origin + ImVec2{ 727.73f, 273.21f }, 0, theme::color_dedee3, combo_players_dropdown_field_options[combo_players_dropdown_field.selected] );
            {
                const int first_vertex = draw->VtxBuffer.Size;
                draw_generated_icon( draw, origin + ImVec2{ 842.f, 262.16f }, theme::icon_c5c5c9, icons::chevron_down_glyph );
                rotate_vertices( draw, first_vertex, origin + ImVec2{ 849.5f, 269.66f }, combo_players_dropdown_field.anim * IM_PI );
            }
            add_rounded_rect_stroke( draw, origin + ImVec2{ 716.5f, 253.5f }, origin + ImVec2{ 863.5f, 284.5f }, corner_radii{ 10.5f, 10.5f, 10.5f, 10.5f }, mix_color( theme::color_141418, theme::color_141418, ImMax( combo_players_dropdown_field.anim, combo_players_dropdown_field.hover ) ), 1.f );
            draw_glyph_run( draw, text_fonts::inter_500_12, origin + ImVec2{ 572.04f, 261.47f }, theme::color_f0f0f5, text::players_2 );
            add_rounded_rect_filled( draw, origin + ImVec2{ 572.f, 298.f }, origin + ImVec2{ 864.f, 328.f }, corner_radii{ 9.f, 9.f, 9.f, 9.f }, mix_color( theme::color_0c0c0d, theme::fill_181819, ImMax( players_field.focus, players_field.hover * 0.5f ) ) );
            edit_field( players_field, "", text_fonts::inter_500_12, origin + ImVec2{ 583.f, 317.32f }, 270.f, origin + ImVec2{ 572.f, 298.f }, origin + ImVec2{ 864.f, 328.f }, theme::color_f0f0f5, false );
            draw_glyph_run( draw, text_fonts::inter_500_11, origin + ImVec2{ 695.99f, 306.48f }, theme::text_84848d, text::example_2 );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 572.5f, 298.5f }, origin + ImVec2{ 863.5f, 327.5f }, corner_radii{ 8.5f, 8.5f, 8.5f, 8.5f }, theme::border_141417, 1.f );
            add_rounded_rect_filled( draw, origin + ImVec2{ 572.f, 342.f }, origin + ImVec2{ 864.f, 372.f }, corner_radii{ 9.f, 9.f, 9.f, 9.f }, mix_color( theme::color_0c0c0d, theme::fill_181819, ImMax( example_field.focus, example_field.hover * 0.5f ) ) );
            edit_field( example_field, "", text_fonts::inter_500_11, origin + ImVec2{ 584.04f, 361.21f }, 273.94f, origin + ImVec2{ 572.f, 342.f }, origin + ImVec2{ 864.f, 372.f }, theme::text_bdbdc0, false );
            draw_glyph_run( draw, text_fonts::inter_500_11, origin + ImVec2{ 584.04f, 350.55f }, fade( theme::text_525259, example_field.placeholder ), text::enter_text );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 572.5f, 342.5f }, origin + ImVec2{ 863.5f, 371.5f }, corner_radii{ 8.5f, 8.5f, 8.5f, 8.5f }, theme::border_141417, 1.f );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 554.5f, 163.5f }, origin + ImVec2{ 881.5f, 384.5f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::border_141416, 1.f );
            add_rounded_rect_filled( draw, origin + ImVec2{ 554.f, 399.f }, origin + ImVec2{ 882.f, 572.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_0b0b0c );
            add_rounded_rect_filled( draw, origin + ImVec2{ 555.f, 442.f }, origin + ImVec2{ 881.f, 443.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_0d0d10 );
            draw_generated_icon( draw, origin + ImVec2{ 571.47f, 412.76f }, theme::icon_ba91fd, icons::view_filled_2_glyph );
            draw_glyph_run( draw, text_fonts::geist_600_12_5, origin + ImVec2{ 598.11f, 413.16f }, theme::text_dadadf, text::visuals_3 );
            draw_glyph_run( draw, text_fonts::inter_500_11_5, origin + ImVec2{ 571.95f, 456.85f }, theme::color_f0f0f5, text::body );
            add_rounded_rect_filled( draw, origin + ImVec2{ 828.f, 453.f }, origin + ImVec2{ 863.46f, 473.f }, corner_radii{ 8.f, 8.f, 8.f, 8.f }, mix_color( theme::fill_101013, theme::fill_b990fc, body.anim ) );
            add_ellipse_filled( draw, origin + ImVec2{ 838.f + 15.46f * body.anim, 463.f }, ImVec2{ 6.77f, 6.77f }, theme::fill_f4f4f7 );
            draw_image( draw, 7, origin + ImVec2{ 829.f, 454.f }, origin + ImVec2{ 847.f, 472.f }, ImVec2{ 0.f, 0.f }, ImVec2{ 1.f, 1.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, IM_COL32_WHITE );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 828.5f, 453.5f }, origin + ImVec2{ 862.96f, 472.5f }, corner_radii{ 7.5f, 7.5f, 7.5f, 7.5f }, mix_color( theme::border_1a1a1d, theme::border_3b334c, body.anim ), 1.f );
            add_rounded_rect_filled( draw, origin + ImVec2{ 571.f, 484.f }, origin + ImVec2{ 865.f, 485.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_101012 );
            draw_glyph_run( draw, text_fonts::inter_500_12, origin + ImVec2{ 571.99f, 497.52f }, theme::color_f0f0f5, text::outline );
            add_rounded_rect_filled( draw, origin + ImVec2{ 828.f, 494.f }, origin + ImVec2{ 864.f, 514.f }, corner_radii{ 10.f, 10.f, 10.f, 10.f }, mix_color( theme::fill_101013, theme::fill_b990fc, outline.anim ) );
            add_ellipse_filled( draw, origin + ImVec2{ 837.835f + 16.33f * outline.anim, 504.11f }, ImVec2{ 6.835f, 6.89f }, theme::fill_f5f5f8 );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 828.5f, 494.5f }, origin + ImVec2{ 863.5f, 513.5f }, corner_radii{ 9.5f, 9.5f, 9.5f, 9.5f }, mix_color( theme::border_1a1a1d, theme::border_3b334c, outline.anim ), 1.f );
            add_rounded_rect_filled( draw, origin + ImVec2{ 571.f, 525.f }, origin + ImVec2{ 865.f, 526.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_101012 );
            draw_glyph_run( draw, text_fonts::inter_500_11_5, origin + ImVec2{ 572.16f, 538.83f }, theme::color_f0f0f5, text::highlight );
            add_rounded_rect_filled( draw, origin + ImVec2{ 828.f, 535.f }, origin + ImVec2{ 863.4f, 555.f }, corner_radii{ 8.f, 8.f, 8.f, 8.f }, mix_color( theme::fill_101013, theme::fill_b990fc, highlight.anim ) );
            add_ellipse_filled( draw, origin + ImVec2{ 838.f + 15.4f * highlight.anim, 545.f }, ImVec2{ 6.77f, 6.77f }, theme::fill_f4f4f7 );
            draw_image( draw, 8, origin + ImVec2{ 829.f, 536.f }, origin + ImVec2{ 847.f, 554.f }, ImVec2{ 0.f, 0.f }, ImVec2{ 1.f, 1.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, IM_COL32_WHITE );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 828.5f, 535.5f }, origin + ImVec2{ 862.9f, 554.5f }, corner_radii{ 7.5f, 7.5f, 7.5f, 7.5f }, mix_color( theme::border_1a1a1d, theme::border_3b334c, highlight.anim ), 1.f );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 554.5f, 399.5f }, origin + ImVec2{ 881.5f, 571.5f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::border_121214, 1.f );
            add_rounded_rect_filled( draw, origin + ImVec2{ 554.f, 586.f }, origin + ImVec2{ 882.f, 731.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::color_0b0b0d );
            add_rounded_rect_filled( draw, origin + ImVec2{ 554.f, 630.f }, origin + ImVec2{ 882.f, 631.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_111114 );
            draw_generated_icon( draw, origin + ImVec2{ 570.f, 598.74f }, theme::icon_ba91fd, icons::pencil_glyph );
            draw_glyph_run( draw, text_fonts::inter_700_12_5, origin + ImVec2{ 594.22f, 600.61f }, theme::text_cfcfd4, text::effects );
            draw_glyph_run( draw, text_fonts::inter_500_11_5, origin + ImVec2{ 572.07f, 643.87f }, theme::color_f0f0f5, text::motion );
            add_rounded_rect_filled( draw, origin + ImVec2{ 828.f, 640.f }, origin + ImVec2{ 863.34f, 660.f }, corner_radii{ 7.55f, 7.55f, 7.55f, 7.55f }, mix_color( theme::fill_101013, theme::fill_b990fc, motion.anim ) );
            add_ellipse_filled( draw, origin + ImVec2{ 838.f + 15.34f * motion.anim, 650.f }, ImVec2{ 6.77f, 6.77f }, theme::fill_f4f4f7 );
            draw_image( draw, 9, origin + ImVec2{ 829.f, 641.f }, origin + ImVec2{ 847.f, 659.f }, ImVec2{ 0.f, 0.f }, ImVec2{ 1.f, 1.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, IM_COL32_WHITE );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 828.5f, 640.5f }, origin + ImVec2{ 862.84f, 659.5f }, corner_radii{ 7.05f, 7.05f, 7.05f, 7.05f }, mix_color( theme::border_1a1a1d, theme::border_3b334c, motion.anim ), 1.f );
            add_rounded_rect_filled( draw, origin + ImVec2{ 571.f, 671.f }, origin + ImVec2{ 865.f, 672.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_101012 );
            draw_glyph_run( draw, text_fonts::inter_500_11_5, origin + ImVec2{ 571.98f, 684.78f }, theme::color_f0f0f5, text::hit_fx );
            add_rounded_rect_filled( draw, origin + ImVec2{ 828.f, 681.f }, origin + ImVec2{ 863.39f, 701.f }, corner_radii{ 7.65f, 7.65f, 7.65f, 7.65f }, mix_color( theme::fill_101013, theme::fill_b990fc, hit_fx.anim ) );
            add_ellipse_filled( draw, origin + ImVec2{ 838.f + 15.39f * hit_fx.anim, 691.f }, ImVec2{ 6.77f, 6.77f }, theme::fill_f4f4f7 );
            draw_image( draw, 3, origin + ImVec2{ 829.f, 682.f }, origin + ImVec2{ 847.f, 700.f }, ImVec2{ 0.f, 0.f }, ImVec2{ 1.f, 1.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, IM_COL32_WHITE );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 828.5f, 681.5f }, origin + ImVec2{ 862.89f, 700.5f }, corner_radii{ 7.15f, 7.15f, 7.15f, 7.15f }, mix_color( theme::border_1a1a1d, theme::border_3b334c, hit_fx.anim ), 1.f );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 554.5f, 586.5f }, origin + ImVec2{ 881.5f, 730.5f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::border_141417, 1.f );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 23.5f, 35.5f }, origin + ImVec2{ 890.5f, 715.5f }, corner_radii{ 12.5f, 12.5f, 12.5f, 12.5f }, theme::border_18181b, 1.f );
        }

        void draw_login_panel( ImDrawList* draw, ImVec2 origin )
        {

            origin += login_origin_offset( );
            add_rounded_rect_filled( draw, origin + ImVec2{ 915.f, 35.f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, origin + ImVec2{ 1363.f, 415.f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, corner_radii{ 13.f, 13.f, 13.f, 13.f }, fade( theme::fill_09090b, page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) ) );
            draw_image( draw, 10, origin + ImVec2{ 915.f, 35.f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, origin + ImVec2{ 1363.f, 415.f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, ImVec2{ 0.f, 0.f }, ImVec2{ 1.f, 1.f }, corner_radii{ 13.f, 13.f, 13.f, 13.f }, fade( IM_COL32_WHITE, page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) ) );
            draw_image( draw, 11, origin + ImVec2{ 1068.f, 111.f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, origin + ImVec2{ 1117.f, 142.f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, ImVec2{ 0.f, 0.f }, ImVec2{ 1.f, 1.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, fade( IM_COL32_WHITE, page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) ) );
            draw_glyph_run( draw, text_fonts::inter_700_19, origin + ImVec2{ 1137.03f, 107.81f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, fade( theme::color_f0f0f5, page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) ), text::memory_2 );
            draw_glyph_run( draw, text_fonts::inter_500_12, origin + ImVec2{ 1136.86f, 131.99f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, fade( theme::color_64646d, page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) ), text::loader );
            add_rounded_rect_filled( draw, origin + ImVec2{ 941.f, 175.f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, origin + ImVec2{ 1337.f, 208.f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, corner_radii{ 4.39f, 4.39f, 4.39f, 4.39f }, fade( mix_color( theme::color_0c0c0d, theme::fill_181819, ImMax( username_input_field_field.focus, username_input_field_field.hover * 0.5f ) ), page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) ) );
            {
                const int first_vertex = draw->VtxBuffer.Size;
                edit_field( username_input_field_field, "", text_fonts::inter_500_11, ( origin + ImVec2{ 0.f, 0.f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) } ) + ImVec2{ 972.01f, 195.21f }, 349.485f, ( origin + ImVec2{ 0.f, 0.f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) } ) + ImVec2{ 941.f, 175.f }, ( origin + ImVec2{ 0.f, 0.f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) } ) + ImVec2{ 1337.f, 208.f }, theme::text_bebec1, false );
                fade_vertices( draw, first_vertex, page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) );
            }
            draw_generated_icon( draw, origin + ImVec2{ 950.45f, 182.11f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, fade( theme::icon_6b6b74, page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) ), icons::user_filled_glyph );
            draw_glyph_run( draw, text_fonts::inter_500_11, origin + ImVec2{ 972.01f, 184.56f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, fade( theme::text_55555d, page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) * username_input_field_field.placeholder ), text::username_2 );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 941.5f, 175.5f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, origin + ImVec2{ 1336.5f, 207.5f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, corner_radii{ 3.89f, 3.89f, 3.89f, 3.89f }, fade( theme::border_151518, page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) ), 1.f );
            add_rounded_rect_filled( draw, origin + ImVec2{ 941.f, 219.f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, origin + ImVec2{ 1337.f, 251.f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, fade( mix_color( theme::color_0c0c0d, theme::fill_181819, ImMax( password_input_field_field.focus, password_input_field_field.hover * 0.5f ) ), page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) ) );
            {
                const int first_vertex = draw->VtxBuffer.Size;
                edit_field( password_input_field_field, "", text_fonts::inter_500_11, ( origin + ImVec2{ 0.f, 0.f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) } ) + ImVec2{ 971.99f, 239.2f }, 332.03f, ( origin + ImVec2{ 0.f, 0.f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) } ) + ImVec2{ 941.f, 219.f }, ( origin + ImVec2{ 0.f, 0.f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) } ) + ImVec2{ 1337.f, 251.f }, theme::text_bdbdc0, true );
                fade_vertices( draw, first_vertex, page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) );
            }
            draw_generated_icon( draw, origin + ImVec2{ 950.68f, 226.33f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, fade( theme::icon_6b6b74, page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) ), icons::lock_filled_glyph );
            draw_glyph_run( draw, text_fonts::inter_500_11, origin + ImVec2{ 971.99f, 228.55f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, fade( theme::text_515158, page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) * password_input_field_field.placeholder ), text::password );
            draw_generated_icon( draw, origin + ImVec2{ 1310.02f, 226.35f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, fade( theme::icon_6b6b74, page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) ), icons::eye_glyph );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 941.5f, 219.5f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, origin + ImVec2{ 1336.5f, 250.5f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, fade( theme::border_141417, page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) ), 1.f );
            add_rounded_rect_filled( draw, origin + ImVec2{ 941.f, 269.f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, origin + ImVec2{ 1337.f, 301.f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, corner_radii{ 9.f, 9.f, 9.f, 9.f }, fade( mix_color( mix_color( theme::color_0c0c0d, theme::fill_1d1d1e, login_button.hover ), theme::fill_0b0b0b, login_button.press ), page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) ) );
            draw_generated_icon( draw, origin + ImVec2{ 1111.27f, 276.32f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, fade( theme::icon_ba91fd, page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) ), icons::login_solid_glyph );
            draw_glyph_run( draw, text_fonts::inter_500_11, origin + ImVec2{ 1133.85f, 278.53f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, fade( theme::text_8c8c95, page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) ), text::login );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 941.5f, 269.5f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, origin + ImVec2{ 1336.5f, 300.5f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, corner_radii{ 8.5f, 8.5f, 8.5f, 8.5f }, fade( theme::border_151517, page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) ), 1.f );
            add_rounded_rect_stroke( draw, origin + ImVec2{ 915.5f, 35.5f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, origin + ImVec2{ 1362.5f, 414.5f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) }, corner_radii{ 12.5f, 12.5f, 12.5f, 12.5f }, fade( theme::color_0c0c0d, page_fade( memory_app_window.amount[4], memory_app_window.selected == 4 ) ), 1.f );
        }

        void draw_login_status( ImDrawList* draw, ImVec2 origin )
        {
            if ( g_login_status.empty( ) ) return;

            origin += login_origin_offset( );
            const double now = ImGui::GetTime( );
            float alpha = 1.f;
            if ( g_login_status_until > 0.0 && now > g_login_status_until )
            {
                const double elapsed = now - g_login_status_until;
                alpha = ( float )ImMax( 0.0, 1.0 - elapsed * 1.5 );
                if ( alpha <= 0.001f ) return;
            }
            const ImU32 color = g_login_status_is_error
                ? IM_COL32( 236, 88, 92, 255 )
                : IM_COL32( 141, 209, 130, 255 );
            draw_text_line( draw, text_fonts::inter_500_11,
                origin + ImVec2{ 1139.f, 335.f + page_rise( memory_app_window.amount[4], memory_app_window.selected == 4 ) },
                1 , fade( color, alpha ), g_login_status.c_str( ) );
        }

        void draw_frame( ImDrawList* draw, ImVec2 origin )
        {
            add_rounded_rect_filled( draw, origin, origin + ImVec2{ 1399.f, 731.f }, corner_radii{ 0.f, 0.f, 0.f, 0.f }, theme::fill_0f0f12 );
            draw->PushClipRect( origin, origin + ImVec2{ 1399.f, 731.f }, true );
                draw_sidebar( draw, origin );

                const float target = g_authenticated ? 0.f : 1.f;
                g_backdrop_alpha = animate( g_backdrop_alpha, target, 8.f );
                if ( g_backdrop_alpha > 0.002f )
                    add_rounded_rect_filled( draw, origin, origin + ImVec2{ 1399.f, 731.f },
                        corner_radii{ 0.f, 0.f, 0.f, 0.f },
                        IM_COL32( 15, 15, 18, ( int )( 255.f * g_backdrop_alpha ) ) );

                if ( memory_app_window.amount[4] > 0.001f || !g_authenticated )
                    draw_login_panel( draw, origin );
                draw_login_status( draw, origin );
            draw->PopClipRect( );
        }

        void draw_overlays( ImVec2 origin )
        {
            draw_combo_popup( ImGui::GetForegroundDrawList( ), control_50_0, origin + ImVec2{ 716.f, 209.f }, origin + ImVec2{ 864.f, 241.f }, control_50_0_options, text_fonts::inter_500_11, 11.99f, 20.19f, 11.f, theme::color_0b0b0d, theme::color_141418, theme::color_d5d5da, theme::color_d0d0d4 );
            draw_combo_popup( ImGui::GetForegroundDrawList( ), combo_players_dropdown_field, origin + ImVec2{ 716.f, 253.f }, origin + ImVec2{ 864.f, 285.f }, combo_players_dropdown_field_options, text_fonts::inter_500_11, 11.73f, 20.21f, 11.f, theme::color_0b0b0d, theme::color_141418, theme::color_dedee3, theme::list_f2f2f4 );
        }
    }

    ImVec2 frame_size( )
    {
        return ImVec2{ theme::frame_width, theme::frame_height };
    }

    void render( )
    {
        load_images( );
        set_graphics( lazyui::app.device, lazyui::app.swap_chain );

        const ImVec2 display = ImGui::GetIO( ).DisplaySize;
        const ImVec2 size = frame_size( );
        const ImVec2 centered = ImFloor( ( display - size ) * 0.5f );
        const ImVec2 position = ImFloor( ImClamp( centered + window_drag.offset, ImMin( centered, ImVec2{ 0.f, 0.f } ), ImMax( ImMax( display - size, ImVec2{ 0.f, 0.f } ), centered ) ) );
        window_drag.offset = position - centered;
        ImGui::SetNextWindowPos( position );
        ImGui::SetNextWindowSize( size );
        ImGui::PushStyleVar( ImGuiStyleVar_WindowPadding, ImVec2{ 0.f, 0.f } );
        ImGui::PushStyleVar( ImGuiStyleVar_WindowBorderSize, 0.f );
        ImGui::PushStyleVar( ImGuiStyleVar_WindowRounding, 0.f );
        ImGui::Begin( "Memory", nullptr, window_flags );
        ImDrawList* draw = ImGui::GetWindowDrawList( );
        const ImVec2 origin = ImGui::GetWindowPos( );
        update_controls( origin );
        draw_frame( draw, origin );
        draw_overlays( origin );
        update_window_drag( pointer.claimed || pointer.popup_open, false );
        ImGui::End( );
        ImGui::PopStyleVar( 3 );
    }
}

bool lazyui::image_texture( std::size_t index, texture_handle& texture )
{
    if ( index >= figma_generated::images.size( ) || !figma_generated::images[index].ready( ) )
        return false;
    texture = figma_generated::images[index];
    return true;
}

void lazyui::framework_blur( ImDrawList* draw, ImVec2 min, ImVec2 max, const corner_radii& radii )
{
    if ( figma_generated::ensure_framework_blur( ) )
        figma_generated::framework_blur_effect.draw( draw, min, max, radii.top_left, radii.top_right, radii.bottom_right, radii.bottom_left );
}

void lazyui::close_window( )
{
    ::PostMessageW( lazyui::app.window, WM_CLOSE, 0, 0 );
}

void lazyui::minimize_window( )
{
    ::ShowWindow( lazyui::app.window, SW_MINIMIZE );
}

void lazyui::resize_window( ImVec2 )
{
}
