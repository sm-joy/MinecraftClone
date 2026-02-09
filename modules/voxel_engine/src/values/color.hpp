#pragma once


#pragma once


struct Color {
    float r{ 0.0f }, g{ 0.0f }, b{ 0.0f }, a{ 1.0f };


    constexpr Color() noexcept = default;




    /**
    * @brief Returns a Color Struct;
    *
    * @param r Color red value range 0.0-1.0.
    * @param g Color green value range 0.0-1.0.
    * @param b Color blue value range 0.0-1.0.
    * @param a Color alpha value range 0.0-1.0.
    */
    constexpr Color(float r_, float g_, float b_, float a_ = 1.0f) noexcept
        : r(r_), g(g_), b(b_), a(a_) {
    }


    /**
    * @brief Returns a Color Struct;
    *
    * @param r Color red value range 0-255.
    * @param g Color green value range 0-255.
    * @param b Color blue value range 0-255.
    * @param a Color alpha value range 0-255.
    */
    constexpr Color(int r_, int g_, int b_, int a_ = 255) noexcept
        : r(r_ / 255.0f), g(g_ / 255.0f), b(b_ / 255.0f), a(a_ / 255.0f) {
    }
};


namespace Values::Colors {
    inline constexpr Color black{ 0.0f, 0.0f, 0.0f };
    inline constexpr Color white{ 1.0f, 1.0f, 1.0f };
    inline constexpr Color red{ 1.0f, 0.0f, 0.0f };
    inline constexpr Color green{ 0.0f, 1.0f, 0.0f };
    inline constexpr Color blue{ 0.0f, 0.0f, 1.0f };
}





