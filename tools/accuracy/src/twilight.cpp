// All USNO yearly twilight tables, including the second event on repeated days.
#include "tests/twilight_grid.h"
#include <cassert>

int main() {
    for (const auto& y : kUsnoTwilight) {
        TwilightGrid grid;
        assert(grid.collect(y));
        for (int j = 0; j < 2; ++j) {
            assert(grid.ours[j].size() == grid.printed[j].size());
            for (size_t i = 0; i < grid.printed[j].size(); ++i) {
                double t = grid.printed[j][i], error = grid.ours[j][i] - t;
                assert(std::abs(error) < 43200);
                std::printf("%d %.1f %.0f %d %.0f %.6f\n", y.year, y.latDeg, y.altitudeDeg, j, t, error);
            }
        }
    }
}
