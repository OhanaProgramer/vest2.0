#pragma once

#include "scenes/scene_base.h"

class SceneBounce : public SceneBase {
public:
    const char* name() const override;
    void onEnter(DisplayDriver& display, uint32_t nowMs) override;
    void update(DisplayDriver& display, uint32_t nowMs) override;

private:
    int8_t m_x = 0;
    int8_t m_y = 0;
    int8_t m_vx = 1;
    int8_t m_vy = 1;
    uint32_t m_lastStepMs = 0;
};
