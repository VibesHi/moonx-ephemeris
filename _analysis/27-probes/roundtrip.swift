// Compile with -O -import-objc-header src/mdc_planets.h and link the library.
// Counts refer to half-open calendar ranges. Preserve engine seconds for cursor reuse.
import Foundation
let epoch = 946727936.0, epochDate = Date(timeIntervalSince1970: epoch)
func back(_ t: Double, _ method: Int) -> Double {
    switch method {
    case 0: return t
    case 1: return Date(timeIntervalSince1970: t+epoch).timeIntervalSince1970 - epoch
    case 2: return Date(timeInterval:t, since:epochDate).timeIntervalSince(epochDate)
    default: return ((t+epoch)/60).rounded()*60-epoch
    }
}
func tithi(_ t:Double) -> (Int32,Double,Double) {
    var k:Int32=0, a=0.0, b=0.0
    precondition(mdcTithi(t, &k, &a, &b)==0)
    return (k,a,b)
}
func aspect(_ t:Double,_ forward:Bool)->Double {
    var body:Int32=10, angle=Double.pi, b:Int32=0, a:Int32=0, w=0.0
    let rc=forward ? mdcNextMoonAspect(t,&body,1,&angle,1,&w,&b,&a) : mdcMostRecentMoonAspect(t,&body,1,&angle,1,&w,&b,&a)
    precondition(rc==0)
    return w
}
print("order: exact, Date via Unix, Date relative to epoch, minute")
for (left,right) in [(2000,2050),(2024,2031)] {
    let cal=Calendar(identifier:.gregorian)
    func stamp(_ y:Int)->Double { cal.date(from:DateComponents(timeZone: TimeZone(secondsFromGMT: 0),year:y,month:1,day:1))!.timeIntervalSince(epochDate) }
    let start=stamp(left), end=stamp(right)
    var t=start, n=0, moved=[0,0,0,0], old=moved, nf=moved, f=moved, b=moved, phases=0,opp=0
    while t<end {
        let v=tithi(t); t=v.2; if t>=end {break}; n+=1
        for m in 0...3 {
            let w=back(t,m)
            if w != t {moved[m]+=1}
            if tithi(w).0==v.0 {old[m]+=1}
        }
    }
    t=start
    while t<end {
        var k:Int32=0,w=0.0
        precondition(mdcNextPhaseAfter(t,&w,&k)==0)
        t=w+60
        if w>=end || (k != 0 && k != 2) {continue}
        phases+=1
        for m in 0...3 { if tithi(back(w,m)).0 != (k==0 ? 1:16){nf[m]+=1} }
    }
    t=start
    while t<end {
        t=aspect(t,true)
        if t>=end {break}
        opp+=1
        for m in 0...3 {
            let w=back(t,m)
            if abs(aspect(w,true)-t)<60 {f[m]+=1}
            if abs(aspect(w,false)-t)<60 {b[m]+=1}
        }
    }
    print(left,right,"ends",n,"changed",moved,"previous",old,"new/full",phases,nf,"Sun oppositions",opp,"forward",f,"backward",b)
}
