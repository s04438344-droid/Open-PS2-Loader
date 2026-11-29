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

static const u8 font8x8[] = {
    {0,0,0,0,0,0,0,0}, {0x18,0x18,0x18,0x18,0x18,0,0x18,0}, {0x6C,0x6C,0,0,0,0,0,0},
    {0x36,0x7F,0x36,0x36,0x7F,0x36,0,0}, {0x0C,0x3E,0x03,0x1E,0x30,0x1F,0x0C,0},
    {0x63,0x33,0x18,0x0C,0x66,0x63,0,0}, {0x1C,0x36,0x1C,0x6E,0x3B,0x33,0x6E,0},
    {0x06,0x06,0x03,0,0,0,0,0}, {0x18,0x0C,0x06,0x06,0x06,0x0C,0x18,0},
    {0x06,0x0C,0x18,0x18,0x18,0x0C,0x06,0}, {0,0x66,0x3C,0xFF,0x3C,0x66,0,0},
    {0,0x0C,0x0C,0x3F,0x0C,0x0C,0,0}, {0,0,0,0,0,0x0C,0x0C,0x06},
    {0,0,0,0x3F,0,0,0,0}, {0,0,0,0,0,0x0C,0x0C,0}, {0x60,0x30,0x18,0x0C,0x06,0x03,0,0},
    {0x3E,0x63,0x73,0x7B,0x6F,0x67,0x3E,0}, {0x0C,0x0E,0x0C,0x0C,0x0C,0x0C,0x3F,0},
    {0x1E,0x33,0x30,0x1C,0x06,0x33,0x3F,0}, {0x1E,0x33,0x30,0x1C,0x30,0x33,0x1E,0},
    {0x38,0x3C,0x36,0x33,0x7F,0x30,0x78,0}, {0x3F,0x03,0x1F,0x30,0x30,0x33,0x1E,0},
    {0x1C,0x06,0x03,0x1F,0x33,0x33,0x1E,0}, {0x3F,0x33,0x30,0x18,0x0C,0x0C,0x0C,0},
    {0x1E,0x33,0x33,0x1E,0x33,0x33,0x1E,0}, {0x1E,0x33,0x33,0x3E,0x30,0x18,0x0E,0},
    {0,0x0C,0x0C,0,0,0x0C,0x0C,0}, {0,0x0C,0x0C,0,0,0x0C,0x0C,0x06},
    {0x18,0x0C,0x06,0x03,0x06,0x0C,0x18,0}, {0,0,0x3F,0,0,0x3F,0,0},
    {0x06,0x0C,0x18,0x30,0x18,0x0C,0x06,0}, {0x1E,0x33,0x30,0x18,0x0C,0,0x0C,0},
    {0x3E,0x63,0x7B,0x7B,0x7B,0x03,0x1E,0}, {0x0C,0x1E,0x33,0x33,0x3F,0x33,0x33,0},
    {0x3F,0x66,0x66,0x3E,0x66,0x66,0x3F,0}, {0x3C,0x66,0x03,0x03,0x03,0x66,0x3C,0},
    {0x1F,0x36,0x66,0x66,0x66,0x36,0x1F,0}, {0x7F,0x46,0x16,0x1E,0x16,0x46,0x7F,0},
    {0x7F,0x46,0x16,0x1E,0x16,0x06,0x0F,0}, {0x3C,0x66,0x03,0x03,0x73,0x66,0x7C,0},
    {0x33,0x33,0x33,0x3F,0x33,0x33,0x33,0}, {0x1E,0x0C,0x0C,0x0C,0x0C,0x0C,0x1E,0},
    {0x78,0x30,0x30,0x30,0x33,0x33,0x1E,0}, {0x67,0x66,0x36,0x1E,0x36,0x66,0x67,0},
    {0x0F,0x06,0x06,0x06,0x46,0x66,0x7F,0}, {0x63,0x77,0x7F,0x7F,0x6B,0x63,0x63,0},
    {0x63,0x67,0x6F,0x7B,0x73,0x63,0x63,0}, {0x1C,0x36,0x63,0x63,0x63,0x36,0x1C,0},
    {0x3F,0x66,0x66,0x3E,0x06,0x06,0x0F,0}, {0x1E,0x33,0x33,0x33,0x3B,0x1E,0x38,0},
    {0x3F,0x66,0x66,0x3E,0x36,0x66,0x67,0}, {0x1E,0x33,0x07,0x0E,0x38,0x33,0x1E,0},
    {0x3F,0x2D,0x0C,0x0C,0x0C,0x0C,0x1E,0}, {0x33,0x33,0x33,0x33,0x33,0x33,0x3F,0},
    {0x33,0x33,0x33,0x33,0x33,0x1E,0x0C,0}, {0x63,0x63,0x63,0x6B,0x7F,0x77,0x63,0},
    {0x63,0x63,0x36,0x1C,0x1C,0x36,0x63,0}, {0x33,0x33,0x33,0x1E,0x0C,0x0C,0x1E,0},
    {0x7F,0x61,0x30,0x18,0x0C,0x46,0x7F,0}, {0x1E,0x06,0x06,0x06,0x06,0x06,0x1E,0},
    {0x03,0x06,0x0C,0x18,0x30,0x60,0,0}, {0x1E,0x18,0x18,0x18,0x18,0x18,0x1E,0},
    {0x08,0x1C,0x36,0x63,0,0,0,0}, {0,0,0,0,0,0,0,0xFF}, {0x0C,0x0C,0x18,0,0,0,0,0},
    {0,0,0x1E,0x30,0x3E,0x33,0x6E,0}, {0x07,0x06,0x06,0x3E,0x66,0x66,0x3B,0},
    {0,0,0x1E,0x33,0x03,0x33,0x1E,0}, {0x38,0x30,0x30,0x3e,0x33,0x33,0x6E,0},
    {0,0,0x1E,0x33,0x3f,0x03,0x1E,0}, {0x1C,0x36,0x06,0x0f,0x06,0x06,0x0F,0},
    {0,0,0x6E,0x33,0x33,0x3E,0x30,0x1F}, {0x07,0x06,0x36,0x6E,0x66,0x66,0x67,0},
    {0x0C,0,0x0E,0x0C,0x0C,0x0C,0x1E,0}, {0x30,0,0x30,0x30,0x30,0x33,0x33,0x1E},
    {0x07,0x06,0x66,0x36,0x1E,0x36,0x67,0}, {0x0E,0x0C,0x0C,0x0C,0x0C,0x0C,0x1E,0},
    {0,0,0x33,0x7F,0x7F,0x6B,0x63,0}, {0,0,0x1F,0x33,0x33,0x33,0x33,0},
    {0,0,0x1E,0x33,0x33,0x33,0x1E,0}, {0,0,0x3B,0x66,0x66,0x3E,0x06,0x0F},
    {0,0,0x6E,0x33,0x33,0x3E,0x30,0x78}, {0,0,0x3B,0x6E,0x66,0x06,0x0F,0},
    {0,0,0x3E,0x03,0x1E,0x30,0x1F,0}, {0x08,0x0C,0x3E,0x0C,0x0C,0x2C,0x18,0},
    {0,0,0x33,0x33,0x33,0x33,0x6E,0}, {0,0,0x33,0x33,0x33,0x1E,0x0C,0},
    {0,0,0x63,0x6B,0x7F,0x7F,0x36,0}, {0,0,0x63,0x36,0x1C,0x36,0x63,0},
    {0,0,0x33,0x33,0x33,0x3E,0x30,0x1F}, {0,0,0x3F,0x19,0x0C,0x26,0x3F,0},
    {0x38,0x0C,0x0C,0x07,0x0C,0x0C,0x38,0}, {0x18,0x18,0x18,0,0x18,0x18,0x18,0},
    {0x07,0x0C,0x0C,0x38,0x0C,0x0C,0x07,0}, {0x6E,0x3B,0,0,0,0,0,0}, {0,0,0,0,0,0,0,0}
};

typedef struct { int wave, score, level, fireRate, damage, hp, maxHp; float moveSpeed; } VampSave;
typedef struct { float x, y, hp, maxHp, speed; int active, isBoss; } VampEnemy;
typedef struct { float x, y, vx, vy; int active; } VampBullet;

static void drawStr(GSGLOBAL *gs, int x, int y, int scale, const char *s, u64 col) {
    for (int i = 0; s[i]; i++) {
        int c = (unsigned char)s[i] - 32;
        if (c < 0 || c >= 96) continue;
        for (int row = 0; row < 8; row++) {
            u8 bits = font8x8[c][row];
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

int main(int argc, char *argv[]) {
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
    int state = 0; // 0 = Menu, 1 = Jogando, 2 = Escolha de Upgrade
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
            // TELA DE ESCOLHA DE MELHORIA AO SUBIR DE NIVEL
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

            // Spawn controlado de inimigos comuns (maximo 18 na tela)
            int spawnDelay = 65 - (game.wave * 2);
if (spawnDelay < 28) spawnDelay = 28;
if (++spawnTimer >= spawnDelay) {
spawnTimer = 0;
for (int i = 0; i < 18; i++) {
if (!enemies[i].active) {
int s = rand() % 4;
enemies[i].x = (s == 0) ? 24 : (s == 1) ? 605 : (30 + rand() % 570);
enemies[i].y = (s == 2) ? 48 : (s == 3) ? 415 : (55 + rand() % 350);
enemies[i].isBoss = 0;
enemies[i].maxHp = 18 + game.wave * 6;
enemies[i].hp = enemies[i].maxHp;
enemies[i].speed = 0.95f + game.wave * 0.06f;
enemies[i].active = 1;
break;
}
}
}
if (++shootTimer >= game.fireRate) {
shootTimer = 0;
int target = -1; float best = 99999.0f;
for (int i = 0; i < 18; i++) {
if (enemies[i].active) {
float dx = enemies[i].x - px, dy = enemies[i].y - py;
float d = sqrtf(dx * dx + dy * dy);
if (d < best) { best = d; target = i; }
}
}
if (target != -1) {
for (int b = 0; b < 20; b++) {
if (!bullets[b].active) {
float dx = enemies[target].x - px, dy = enemies[target].y - py;
float l = sqrtf(dx * dx + dy * dy);
bullets[b] = (VampBullet){px, py, (dx / l) * 6.5f, (dy / l) * 6.5f, 1};
break;
}
}
}
}
for (int b = 0; b < 20; b++) {
if (!bullets[b].active) continue;
bullets[b].x += bullets[b].vx; bullets[b].y += bullets[b].vy;
if (bullets[b].x < 18 || bullets[b].x > 615 || bullets[b].y < 42 || bullets[b].y > 425) {
bullets[b].active = 0; continue;
}
drawStr(gs, (int)bullets[b].x, (int)bullets[b].y, 2, "*", GS_SETREG_RGBAQ(255, 230, 40, 0, 0));
}
for (int i = 0; i < 18; i++) {
if (!enemies[i].active) continue;
float dx = px - enemies[i].x, dy = py - enemies[i].y;
float l = sqrtf(dx * dx + dy * dy);
if (l > 1.0f) { enemies[i].x += (dx / l) * enemies[i].speed; enemies[i].y += (dy / l) * enemies[i].speed; }
if (l < (enemies[i].isBoss ? 22.0f : 14.0f)) {
game.hp -= enemies[i].isBoss ? 2 : 1;
if (game.hp <= 0) { state = 0; hasSave = loadGame(&game); }
}
for (int b = 0; b < 20; b++) {
if (!bullets[b].active) continue;
if (fabsf(bullets[b].x - enemies[i].x) < 16 && fabsf(bullets[b].y - enemies[i].y) < 16) {
bullets[b].active = 0;
enemies[i].hp -= game.damage;
if (enemies[i].hp <= 0) {
int wasBoss = enemies[i].isBoss;
enemies[i].active = 0;
game.score += wasBoss ? 150 : 10;
if (wasBoss) {
// SO SALVA E AVANCA ONDA DEPOIS DE DERROTAR O CHEFAO
bossActive = 0;
killsInWave = 0;
game.wave++;
game.hp = game.maxHp;
saveGame(&game);
hasSave = 1;
msgTimer = 75;
} else {
killsInWave++;
// Sobe de nivel a cada 15 abates e abre escolha de poder
if (killsInWave % 15 == 0) {
game.level++;
upgOpt = 0;
state = 2;
// Spawna 1 unico chefao se nao houver nenhum ativo
if (!bossActive) {
bossActive = 1;
enemies[i] = (VampEnemy){320.0f, 65.0f, 140.0f * game.wave, 140.0f * game.wave, 0.85f, 1, 1};
}
}
}
}
break;
}
}
if (enemies[i].isBoss) {
int barW = (int)((enemies[i].hp / enemies[i].maxHp) * 52);
gsKit_prim_sprite(gs, (int)enemies[i].x - 4, (int)enemies[i].y - 8, (int)enemies[i].x - 4 + barW, (int)enemies[i].y - 3, 1, GS_SETREG_RGBAQ(200, 0, 255, 0, 0));
drawStr(gs, (int)enemies[i].x, (int)enemies[i].y, 2, "(B)", GS_SETREG_RGBAQ(230, 80, 255, 0, 0));
} else {
u64 c = (game.wave % 2 == 0) ? GS_SETREG_RGBAQ(255, 80, 80, 0, 0) : GS_SETREG_RGBAQ(80, 255, 100, 0, 0);
drawStr(gs, (int)enemies[i].x, (int)enemies[i].y, 2, "z", c);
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
