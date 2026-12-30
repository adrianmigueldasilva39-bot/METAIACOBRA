#include <string.h>
#include <tiny3d.h>
#include <io/pad.h>
#include <sysutil/sysutil.h>

static int rodando = 1;
static padData segurado[2];
static padData controle[2];
static int conectado[2] = {0, 0};
static int p2Robo = 1;

static void eventoSistema(u64 status, u64 param, void *usrdata) {
    (void)param;
    (void)usrdata;
    if (status == SYSUTIL_EXIT_GAME) rodando = 0;
}

static void lerControles(void) {
    padInfo info;
    ioPadGetInfo(&info);
    for (int i = 0; i < 2; i++) {
        padData tmp;
        memset(&tmp, 0, sizeof(tmp));
        if (info.status[i] && ioPadGetData(i, &tmp) == 0) {
            conectado[i] = 1;
            if (tmp.len > 0) segurado[i] = tmp;
            controle[i] = segurado[i];
        } else {
            conectado[i] = 0;
            memset(&segurado[i], 0, sizeof(segurado[i]));
            memset(&controle[i], 0, sizeof(controle[i]));
        }
    }
    p2Robo = !conectado[1];
}

static void retangulo(float x, float y, float w, float h, unsigned int cor) {
    tiny3d_SetPolygon(TINY3D_QUADS);
    tiny3d_VertexPos(x, y, 65535);
    tiny3d_VertexColor(cor);
    tiny3d_VertexPos(x + w, y, 65535);
    tiny3d_VertexColor(cor);
    tiny3d_VertexPos(x + w, y + h, 65535);
    tiny3d_VertexColor(cor);
    tiny3d_VertexPos(x, y + h, 65535);
    tiny3d_VertexColor(cor);
    tiny3d_End();
}

static void desenhar(void) {
    tiny3d_Clear(0xff101820, TINY3D_CLEAR_ALL);
    tiny3d_AlphaTest(1, 0x10, TINY3D_ALPHA_FUNC_GEQUAL);
    tiny3d_BlendFunc(1, TINY3D_BLEND_FUNC_SRC_RGB_SRC_ALPHA |
                        TINY3D_BLEND_FUNC_SRC_ALPHA_SRC_ALPHA,
                        TINY3D_BLEND_FUNC_DST_RGB_ONE_MINUS_SRC_ALPHA |
                        TINY3D_BLEND_FUNC_DST_ALPHA_ZERO,
                        TINY3D_BLEND_RGB_FUNC_ADD |
                        TINY3D_BLEND_ALPHA_FUNC_ADD);
    tiny3d_Project2D();

    retangulo(64, 76, 720, 360, 0x6d3b16ff);
    retangulo(92, 104, 664, 304, 0x0b7a3eff);
    retangulo(64, 28, 28, 28, conectado[0] ? 0x35e065ff : 0xe03535ff);
    retangulo(756, 28, 28, 28, p2Robo ? 0xffd740ff : 0x35e065ff);

    tiny3d_Flip();
}

int main(void) {
    tiny3d_Init(8 * 1024 * 1024);
    ioPadInit(7);
    sysUtilRegisterCallback(SYSUTIL_EVENT_SLOT0, eventoSistema, NULL);
    memset(segurado, 0, sizeof(segurado));
    memset(controle, 0, sizeof(controle));

    while (rodando) {
        sysUtilCheckCallback();
        lerControles();
        desenhar();
    }

    ioPadEnd();
    return 0;
}