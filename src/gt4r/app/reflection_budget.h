#pragma once

#include <cstdint>

namespace gt4r {

// One per viewport. Three late frames in a short burst allow alternate-frame
// updates for half a second. Never reuse a partial map or skip two in a row.
class ReflectionBudget {
    std::uint64_t last_ = 0, until_ = 0;
    int pressure_ = 0;
    bool reused_ = false;

public:
    bool reuse(std::uint64_t now, bool continuous) {
        const auto elapsed = now - last_;
        if (!continuous || !last_ || elapsed > 90000000 || !elapsed) {
            last_ = now;
            pressure_ = 0;
            until_ = 0;
            return reused_ = false;
        }
        last_ = now;
        if (elapsed > 18500000) {
            pressure_ += 4;
            if (pressure_ >= 10) {
                until_ = now + 500000000;
                pressure_ = 0;
            }
        } else if (pressure_) {
            --pressure_;
        }
        reused_ = !reused_ && now < until_;
        return reused_;
    }
};
} // namespace gt4r
