#pragma once

#include "scenes/scene_base.h"

class SceneBlank : public SceneBase {
public:
    const char* name() const override;
    void onEnter(DisplayDriver& display, uint32_t nowMs) override;
    void update(DisplayDriver& display, uint32_t nowMs) override;
    void onExit(DisplayDriver& display, uint32_t nowMs) override;
};
