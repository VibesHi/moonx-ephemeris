// Import the C headers for astro and planets, then link all three modules.
import Foundation

let epoch = 946727936.0
func utc(_ date: String) -> Double {
    ISO8601DateFormatter().date(from: date+"Z")!.timeIntervalSince1970 - epoch
}
let tropical = Int32(MDC_ZODIAC_TROPICAL.rawValue)
let sidereal = Int32(MDC_ZODIAC_SIDEREAL.rawValue)
let sky = Int32(MDC_ZODIAC_ASTRONOMICAL.rawValue)
let fb = Int32(MDC_AYANAMSA_FAGAN_BRADLEY.rawValue)
var n: Int32 = 0, flag: Int32 = 0, i: Int32 = 0, j: Int32 = 0
var x = 0.0, y = 0.0, a = 0.0, b = 0.0, c = 0.0, d = 0.0
let day = utc("2000-01-30T00:00:00")
var time = day
var labels = [Int32]()
for _ in 0..<4 {
    guard time < day+86400 else { break }
    precondition(mdcMoonSignBounds(time, sky, 0, &n, &a, &b) == 0 && a <= time && time < b)
    if time > day { precondition(time == a) }
    labels.append(n)
    time = b
}
precondition(time >= day+86400 && labels.count == 3 && labels.contains(8))
print("Civil window, astronomical signs", labels)

let bodies: [Int32] = [10,1,2,4,5,6,7,8,9]
let angles: [Double] = [0,.pi/3,.pi/2,2*Double.pi/3,.pi]
for (t,system) in [(utc("2002-08-05T16:00:00"),tropical),(utc("2001-07-02T12:00:00"),sky)] {
    precondition(mdcMoonSignBounds(t,system,0,&n,&a,&b) == 0)
    precondition(mdcMoonVoidOfCourseInSign(a,b,bodies,9,angles,5,&x,&y,&flag,&i,&j) == 0)
    precondition(x == a && y == b && flag == 0 && i == -1 && j == -1)
}

let join = (5*365.24217+14)*86400+64
var body: Int32 = 10
var target = 1.0161608469930101
precondition(mdcNextMoonAspect(join-100,&body,1,&target,1,&a,&i,&j) == 0)
precondition(mdcMostRecentMoonAspect(join+100,&body,1,&target,1,&b,&i,&j) == 0)
precondition(a == b && a < join && a > join-1)
precondition(mdcNextMoonAspect(a,&body,1,&target,1,&x,&i,&j) == 0 && x > join+1)
print("2005 duplicate clock, shared event seconds before step",join-a)

let t = utc("2026-06-21T12:00:00")
precondition(mdcTithi(t,&n,&a,&b) == 0)
precondition(mdcTithi(b,&i,&x,&y) == 0 && x == b && i == n%30+1)
precondition(mdcLunarDayInterval(t,0,.pi/2,&n,&a,&b) == 0)
precondition(mdcLunarDayInterval(b,0,.pi/2,&i,&x,&y) == 0 && x == b && y > x)
var events = [MdcMoonTransitEvent](repeating:MdcMoonTransitEvent(), count:5)
precondition(mdcMoonTransitsWindow(t,t+90000,0,1.1,&events,5,&n) == 0 && n > 0 && n <= 5)
for transit in events.prefix(Int(n)) {
    precondition(mdcNextMoonTransit(transit.when,0,1.1,transit.kind,&x) == 0 && x > transit.when)
}
precondition(mdcSunMoonSubpoints(t,&a,&b,&c,&d) == 0)
precondition(mdcMoonParallacticAngle(t,c,d,&x) == 0 && x.isNaN)
precondition(mdcMoonPhaseAngle(t,&x) == 0 && (0...Double.pi).contains(x))
precondition(mdcMoonApogeeEcliptic(t,1,&x,&y,&a) == 0 && y != 0 && a.isFinite)
precondition(mdcZodiacPosition(t,x,sidereal,fb,&n,&a,&b) == 0 && a >= 0 && a < b)
precondition(mdcZodiacPosition(t,x,tropical,fb,&n,&a,&b) == 5)
precondition(mdcAyanamsa(t,4,&x) == 5)
precondition(mdcAyanamsa(t,fb,&x) == 0)
var cusps = [Double](repeating:0, count:12)
precondition(mdcHouseCusps(t,0,1.4,0,x,&cusps,&flag) == 0 && flag == 1)
precondition(mdcParsFortunae(t,0,1.4,&y,&flag) == 0 && flag == 1)
precondition(mdcHouseOfLongitude(y,cusps,&n) == 0 && (1...12).contains(n))
precondition(mdcSunSignBounds(t,sidereal,fb,&n,&a,&b) == 0 && a <= t && b > t)
precondition(mdcMostRecentSunLongitudeSidereal(t,fb,0,&b) == 0 && b < t)
precondition(mdcMostRecentSunLongitude(t,0,&b) == 0 && b < t)
precondition(mdcMostRecentSunZodiacConstellation(t,&b,&n) == 0 && b < t)
print("Bridge checks passed")
