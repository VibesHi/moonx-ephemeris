#pragma once
#include <array>
#include <cstddef>

namespace refchain {
using Vec = std::array<double,3>;
struct Place {
    double lon, lat, distKm, ra, dec;  // true of date, radians ([0,2pi) for lon & ra), km
    Vec astrometric, apparent;           // unit vectors, ICRF axes, before date rotations
    bool behindSun;                    // geometric ray intersects solar disk
};
enum class Disk { Horizons, KeepBending };

class Epoch;
class Chain {
public:
    // Little-endian DE441 data records only. Keep the chain alive while using an Epoch.
    explicit Chain(const char* slice);
    ~Chain();
    Chain(const Chain&) = delete;
    Chain& operator=(const Chain&) = delete;
    // NAIF 301, 10, 1, 2, 4..9. Full TT Julian date. Throws outside the records.
    Place apparent(int body, double jdTT, Disk disk = Disk::Horizons) const;
    Epoch at(double jdTT) const;  // share observer and frame for several bodies
private:
    friend class Epoch;
    const double* data_;
    std::size_t count_;
    Vec state(int block, double jd, double offset, Vec* velocity = nullptr) const;
};

class Epoch {
public:
    Place apparent(int body, Disk disk = Disk::Horizons) const;
    Place geometricMoon() const;
    // For comparison with external astrometric positions (unit ICRF direction).
    Place observe(Vec direction, double km, Disk disk, bool sun = false) const;
    double trueObliquity() const { return eps_; }
    double nutationLongitude() const { return dpsi_; }
private:
    friend class Chain;
    Epoch(const Chain&, double jdTT);
    const Chain& de_;
    double jd_, offset_, eps_, dpsi_, matrix_[3][3];
    Vec moon_, earth_, vel_, sun_;
    Place rotate(Vec astrometric, Vec apparent, double km, bool behind) const;
};
} // namespace refchain
