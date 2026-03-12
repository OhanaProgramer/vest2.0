#pragma once

// ---------------------------------------------------------
// FILE: scene_heart.h
// ---------------------------------------------------------
// Purpose:
//   Declare the SceneHeart class.
//
// Learning notes:
//   This file defines the scene interface and the private
//   state that the heart scene needs to remember between
//   update() calls.
// ---------------------------------------------------------

#include "scenes/scene_base.h"

class SceneHeart : public SceneBase {
public:
    const char* name() const override;
    void onEnter(DisplayDriver& display, uint32_t nowMs) override;
    void update(DisplayDriver& display, uint32_t nowMs) override;
    void onExit(DisplayDriver& display, uint32_t nowMs) override;

private:
    // -----------------------------------------------------
    // m_lastFrameMs
    // -----------------------------------------------------
    // Time when the scene last drew a frame.
    uint32_t m_lastFrameMs = 0;

    // -----------------------------------------------------
    // m_lastMoveMs
    // -----------------------------------------------------
    // Time when the heart last changed position.
    uint32_t m_lastMoveMs = 0;

    // -----------------------------------------------------
    // m_lastVelocityChangeMs
    // -----------------------------------------------------
    // Time when the scene last picked a new random velocity.
    uint32_t m_lastVelocityChangeMs = 0;

    // -----------------------------------------------------
    // m_originX / m_originY
    // -----------------------------------------------------
    // Current top-left corner of the heart bitmap in
    // screen coordinates.
    int16_t m_originX = 0;
    int16_t m_originY = 0;

    // -----------------------------------------------------
    // m_velocityX / m_velocityY
    // -----------------------------------------------------
    // Current randomized drift velocity of the heart.
    int8_t m_velocityX = 0;
    int8_t m_velocityY = 0;
};
