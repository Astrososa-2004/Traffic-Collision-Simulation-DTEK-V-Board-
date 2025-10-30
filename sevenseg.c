// Contributed by Hamam Khalouf: implemented VGA rendering, hardware configuration, and interrupt/timer systems.
#include <stdint.h>
#include "platform.h"
#include "sevenseg.h"

/* NOTE: addresses HEX5..HEX0 left->right; change ORDER if your board is reversed */
#define HEX_BASE 0x04000050u
static const uint32_t ADDR[6] = {
    HEX_BASE+5*4, HEX_BASE+4*4, HEX_BASE+3*4, HEX_BASE+2*4, HEX_BASE+1*4, HEX_BASE+0*4
}; /* [0] leftmost .. [5] rightmost */

static inline uint8_t seg_onmask(char ch){
    /* segments: a b c d e f g -> bit positions 0..6; return mask of ON segments */
    switch(ch){
        case '0': return 0b0111111;
        case '1': return 0b0000110;
        case '2': return 0b1011011;
        case '3': return 0b1001111;
        case '4': return 0b1100110;
        case '5': return 0b1101101;
        case '6': return 0b1111101;
        case '7': return 0b0000111;
        case '8': return 0b1111111;
        case '9': return 0b1101111;
        case 'A': return 0b1110111;
        case 'C': return 0b0111001;
        case 'E': return 0b1111001;
        case 'F': return 0b1110001;
        case 'H': return 0b1110110;
        case 'L': return 0b0111000;
        case 'O': return 0b0111111;
        case 'R': return 0b1010000; /* minimal */
        case 'S': return 0b1101101;
        case 'T': return 0b1111000;
        case 'U': return 0b0111110;
        case '-': return 0b1000000;
        case ' ': default: return 0;
    }
}
static inline uint8_t encode_active_low(char ch){
    /* Map g f e d c b a => bits 6..0 active-low */
    uint8_t on = seg_onmask(ch);  /* a..g in bits 0..6 with 1=on */
    uint8_t gfedcba = 0;
    for (int b=0;b<7;b++) if (on & (1<<b)) gfedcba |= (1<<(6-b));
    return (uint8_t)(~gfedcba) & 0x7F;
}
void sevenseg_raw_write(int idx, uint8_t raw){ REG32(ADDR[idx]) = raw; }
void sevenseg_clear(void){ for (int i=0;i<6;i++) sevenseg_raw_write(i, 0x7F); }

void sevenseg_init(void){ sevenseg_clear(); }

/* Show MM:SS as M M : S S (center two) */
void sevenseg_show_time_mmss(uint8_t mm, uint8_t ss){
    char c[6] = {' ',' ', ' ', ' ', ' ',' '};
    c[1] = (char)('0' + ((mm/10)%10));
    c[2] = (char)('0' + (mm%10));
    c[3] = (char)('0' + ((ss/10)%10));
    c[4] = (char)('0' + (ss%10));
    for (int i=0;i<6;i++) sevenseg_raw_write(i, encode_active_low(c[i]));
}
void sevenseg_show_start(void){
    char s[6] = {'S','T','A','R','T',' '};
    for (int i=0;i<6;i++) sevenseg_raw_write(i, encode_active_low(s[i]));
}
void sevenseg_show_crash(void){
    char s[6] = {'C','R','A','S','H',' '};
    for (int i=0;i<6;i++) sevenseg_raw_write(i, encode_active_low(s[i]));
}
void sevenseg_show_ulose(void){
    char s[6] = {'U',' ','L','O','S','E'}; /* "U LOSE" */
    for (int i=0;i<6;i++) sevenseg_raw_write(i, encode_active_low(s[i]));
}