#pragma once
#include <cstdint>
#include <cstring>
#include <cmath>
#include <cstdio>
#include <cctype>
#include <string>
#include <algorithm>
#include <ctime>
typedef std::string String;
using std::min; using std::max; using std::isnan;
#define PROGMEM
#define IRAM_ATTR
inline uint16_t pgm_read_word(const uint16_t* p){return *p;}
inline uint8_t pgm_read_byte(const uint8_t* p){return *p;}
extern uint32_t g_ms;
inline uint32_t millis(){return g_ms;}
template<class T,class L,class H> T constrain(T v,L lo,H hi){return v<lo?lo:(v>hi?hi:v);}

struct SerialStub{template<class...A> void printf(const char*,A...){} };
extern SerialStub Serial;
#ifndef PI
#define PI 3.14159265f
#endif
#include <cstdlib>
inline long random(long a, long b) { return a + rand() % (b - a); }
