#pragma once
#include <Arduino.h>
inline uint8_t scale8(uint8_t a,uint8_t b){return (a*(b+1))>>8;}
inline uint8_t sin8(uint8_t t){return (uint8_t)(128+127*sinf(t*6.2831853f/256));}
struct CRGB{ uint8_t r=0,g=0,b=0; CRGB(){} CRGB(uint8_t R,uint8_t G,uint8_t B):r(R),g(G),b(B){}
 enum{Black=0,White=0xFFFFFF,Yellow=0xFFFF00}; CRGB(int c):r(c>>16),g(c>>8),b(c){}
 CRGB& nscale8(uint8_t s){r=::scale8(r,s);g=::scale8(g,s);b=::scale8(b,s);return *this;}
 CRGB scale8(uint8_t s)const{CRGB c=*this;return c.nscale8(s);}
 CRGB& operator+=(const CRGB&o){r=std::min(255,r+o.r);g=std::min(255,g+o.g);b=std::min(255,b+o.b);return *this;}
};
