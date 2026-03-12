#pragma once

#include "scenes/scene_base.h"

class SceneArrow : public SceneBase {
public:
    const char* name() const override;
    void onEnter(DisplayDriver& display, uint32_t nowMs) override;
    void update(DisplayDriver& display, uint32_t nowMs) override;

private:
    uint32_t m_lastFrameMs = 0;
};
