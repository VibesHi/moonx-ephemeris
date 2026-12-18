// Every Sun-planet longitude event of the NAOJ kinds over the whole supported interval, with
// naoj_events.cpp's daily brackets: Mercury and Venus conjunctions, Mars through Neptune all four
// angles, Pluto conjunctions and oppositions.
// Usage: relative > rows "0 <body> <kind> <UT seconds> <Delta T>" (as naoj_events)
#include <initializer_list>
#define main annual_tables
#include "naoj_events.cpp"
#undef main
int main(){
    for(int id:{1,2,4,5,6,7,8,9})
        planets(0,id,mdc::kMinSupportedTimeSeconds,mdc::kMaxSupportedTimeSeconds);
}
