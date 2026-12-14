#include "gt4r/disc/specii_profile.h"

#include "test_framework.h"

using namespace gt4r;

TEST(specii_profile_identifies_the_reported_patched_image) {
    CHECK(is_specii_base("SCUS_974.36"));
    CHECK(!is_specii_base("SCES_517.19"));
    CHECK(!is_specii_base("SCUS_973.28"));
    CHECK(is_specii_110("SCUS_974.36", true, "20cef37740c50897"));
    CHECK(!is_specii_110("SCUS_974.36", false, "20cef37740c50897"));
    CHECK(!is_specii_110("SCUS_974.36", true, "0000000000000000"));
    CHECK(!is_specii_110("SCES_517.19", true, "20cef37740c50897"));
}
