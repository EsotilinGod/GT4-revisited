#pragma once

#include <string_view>

namespace gt4r {

// The fingerprint is the program-plus-volume-index prefix reported by PR #332
// for Spec II 1.10 Full. It identifies that input, not the correctness of a build.
inline constexpr std::string_view kSpecIISerial = "SCUS_974.36";
inline constexpr std::string_view kSpecII110Fingerprint = "20cef37740c50897";

inline constexpr bool is_specii_base(std::string_view serial) {
    return serial == kSpecIISerial;
}

inline constexpr bool is_specii_110(std::string_view serial, bool plain_boot_elf, std::string_view fingerprint) {
    return is_specii_base(serial) && plain_boot_elf && fingerprint == kSpecII110Fingerprint;
}

} // namespace gt4r
