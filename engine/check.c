#include <string.h>
#include <stdio.h>
typedef unsigned char Byte;
int moi_codes_make(int,const Byte*,int,int,Byte*,int,int*);
int moi_codes_read(const Byte*,int,int,int,int,int,Byte*,int,int*);
int main(void) {
    static Byte modules[131072], pixels[2097152], out[16384];
    const char* values[] = {"Caf\xc3\xa9", "ABC123", "MOI-2026", "96385074", "4006381333931", "036000291452", "04252614"};
    for (int i=0; i<7; ++i) {
        int shape[2], kind = -1;
        fprintf(stderr, "Round trip %d\n",i);
        if (!moi_codes_make(i,(const Byte*)values[i],(int)strlen(values[i]),2,modules,sizeof modules,shape)) return 1;
        int w = 4*(shape[0]+24), h = 4*(shape[1]+24);
        if (w > (int)sizeof pixels/h) return 2;
        memset(pixels,255,w*h);
        for (int y=0; y<shape[1]*4; ++y)
            for (int x=0; x<shape[0]*4; ++x)
                if (modules[(y/4)*shape[0]+x/4]) pixels[(y+48)*w+x+48] = 0;
        int n = moi_codes_read(pixels,w*h,w,h,w,1,out,sizeof out,&kind);
        if (n <= 0 || n >= (int)sizeof out) return 3;
        out[n] = 0;
        fprintf(stderr, "Got %d: %s\n",kind,out);
        if (i != kind || strcmp(values[i],(char*)out)) return 4;
    }
    return 0;
}
