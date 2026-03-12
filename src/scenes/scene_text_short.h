#pragma once

#include "scenes/scene_base.h"

class SceneTextShort : public SceneBase {
public:
    enum class Message : uint8_t {
        GO,
        RUN,
        PACE,
        ALLEZ,
    };

    explicit SceneTextShort(Message message);

    const char* name() const override;
    void onEnter(DisplayDriver& display, uint32_t nowMs) override;
    void update(DisplayDriver& display, uint32_t nowMs) override;

private:
    Message m_message;
    uint32_t m_lastFrameMs = 0;
};
