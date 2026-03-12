#include "scenes/scene_text_short.h"

#include <FastLED.h>

#include "config/app_config.h"
#include "display/display_driver.h"

namespace {

constexpr uint16_t kFrameIntervalMs = 120;

const char* messageToCStr(SceneTextShort::Message message) {
    switch (message) {
        case SceneTextShort::Message::GO:
            return "GO";
        case SceneTextShort::Message::RUN:
            return "RUN";
        case SceneTextShort::Message::PACE:
            return "PACE";
        case SceneTextShort::Message::ALLEZ:
            return "ALLEZ";
    }

    return "GO";
}

uint8_t glyphRowBits(char c, uint8_t row) {
    switch (c) {
        case 'A': {
            static constexpr uint8_t rows[5] = {0b010, 0b101, 0b111, 0b101, 0b101};
            return rows[row];
        }
        case 'C': {
            static constexpr uint8_t rows[5] = {0b011, 0b100, 0b100, 0b100, 0b011};
            return rows[row];
        }
        case 'E': {
            static constexpr uint8_t rows[5] = {0b111, 0b100, 0b110, 0b100, 0b111};
            return rows[row];
        }
        case 'G': {
            static constexpr uint8_t rows[5] = {0b011, 0b100, 0b101, 0b101, 0b011};
            return rows[row];
        }
        case 'L': {
            static constexpr uint8_t rows[5] = {0b100, 0b100, 0b100, 0b100, 0b111};
            return rows[row];
        }
        case 'N': {
            static constexpr uint8_t rows[5] = {0b101, 0b111, 0b111, 0b111, 0b101};
            return rows[row];
        }
        case 'O': {
            static constexpr uint8_t rows[5] = {0b111, 0b101, 0b101, 0b101, 0b111};
            return rows[row];
        }
        case 'P': {
            static constexpr uint8_t rows[5] = {0b110, 0b101, 0b110, 0b100, 0b100};
            return rows[row];
        }
        case 'R': {
            static constexpr uint8_t rows[5] = {0b110, 0b101, 0b110, 0b101, 0b101};
            return rows[row];
        }
        case 'U': {
            static constexpr uint8_t rows[5] = {0b101, 0b101, 0b101, 0b101, 0b111};
            return rows[row];
        }
        case 'Z': {
            static constexpr uint8_t rows[5] = {0b111, 0b001, 0b010, 0b100, 0b111};
            return rows[row];
        }
        default:
            return 0;
    }
}

void drawChar3x5(DisplayDriver& display,
                 uint8_t x,
                 uint8_t y,
                 char c,
                 uint8_t scale,
                 const CRGB& color) {
    for (uint8_t row = 0; row < 5; ++row) {
        const uint8_t bits = glyphRowBits(c, row);

        for (uint8_t col = 0; col < 3; ++col) {
            const uint8_t mask = static_cast<uint8_t>(1U << (2U - col));
            if ((bits & mask) == 0U) {
                continue;
            }

            for (uint8_t sy = 0; sy < scale; ++sy) {
                for (uint8_t sx = 0; sx < scale; ++sx) {
                    display.setPixel(static_cast<uint8_t>(x + (col * scale) + sx),
                                     static_cast<uint8_t>(y + (row * scale) + sy),
                                     color);
                }
            }
        }
    }
}

void drawWordCentered(DisplayDriver& display, const char* text, const CRGB& color) {
    uint8_t length = 0;
    while (text[length] != '\0') {
        ++length;
    }

    const uint8_t scale = (length <= 4U) ? 2U : 1U;
    const uint8_t letterWidth = static_cast<uint8_t>(3U * scale);
    const uint8_t spacing = scale;
    const uint8_t totalWidth = static_cast<uint8_t>((length * letterWidth) + ((length - 1U) * spacing));
    const uint8_t totalHeight = static_cast<uint8_t>(5U * scale);

    const uint8_t originX = static_cast<uint8_t>((AppConfig::kScreenWidth - totalWidth) / 2U);
    const uint8_t originY = static_cast<uint8_t>((AppConfig::kScreenHeight - totalHeight) / 2U);

    for (uint8_t i = 0; i < length; ++i) {
        const uint8_t charX = static_cast<uint8_t>(originX + (i * (letterWidth + spacing)));
        drawChar3x5(display, charX, originY, text[i], scale, color);
    }
}

}  // namespace

SceneTextShort::SceneTextShort(Message message)
    : m_message(message) {
}

const char* SceneTextShort::name() const {
    return "text_short";
}

void SceneTextShort::onEnter(DisplayDriver& display, uint32_t nowMs) {
    (void)display;
    m_lastFrameMs = nowMs;
}

void SceneTextShort::update(DisplayDriver& display, uint32_t nowMs) {
    if (nowMs - m_lastFrameMs < kFrameIntervalMs) {
        return;
    }

    m_lastFrameMs = nowMs;

    // ---------------------------------------------------------
    // SECTION: Legible Pulse Text
    // ---------------------------------------------------------
    // 📘 Teach-mode:
    // Keep high baseline brightness so words remain visible while running.
    const uint8_t wave = sin8(static_cast<uint8_t>(nowMs / 11U));
    const uint8_t level = static_cast<uint8_t>(120U + ((static_cast<uint16_t>(wave) * 100U) / 255U));
    const CRGB textColor(level, level, level);

    display.clear();
    drawWordCentered(display, messageToCStr(m_message), textColor);
    display.show();
}
