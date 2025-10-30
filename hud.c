// Contributed by Hamam Khalouf: implemented VGA rendering, hardware configuration, and interrupt/timer systems.
#include "platform.h"
#include "vga.h"
#include "hud.h"

static const uint8_t font3x5[][5] = {
/* ' ' */ {0x00,0x00,0x00,0x00,0x00},
/* '0' */ {0x07,0x05,0x05,0x05,0x07},
/* '1' */ {0x02,0x06,0x02,0x02,0x07},
/* '2' */ {0x07,0x01,0x07,0x04,0x07},
/* '3' */ {0x07,0x01,0x07,0x01,0x07},
/* '4' */ {0x05,0x05,0x07,0x01,0x01},
/* '5' */ {0x07,0x04,0x07,0x01,0x07},
/* '6' */ {0x07,0x04,0x07,0x05,0x07},
/* '7' */ {0x07,0x01,0x01,0x02,0x02},
/* '8' */ {0x07,0x05,0x07,0x05,0x07},
/* '9' */ {0x07,0x05,0x07,0x01,0x07},
/* 'A' */ {0x07,0x05,0x07,0x05,0x05},
/* 'C' */ {0x07,0x04,0x04,0x04,0x07},
/* 'E' */ {0x07,0x04,0x07,0x04,0x07},
/* 'I' */ {0x07,0x02,0x02,0x02,0x07},
/* 'L' */ {0x04,0x04,0x04,0x04,0x07},
/* 'O' */ {0x07,0x05,0x05,0x05,0x07},
/* 'T' */ {0x07,0x02,0x02,0x02,0x02},
/* 'V' */ {0x05,0x05,0x05,0x05,0x02},
/* 'X' */ {0x05,0x05,0x02,0x05,0x05},
/* ':' */ {0x00,0x02,0x00,0x02,0x00},
};

static int idx_of(char ch){
    if (ch==' ') return 0;
    if (ch>='0'&&ch<='9') return 1+(ch-'0');
    switch(ch){
        case 'A': return 11; case 'C': return 12; case 'E': return 13; case 'I': return 14;
        case 'L': return 15; case 'O': return 16; case 'T': return 17; case 'V': return 18;
        case 'X': return 19; case ':': return 20;
    }
    return 0;
}

static void draw_glyph3x5(int x,int y,int idx,uint8_t col){
    for (int ry=0; ry<5; ++ry){
        uint8_t row = font3x5[idx][ry];
        for(int rx=0; rx<3; ++rx){
            if (row & (1<<(2-rx))) vga_putpixel(x+rx,y+ry,col);
        }
    }
}

void hud_draw_label(int x,int y,const char* txt){
    uint8_t c = rgb332(0xFF,0xFF,0xFF);
    for (int i=0; txt && txt[i]; ++i){
        int ix = idx_of(txt[i]);
        draw_glyph3x5(x, y, ix, c);
        x += 4;
    }
}

void hud_draw_uint(int x,int y,unsigned v){
    char buf[12]; int n=0;
    if (v==0){ draw_glyph3x5(x,y, idx_of('0'), rgb332(0xFF,0xFF,0xFF)); return; }
    while (v && n<11){ buf[n++] = '0' + (v%10); v/=10; }
    for (int i=n-1;i>=0;--i){ draw_glyph3x5(x, y, idx_of(buf[i]), rgb332(0xFF,0xFF,0xFF)); x+=4; }
}

void hud_draw_bar(unsigned active, unsigned coll_frame, unsigned coll_total){
    uint8_t bg=rgb332(0x20,0x20,0x20);
    vga_fillrect(0,VGA_H-10,VGA_W,10,bg);
    int x=4, y=VGA_H-9;
    hud_draw_label(x,y,"ACT:"); x+=16;
    hud_draw_uint(x,y,active);  x+=16;
    hud_draw_label(x,y,"COL:"); x+=16;
    hud_draw_uint(x,y,coll_frame); x+=16;
    hud_draw_label(x,y,"TOT:"); x+=16;
    hud_draw_uint(x,y,coll_total);
}