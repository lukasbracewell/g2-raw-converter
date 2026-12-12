#include <libraw/libraw.h>
#include <emscripten.h>
#include <cstring>
static LibRaw r;
extern "C" {
EMSCRIPTEN_KEEPALIVE int decode(unsigned char* p,int n){r.recycle();int e=r.open_buffer(p,n);if(e)return e;if((e=r.unpack()))return e;return r.imgdata.rawdata.raw_image?0:-998;}
EMSCRIPTEN_KEEPALIVE unsigned short* pixels(){return r.imgdata.rawdata.raw_image;}
EMSCRIPTEN_KEEPALIVE int info(int i){auto&s=r.imgdata.sizes;auto&c=r.imgdata.color;switch(i){case 0:return s.raw_width;case 1:return s.raw_height;case 2:return s.left_margin;case 3:return s.top_margin;case 4:return s.width;case 5:return s.height;case 6:return c.maximum;case 7:return s.raw_pitch/2;default:return 0;}}
EMSCRIPTEN_KEEPALIVE int cfa(int i){int k=r.COLOR((i/2-r.imgdata.sizes.top_margin)&1,(i%2-r.imgdata.sizes.left_margin)&1);char c=r.imgdata.idata.cdesc[k];return c=='R'?0:c=='B'?2:1;}
EMSCRIPTEN_KEEPALIVE double matrix(int i){auto &c=r.imgdata.color; bool valid=false; for(int j=0;j<3;j++)for(int k=0;k<3;k++)if(c.cam_xyz[j][k]!=0)valid=true; if(valid)return c.cam_xyz[i/3][i%3]; static const double g2[9]={0.9087,-0.2693,-0.1049,-0.6715,1.4359,0.3148,-0.1272,0.298,0.5239}; return g2[i];}
EMSCRIPTEN_KEEPALIVE double wb(int i){return r.imgdata.color.cam_mul[i];}
EMSCRIPTEN_KEEPALIVE int black(int i){int k=r.COLOR((i/2-r.imgdata.sizes.top_margin)&1,(i%2-r.imgdata.sizes.left_margin)&1);return r.imgdata.color.black+r.imgdata.color.cblack[k];}
}