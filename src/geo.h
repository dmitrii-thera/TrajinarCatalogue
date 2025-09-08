#pragma once

#include <cmath>
#include <numbers>

namespace transport_catalogue::geo {

struct Coordinates {
    double lat;
    double lng;
    bool operator==(const Coordinates& other) const;
    bool operator!=(const Coordinates& other) const;
};

inline constexpr int EARTH_MEAN_RADIUS_M = 6371000;

inline double ComputeDistance(Coordinates from, Coordinates to) {
    using namespace std;
    if (from == to) {
        return 0;
    }
    static const double dr = std::numbers::pi / 180.;
    return acos(sin(from.lat * dr) * sin(to.lat * dr)
                + cos(from.lat * dr) * cos(to.lat * dr) * cos(abs(from.lng - to.lng) * dr))
        * EARTH_MEAN_RADIUS_M;
}

} // namespace transport_catalogue::geo