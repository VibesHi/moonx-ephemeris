// Extend D's sample over the full clock domain. Use the same signed crossings,
// including inferior/superior distinctions. Pluto uses conjunction and opposition.
#include <initializer_list>
#define main annual_tables
#include "../D/events.cpp"
#undef main
int main(){
    for(int id:{1,2,4,5,6,7,8,9})
        planets(0,id,mdc::kMinSupportedTimeSeconds,mdc::kMaxSupportedTimeSeconds);
}
