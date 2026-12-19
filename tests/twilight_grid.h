#pragma once
#include "goldens/usno_twilight.h"
#include "test_helpers.h"
#include <algorithm>
#include <vector>

// Pair both directions in order, even when the printed minute rounds across
// midnight. At longitude zero the Sun is above all three limits at noon at
// these latitudes. Each noon-to-noon search has at most one event of each kind.
struct TwilightGrid {
    std::vector<double> ours[2], printed[2];

    bool collect(const UsnoTwilightYear& y) {
        const double start = Eng(y.year, 1, 1);
        for (int i = 0; i <= 365; ++i) {
            double pair[2];
            if (mdcSunAltitudeCrossings(start + 86400.*i - 43200, 0, y.latDeg*kDeg,
                                        y.altitudeDeg*kDeg, pair, pair+1) != 0) return false;
            for (int j = 0; j < 2; ++j) {
                if (pair[j] >= start && pair[j] < start+365.*86400)
                    ours[j].push_back(pair[j]-start);
                if (i < 365 && y.minutes[i][j] >= 0)
                    printed[j].push_back(86400.*i + 60*y.minutes[i][j]);
            }
        }
        for (const auto& e : kUsnoTwilightExtra) {
            if (e.year != y.year || e.latDeg != y.latDeg || e.altitudeDeg != y.altitudeDeg) continue;
            if (e.begin >= 0) printed[0].push_back(86400.*e.dayIndex + 60*e.begin);
            if (e.end >= 0) printed[1].push_back(86400.*e.dayIndex + 60*e.end);
        }
        for (auto& times : printed) std::sort(times.begin(), times.end());
        return true;
    }
};
