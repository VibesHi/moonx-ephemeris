// Independent apparent places from JPL DE441 and IAU SOFA, the reference for the accuracy sweeps.
//
// At a reception time in TT the chain converts to TDB with iauDtdb at the geocentre, recovers
// Earth from the Earth-Moon barycentre and the Moon, iterates light time, applies solar light
// deflection (iauLd) and aberration (iauAb), and rotates into the IAU 2006/2000A true equator and
// equinox of date (iauPn06a). The Moon's range is geometric at reception; other ranges are retarded.
#pragma once
#include <array>
#include <cstddef>

namespace reference {
using Vec = std::array<double, 3>;
struct Place {
    double lon, lat, distKm, ra, dec;  // true of date, radians ([0, 2pi) for lon and ra), km
    Vec astrometric, apparent;         // unit vectors, ICRF axes, before the rotations of date
    bool behindSun;                    // the geometric ray passes behind the solar disc
};
// Horizons drops the deflection for a ray hidden by the solar disc; KeepBending applies it.
enum class Disk { Horizons, KeepBending };

class Epoch;
class Chain {
public:
    // The DE441 slice: contiguous little-endian data records, no header records. Keep the chain
    // alive while an Epoch made from it is in use.
    explicit Chain(const char* slice);
    ~Chain();
    Chain(const Chain&) = delete;
    Chain& operator=(const Chain&) = delete;
    // NAIF ids 301 (Moon), 10 (Sun), 1, 2, 4..9 (planet system barycentres). Full TT Julian date.
    // Throws outside the records.
    Place apparent(int body, double jdTT, Disk disk = Disk::Horizons) const;
    Epoch at(double jdTT) const;  // shares the observer and frame among several bodies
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
    // Observe an external astrometric position (unit ICRF direction and range in km).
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
}  // namespace reference
