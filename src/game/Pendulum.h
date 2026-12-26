#pragma once
#include <glm/glm.hpp>

namespace sr {

// This part of the code - A damped spring pendulum for something that hangs and swings (milestone 1.5: the
// scavenger's lantern). The thing it hangs from accelerating one way swings it the other
// way, and it settles back to hanging straight down. Two angles, in radians:
//   x = sideways swing (positive = towards the hanger's +X), y = backward swing
//   (positive = towards the hanger's back, -Z). Contains no rendering code, so it is unit-tested.
class Pendulum {
public:
    static constexpr float kStiffness = 55.0f; // This part of the code - how strongly it pulls back to hanging straight
    static constexpr float kDamping = 5.5f;    // This part of the code - how quickly the swinging dies away
    static constexpr float kResponse = 0.045f; // This part of the code - how much the hanger's acceleration swings it
    static constexpr float kMaxAngle = 0.7f;   // This part of the code - never swings further than this

    // This part of the code - `accel` is the hanger's acceleration in its own frame: x = sideways (+X), y = forwards (+Z).
    void update(float dt, const glm::vec2& accel);
    void reset();

    glm::vec2 angle() const { return m_angle; }

private:
    glm::vec2 m_angle{0.0f};
    glm::vec2 m_velocity{0.0f};
};

} // This part of the code is for the namespace sr
