#include <tamtypes.h>
#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <libpad.h>
#include <gsKit.h>
#include <dmaKit.h>
#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>
#include <math.h>

static const u8 *font8x8 = (const u8 *)
    "\x00\x00\x00\x00\x00\x00\x00\x00\x18\x18\x18\x18\x18\x00\x18\x00\x6C\x6C\x00\x00\x00\x00\x00\x00"
    "\x36\x7F\x36\x36\x7F\x36\x00\x00\x0C\x3E\x03\x1E\x30\x1F\x0C\x00\x63\x33\x18\x0C\x66\x63\x00\x00"
    "\x1C\x36\x1C\x6E\x3B\x33\x6E\x00\x06\x06\x03\x00\x00\x00\x00\x00\x18\x0C\x06\x06\x06\x0C\x18\x00"
    "\x06\x0C\x18\x18\x18\x0C\x06\x00\x00\x66\x3C\xFF\x3C\x66\x00\x00\x00\x0C\x0C\x3F\x0C\x0C\x00\x00"
    "\x00\x00\x00\x00\x00\x0C\x0C\x06\x00\x00\x00\x3F\x00\x00\x00\x00\x00\x00\x00\x00\x00\x0C\x0C\x00"
    "\x60\x30\x18\x0C\x06\x03\x00\x00\x3E\x63\x73\x7B\x6F\x67\x3E\x00\x0C\x0E\x0C\x0C\x0C\x0C\x3F\x00"
    "\x1E\x33\x30\x1C\x06\x33\x3F\x00\x1E\x33\x30\x1C\x30\x33\x1E\x00\x38\x3C\x36\x33\x7F\x30\x78\x00"
    "\x3F\x03\x1F\x30\x30\x33\x1E\x00\x1C\x06\x03\x1F\x33\x33\x1E\x00\x3F\x33\x30\x18\x0C\x0C\x0C\x00"
    "\x1E\x33\x33\x1E\x33\x33\x1E\x00\x1E\x33\x33\x3E\x30\x18\x0E\x00\x00\x0C\x0C\x00\x00\x0C\x0C\x00"
    "\x00\x0C\x0C\x00\x00\x0C\x0C\x06\x18\x0C\x06\x03\x06\x0C\x18\x00\x00\x00\x3F\x00\x00\x3F\x00\x00"
    "\x06\x0C\x18\x30\x18\x0C\x06\x00\x1E\x33\x30\x18\x0C\x00\x0C\x00\x3E\x63\x7B\x7B\x7B\x03\x1E\x00"
    "\x0C\x1E\x33\x33\x3F\x33\x33\x00\x3F\x66\x66\x3E\x66\x66\x3F\x00\x3C\x66\x03\x03\x03\x66\x3C\x00"
    "\x1F\x36\x66\x66\x66\x36\x1F\x00\x7F\x46\x16\x1E\x16\x46\x7F\x00\x7F\x46\x16\x1E\x16\x06\x0F\x00"
    "\x3C\x66\x03\x03\x73\x66\x7C\x00\x33\x33\x33\x3F\x33\x33\x33\x00\x1E\x0C\x0C\x0C\x0C\x0C\x1E\x00"
    "\x78\x30\x30\x30\x33\x33\x1E\x00\x67\x66\x36\x1E\x36\x66\x67\x00\x0F\x06\x06\x06\x46\x66\x7F\x00"
    "\x63\x77\x7F\x7F\x6B\x63\x63\x00\x63\x67\x6F\x7B\x73\x63\x63\x00\x1C\x36\x63\x63\x63\x36\x1C\x00"
    "\x3F\x66\x66\x3E\x06\x06\x0F\x00\x1E\x33\x33\x33\x3B\x1E\x38\x00\x3F\x66\x66\x3E\x36\x66\x67\x00"
    "\x1E\x33\x07\x0E\x38\x33\x1E\x00\x3F\x2D\x0C\x0C\x0C\x0C\x1E\x00\x33\x33\x33\x33\x33\x33\x3F\x00"
    "\x33\x33\x33\x33\x33\x1E\x0C\x00\x63\x63\x63\x6B\x7F\x77\x63\x00\x63\x63\x36\x1C\x1C\x36\x63\x00"
    "\x33\x33\x33\x1E\x0C\x0C\x1E\x00\x7F\x61\x30\x18\x0C\x46\x7F\x00\x1E\x06\x06\x06\x06\x06\x1E\x00"
    "\x03\x06\x0C\x18\x30\x60\x00\x00\x1E\x18\x18\x18\x18\x18\x1E\x00\x08\x1C\x36\x63\x00\x00\x00\x00"
    "\x00\x00\x00\x00\x00\x00\x00\xFF\x0C\x0C\x18\x00\x00\x00\x00\x00\x00\x00\x1E\x30\x3E\x33\x6E\x00"
    "\x07\x06\x06\x3E\x66\x66\x3B\x00\x00\x00\x1E\x33\x03\x33\x1E\x00\x38\x30\x30\x3E\x33\x33\x6E\x00"
    "\x00\x00\x1E\x33\x3F\x03\x1E\x00\x1C\x36\x06\x0F\x06\x06\x0F\x00\x00\x00\x6E\x33\x33\x3E\x30\x1F"
    "\x07\x06\x36\x6E\x66\x66\x67\x00\x0C\x00\x0E\x0C\x0C\x0C\x1E\x00\x30\x00\x30\x30\x30\x33\x33\x1E"
    "\x07\x06\x66\x36\x1E\x36\x67\x00\x0E\x0C\x0C\x0C\x0C\x0C\x1E\x00\x00\x00\x33\x7F\x7F\x6B\x63\x00"
    "\x00\x00\x1F\x33\x33\x33\x33\x00\x00\x00\x1E\x33\x33\x33\x1E\x00\x00\x00\x3B\x66\x66\x3E\x06\x0F"
    "\x00\x00\x6E\x33\x33\x3E\x30\x78\x00\x00\x3B\x6E\x66\x06\x0F\x00\x00\x00\x3E\x03\x1E\x30\x1F\x00"
    "\x08\x0C\x3E\x0C\x0C\x2C\x18\x00\x00\x00\x33\x33\x33\x33\x6E\x00\x00\x00\x33\x33\x33\x1E\x0C\x00"
    "\x00\x00\x63\x6B\x7F\x7F\x36\x00\x00\x00\x63\x36\x1C\x36\x63\x00\x00\x00\x33\x33\x33\x3E\x30\x1F"
    "\x00\x00\x3F\x19\x0C\x26\x3F\x00\x38\x0C\x0C\x07\x0C\x0C\x38\x00\x18\x18\x18\x00\x18\x18\x18\x00"
    "\x07\x0C\x0C\x38\x0C\x0C\x07\x00\x6E\x3B\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00\x00";

typedef struct { int wave, score, level, fireRate, damage, hp, maxHp; float moveSpeed; } VampSave;
typedef struct { float x, y, hp, maxHp, speed; int active, isBoss; } VampEnemy;
typedef struct { float x, y, vx, vy; int active; } VampBullet;

static void drawStr(GSGLOBAL *gs, int x, int y, int scale, const char *s, u64 col) {
    for (int i = 0; *(s + i); i++) {
        int c = (unsigned char)(*(s + i)) - 32;
        if (c < 0 || c >= 96) continue;
        for (int row = 0; row < 8; row++) {
            u8 bits = *(font8x8 + (c * 8 + row));
            for (int colBit = 0; colBit < 8; colBit++) {
                if (bits & (1 << colBit)) {
                    int px = x + (i * 8 + colBit) * scale;
                    int py = y + row * scale;
                    gsKit_prim_sprite(gs, px, py, px + scale, py + scale, 1, col);
                }
            }
        }
    }
}

static void saveGame(VampSave *s) {
    FILE *f = fopen("mc0:/vampire.sav", "wb");
    if (!f) f = fopen("mass:/vampire.sav", "wb");
    if (f) { fwrite(s, sizeof(VampSave), 1, f); fclose(f); }
}

static int loadGame(VampSave *s) {
    FILE *f = fopen("mc0:/vampire.sav", "rb");
    if (!f) f = fopen("mass:/vampire.sav", "rb");
    if (f) { fread(s, sizeof(VampSave), 1, f); fclose(f); return 1; }
    return 0;
}

int main(int argc, char **argv) {
    SifInitRpc(0);
    SifLoadModule("rom0:SIO2MAN", 0, NULL);
    SifLoadModule("rom0:PADMAN", 0, NULL);
    padInit(0);
    char *padBuf = memalign(64, 256);
    padPortOpen(0, 0, padBuf);

    dmaKit_init(D_CTRL_RELE_OFF, D_CTRL_MFD_OFF, D_CTRL_STS_UNSPEC, D_CTRL_STD_OFF, D_CTRL_RCYC_8, 1 << DMA_CHANNEL_GIF);
    dmaKit_chan_init(DMA_CHANNEL_GIF);

    GSGLOBAL *gs = gsKit_init_global();
    gs->PSM = GS_PSM_CT24;
    gs->PSMZ = GS_PSMZ_16S;
    gs->DoubleBuffering = GS_SETTING_ON;
    gs->ZBuffering = GS_SETTING_OFF;
    gsKit_init_screen(gs);
    gsKit_mode_switch(gs, GS_ONESHOT);

    VampSave game = {1, 0, 1, 22, 15, 100, 100, 3.2f};
    VampEnemy *enemies = calloc(18, sizeof(VampEnemy));
    VampBullet *bullets = calloc(20, sizeof(VampBullet));
    char *hud = malloc(64);
    int state = 0;
    int menuOpt = 0, upgOpt = 0, hasSave = loadGame(&game);
    float px = 320.0f, py = 224.0f;
    int shootTimer = 0, spawnTimer = 0, killsInWave = 0, bossActive = 0, msgTimer = 0;
    u32 oldPad = 0;
    struct padButtonStatus buttons;

    while (1) {
        u32 pad = 0;
        if (padGetState(0, 0) == PAD_STATE_STABLE) {
            if (padRead(0, 0, &buttons) != 0) pad = 0xffff ^ buttons.btns;
        }
        u32 pressed = pad & ~oldPad;
        oldPad = pad;

        gsKit_clear(gs, GS_SETREG_RGBAQ(15, 15, 25, 0, 0));
        gsKit_prim_sprite(gs, 16, 40, 624, 432, 1, GS_SETREG_RGBAQ(28, 28, 45, 0, 0));

        if (state == 0) {
            drawStr(gs, 130, 100, 2, "=== VAMPIRE ASCII PS2 ===", GS_SETREG_RGBAQ(255, 215, 0, 0, 0));
            u64 c0 = (menuOpt == 0) ? GS_SETREG_RGBAQ(0, 255, 180, 0, 0) : GS_SETREG_RGBAQ(180, 180, 180, 0, 0);
            u64 c1 = (menuOpt == 1) ? GS_SETREG_RGBAQ(0, 255, 180, 0, 0) : GS_SETREG_RGBAQ(100, 100, 100, 0, 0);
            drawStr(gs, 200, 190, 2, menuOpt == 0 ? "> NOVO JOGO" : "  NOVO JOGO", c0);
            drawStr(gs, 200, 230, 2, menuOpt == 1 ? "> CONTINUAR" : "  CONTINUAR", c1);
            drawStr(gs, 160, 320, 2, "APERTE (X) PARA INICIAR", GS_SETREG_RGBAQ(150, 150, 190, 0, 0));

            if ((pressed & (PAD_UP | PAD_DOWN)) && hasSave) menuOpt = !menuOpt;
            if (pressed & PAD_CROSS) {
                if (menuOpt == 0) game = (VampSave){1, 0, 1, 22, 15, 100, 100, 3.2f};
                else if (hasSave) { loadGame(&game); game.hp = game.maxHp; }
                memset(enemies, 0, 18 * sizeof(VampEnemy));
                memset(bullets, 0, 20 * sizeof(VampBullet));
                px = 320.0f; py = 224.0f; killsInWave = 0; bossActive = 0; state = 1;
            }
        } else if (state == 2) {
            gsKit_prim_sprite(gs, 90, 95, 550, 345, 1, GS_SETREG_RGBAQ(20, 20, 38, 0, 0));
            drawStr(gs, 150, 115, 2, "SUBIU DE NIVEL! ESCOLHA:", GS_SETREG_RGBAQ(255, 215, 0, 0, 0));
            u64 u0 = (upgOpt == 0) ? GS_SETREG_RGBAQ(0, 255, 180, 0, 0) : GS_SETREG_RGBAQ(180, 180, 180, 0, 0);
            u64 u1 = (upgOpt == 1) ? GS_SETREG_RGBAQ(0, 255, 180, 0, 0) : GS_SETREG_RGBAQ(180, 180, 180, 0, 0);
            u64 u2 = (upgOpt == 2) ? GS_SETREG_RGBAQ(0, 255, 180, 0, 0) : GS_SETREG_RGBAQ(180, 180, 180, 0, 0);
            drawStr(gs, 130, 175, 2, upgOpt == 0 ? "> + VELOCIDADE DE TIRO" : "  + VELOCIDADE DE TIRO", u0);
            drawStr(gs, 130, 215, 2, upgOpt == 1 ? "> + DANO E VIDA MAXIMA" : "  + DANO E VIDA MAXIMA", u1);
            drawStr(gs, 130, 255, 2, upgOpt == 2 ? "> + VELOCIDADE DE CORRIDA" : "  + VELOCIDADE DE CORRIDA", u2);
            drawStr(gs, 170, 310, 2, "(X) CONFIRMAR ESCOLHA", GS_SETREG_RGBAQ(150, 150, 190, 0, 0));

            if (pressed & PAD_UP) upgOpt = (upgOpt + 2) % 3;
            if (pressed & PAD_DOWN) upgOpt = (upgOpt + 1) % 3;
            if (pressed & PAD_CROSS) {
                if (upgOpt == 0 && game.fireRate > 5) game.fireRate -= 3;
                if (upgOpt == 1) { game.damage += 6; game.maxHp += 20; game.hp = game.maxHp; }
                if (upgOpt == 2 && game.moveSpeed < 6.0f) game.moveSpeed += 0.45f;
                state = 1;
            }
        } else {
            if ((pad & PAD_LEFT) && px > 24) px -= game.moveSpeed;
            if ((pad & PAD_RIGHT) && px < 600) px += game.moveSpeed;
            if ((pad & PAD_UP) && py > 48) py -= game.moveSpeed;
            if ((pad & PAD_DOWN) && py < 410) py += game.moveSpeed;
            if (pressed & PAD_START) state = 0;

            int spawnDelay = 65 - (game.wave * 2);
            if (spawnDelay < 28) spawnDelay = 28;
            if (++spawnTimer >= spawnDelay) {
                spawnTimer = 0;
                for (int i = 0; i < 18; i++) {
                    VampEnemy *e = enemies + i;
                    if (!e->active) {
                        int s = rand() % 4;
                        e->x = (s == 0) ? 24 : (s == 1) ? 605 : (30 + rand() % 570);
                        e->y = (s == 2) ? 48 : (s == 3) ? 415 : (55 + rand() % 350);
                        e->isBoss = 0;
                        e->maxHp = 18 + game.wave * 6;
                        e->hp = e->maxHp;
e->speed = 0.95f + game.wave * 0.06f;
e->active = 1;
break;
}
}
}
if (++shootTimer >= game.fireRate) {
shootTimer = 0;
int target = -1; float best = 99999.0f;
for (int i = 0; i < 18; i++) {
VampEnemy *e = enemies + i;
if (e->active) {
float dx = e->x - px, dy = e->y - py;
float d = sqrtf(dx * dx + dy * dy);
if (d < best) { best = d; target = i; }
}
}
if (target != -1) {
VampEnemy *t = enemies + target;
for (int b = 0; b < 20; b++) {
VampBullet *bl = bullets + b;
if (!bl->active) {
float dx = t->x - px, dy = t->y - py;
float l = sqrtf(dx * dx + dy * dy);
*bl = (VampBullet){px, py, (dx / l) * 6.5f, (dy / l) * 6.5f, 1};
break;
}
}
}
}
for (int b = 0; b < 20; b++) {
VampBullet *bl = bullets + b;
if (!bl->active) continue;
bl->x += bl->vx; bl->y += bl->vy;
if (bl->x < 18 || bl->x > 615 || bl->y < 42 || bl->y > 425) {
bl->active = 0; continue;
}
drawStr(gs, (int)bl->x, (int)bl->y, 2, "", GS_SETREG_RGBAQ(255, 230, 40, 0, 0));
}
for (int i = 0; i < 18; i++) {
VampEnemy *e = enemies + i;
if (!e->active) continue;
float dx = px - e->x, dy = py - e->y;
float l = sqrtf(dx * dx + dy * dy);
if (l > 1.0f) { e->x += (dx / l) * e->speed; e->y += (dy / l) * e->speed; }
if (l < (e->isBoss ? 22.0f : 14.0f)) {
game.hp -= e->isBoss ? 2 : 1;
if (game.hp <= 0) { state = 0; hasSave = loadGame(&game); }
}
for (int b = 0; b < 20; b++) {
VampBullet *bl = bullets + b;
if (!bl->active) continue;
if (fabsf(bl->x - e->x) < 16 && fabsf(bl->y - e->y) < 16) {
bl->active = 0;
e->hp -= game.damage;
if (e->hp <= 0) {
int wasBoss = e->isBoss;
e->active = 0;
game.score += wasBoss ? 150 : 10;
if (wasBoss) {
bossActive = 0;
killsInWave = 0;
game.wave++;
game.hp = game.maxHp;
saveGame(&game);
hasSave = 1;
msgTimer = 75;
} else {
killsInWave++;
if (killsInWave % 15 == 0) {
game.level++;
upgOpt = 0;
state = 2;
if (!bossActive) {
bossActive = 1;
*e = (VampEnemy){320.0f, 65.0f, 140.0f * game.wave, 140.0f * game.wave, 0.85f, 1, 1};
}
}
}
}
break;
}
}
if (e->isBoss) {
int barW = (int)((e->hp / e->maxHp) * 52);
gsKit_prim_sprite(gs, (int)e->x - 4, (int)e->y - 8, (int)e->x - 4 + barW, (int)e->y - 3, 1, GS_SETREG_RGBAQ(200, 0, 255, 0, 0));
drawStr(gs, (int)e->x, (int)e->y, 2, "(B)", GS_SETREG_RGBAQ(230, 80, 255, 0, 0));
} else {
u64 c = (game.wave % 2 == 0) ? GS_SETREG_RGBAQ(255, 80, 80, 0, 0) : GS_SETREG_RGBAQ(80, 255, 100, 0, 0);
drawStr(gs, (int)e->x, (int)e->y, 2, "z", c);
}
}
gsKit_prim_sprite(gs, (int)px - 2, (int)py - 2, (int)px + 18, (int)py + 18, 1, GS_SETREG_RGBAQ(0, 120, 255, 0, 0));
drawStr(gs, (int)px, (int)py, 2, "@", GS_SETREG_RGBAQ(255, 255, 255, 0, 0));
gsKit_prim_sprite(gs, 16, 12, 166, 28, 1, GS_SETREG_RGBAQ(120, 20, 20, 0, 0));
gsKit_prim_sprite(gs, 16, 12, 16 + (game.hp * 150) / game.maxHp, 28, 1, GS_SETREG_RGBAQ(40, 220, 80, 0, 0));
sprintf(hud, "ONDA:%d NV:%d PTS:%d (START:MENU)", game.wave, game.level, game.score);
drawStr(gs, 180, 14, 1, hud, GS_SETREG_RGBAQ(255, 255, 255, 0, 0));
if (msgTimer > 0) {
msgTimer--;
drawStr(gs, 110, 200, 2, "CHEFAO DERROTADO! SALVO!", GS_SETREG_RGBAQ(80, 255, 180, 0, 0));
}
}
gsKit_queue_exec(gs);
gsKit_sync_flip(gs);
}
return 0;
}
