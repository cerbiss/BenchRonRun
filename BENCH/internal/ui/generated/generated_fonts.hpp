#pragma once

#ifndef IMGUI_DEFINE_MATH_OPERATORS
#define IMGUI_DEFINE_MATH_OPERATORS
#endif

#include <imgui.h>

namespace figma_generated
{
    struct text_glyph
    {
        unsigned int codepoint;
        float x;
        float baseline;
    };

    bool setup_generated_fonts( );
    void reset_generated_fonts( );
    bool generated_fonts_ready( );

    void draw_glyph_run( ImDrawList* draw, int slot, ImVec2 origin, ImU32 color, const text_glyph* glyphs, int count );

    template < int count >
    void draw_glyph_run( ImDrawList* draw, int slot, ImVec2 origin, ImU32 color, const text_glyph ( &glyphs )[count] )
    {
        draw_glyph_run( draw, slot, origin, color, glyphs, count );
    }

    void draw_text_box( ImDrawList* draw, int slot, ImVec2 min, ImVec2 max, int horizontal, int vertical, ImU32 color, const char* text );
    void draw_text_line( ImDrawList* draw, int slot, ImVec2 anchor, int align, ImU32 color, const char* text );
    void draw_generated_icon( ImDrawList* draw, ImVec2 position, ImU32 color, const char* glyph );

    ImFont* generated_font( int slot );
    float generated_font_size( int slot );
    float generated_font_ascent( int slot );

    namespace text_fonts
    {
        inline constexpr int inter_700_12_5 = 0;
        inline constexpr int inter_700_15 = 1;
        inline constexpr int inter_700_19 = 2;
        inline constexpr int roboto_500_9_5 = 3;
        inline constexpr int roboto_500_10 = 4;
        inline constexpr int roboto_500_11_5 = 5;
        inline constexpr int roboto_500_12 = 6;
        inline constexpr int inter_600_10 = 7;
        inline constexpr int inter_600_12_5 = 8;
        inline constexpr int inter_500_10 = 9;
        inline constexpr int inter_500_11 = 10;
        inline constexpr int inter_500_11_5 = 11;
        inline constexpr int inter_500_12 = 12;
        inline constexpr int geist_500_11_5 = 13;
        inline constexpr int geist_500_12 = 14;
        inline constexpr int geist_600_12_5 = 15;
        inline constexpr int geist_600_13 = 16;
    }

    namespace icons
    {
        extern const char target_fill_glyph[];
        extern const char sharp_edit_glyph[];
        extern const char baseline_mouse_glyph[];
        extern const char view_filled_glyph[];
        extern const char baseline_discord_glyph[];
        extern const char gear_glyph[];
        extern const char chevron_right_glyph[];
        extern const char users_glyph[];
        extern const char world_2_fill_glyph[];
        extern const char search_glyph[];
        extern const char sliders_glyph[];
        extern const char dots_glyph[];
        extern const char right_fill_glyph[];
        extern const char users_2_glyph[];
        extern const char gamepad_bold_glyph[];
        extern const char settings_bold_glyph[];
        extern const char dots_2_glyph[];
        extern const char chevron_down_glyph[];
        extern const char view_filled_2_glyph[];
        extern const char pencil_glyph[];
        extern const char user_filled_glyph[];
        extern const char lock_filled_glyph[];
        extern const char eye_glyph[];
        extern const char login_solid_glyph[];
    }
}
