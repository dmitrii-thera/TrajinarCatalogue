#pragma once

#include <cmath>
#include <numbers>

namespace catalogue::geo {

struct Coordinates {
    double lat;
    double lng;
    bool operator==(const Coordinates& other) const;
    bool operator!=(const Coordinates& other) const;
};

inline constexpr int earth_volumetric_mean_radius_m = 6371000;

inline double ComputeDistance(Coordinates from, Coordinates to) {
    using namespace std;
    if (from == to) {
        return 0;
    }
    static const double dr = numbers::pi / 180.;
    return acos(sin(from.lat * dr) * sin(to.lat * dr)
                + cos(from.lat * dr) * cos(to.lat * dr) * cos(abs(from.lng - to.lng) * dr))
        * earth_volumetric_mean_radius_m;
}

} // namespace catalogue::geo