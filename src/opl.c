#include "include/opl.h"
#include "include/renderman.h"
#include "include/fntsys.h"
#include "include/pad.h"
#include "include/ioman.h"
#include "include/themes.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int wave, score, level, fireRate, hp, maxHp;
} VampSave;

typedef struct {
    float x, y, hp, maxHp, speed;
    int active, isBoss;
} VampEnemy;

typedef struct {
    float x, y, vx, vy;
    int active;
} VampBullet;

static void saveVampGame(VampSave *s) {
    FILE *f = fopen("mc0:/vampire.sav", "wb");
    if (!f) f = fopen("mass:/vampire.sav", "wb");
    if (f) { fwrite(s, sizeof(VampSave), 1, f); fclose(f); }
}

static int loadVampGame(VampSave *s) {
    FILE *f = fopen("mc0:/vampire.sav", "rb");
    if (!f) f = fopen("mass:/vampire.sav", "rb");
    if (f) { fread(s, sizeof(VampSave), 1, f); fclose(f); return 1; }
    return 0;
}

static void runVampireGame(void) {
    VampSave game = {1, 0, 1, 22, 100, 100};
    VampEnemy enemies;
    VampBullet bullets;
    int inMenu = 1, menuOpt = 0, hasSave = loadVampGame(&game);
    float px = 320.0f, py = 224.0f;
    int shootTimer = 0, spawnTimer = 0, killsInWave = 0, msgTimer = 0;
    char hud;

    while (1) {
        readPads();
        rmStartFrame();

        // Fundo e Arena Colorida
        rmDrawRect(0, 0, 640, 448, GS_SETREG_RGBAQ(15, 15, 25, 128, 0));
        rmDrawRect(16, 42, 608, 390, GS_SETREG_RGBAQ(28, 28, 45, 128, 0));

        if (inMenu) {
            fntRenderString(0, 195, 110, ALIGN_LEFT, 0, 0, "=== VAMPIRE ASCII PS2 ===", GS_SETREG_RGBAQ(255, 215, 0, 128, 0));

            u64 cNew = (menuOpt == 0) ? GS_SETREG_RGBAQ(0, 255, 180, 128, 0) : GS_SETREG_RGBAQ(180, 180, 180, 128, 0);
            u64 cCont = (menuOpt == 1) ? GS_SETREG_RGBAQ(0, 255, 180, 128, 0) : GS_SETREG_RGBAQ(100, 100, 100, 128, 0);

            fntRenderString(0, 240, 190, ALIGN_LEFT, 0, 0, menuOpt == 0 ? "> NOVO JOGO" : "  NOVO JOGO", cNew);
            fntRenderString(0, 240, 230, ALIGN_LEFT, 0, 0, menuOpt == 1 ? "> CONTINUAR (SAVE)" : "  CONTINUAR (SAVE)", cCont);
            fntRenderString(0, 210, 320, ALIGN_LEFT, 0, 0, "Pressione [X] para Confirmar", GS_SETREG_RGBAQ(150, 150, 180, 128, 0));

            if (getKeyOn(KEY_UP) || getKeyOn(KEY_DOWN)) {
                if (hasSave) menuOpt = !menuOpt;
            }
            if (getKeyOn(KEY_CROSS)) {
                if (menuOpt == 0) {
                    game = (VampSave){1, 0, 1, 22, 100, 100};
                } else if (hasSave) {
                    loadVampGame(&game);
                    game.hp = game.maxHp;
                }
                memset(enemies, 0, sizeof(enemies));
                memset(bullets, 0, sizeof(bullets));
                px = 320.0f; py = 224.0f; killsInWave = 0;
                inMenu = 0;
            }
        } else {
            // Movimento do Jogador
            if (getKey(KEY_LEFT) && px > 28) px -= 3.2f;
            if (getKey(KEY_RIGHT) && px < 600) px += 3.2f;
            if (getKey(KEY_UP) && py > 54) py -= 3.2f;
            if (getKey(KEY_DOWN) && py < 410) py += 3.2f;
            if (getKeyOn(KEY_START)) { saveVampGame(&game); hasSave = 1; inMenu = 1; }

            // Spawn de Inimigos
            if (++spawnTimer > (45 - (game.wave > 25 ? 25 : game.wave))) {
                spawnTimer = 0;
                for (int i = 0; i < 35; i++) {
                    if (!enemies[i].active) {
                        int side = rand() % 4;
                        enemies[i].x = (side == 0) ? 25 : (side == 1) ? 605 : (30 + rand() % 570);
                        enemies[i].y = (side == 2) ? 50 : (side == 3) ? 415 : (55 + rand() % 350);
                        enemies[i].isBoss = 0;
                        enemies[i].maxHp = 15 + (game.wave * 5);
                        enemies[i].hp = enemies[i].maxHp;
                        enemies[i].speed = 1.0f + (game.wave * 0.08f);
                        enemies[i].active = 1;
                        break;
                    }
                }
            }

            // Tiro Automático
            if (++shootTimer >= game.fireRate) {
                shootTimer = 0;
                int target = -1;
                float bestDist = 99999.0f;
                for (int i = 0; i < 35; i++) {
                    if (enemies[i].active) {
                        float dx = enemies[i].x - px, dy = enemies[i].y - py;
                        float d = sqrtf(dx * dx + dy * dy);
                        if (d < bestDist) { bestDist = d; target = i; }
                    }
                }
                if (target != -1) {
                    for (int b = 0; b < 25; b++) {
                        if (!bullets[b].active) {
                            float dx = enemies[target].x - px, dy = enemies[target].y - py;
                            float len = sqrtf(dx * dx + dy * dy);
                            bullets[b] = (VampBullet){px, py, (dx / len) * 6.5f, (dy / len) * 6.5f, 1};
                            break;
                        }
                    }
                }
            }

            // Atualiza Tiros
            for (int b = 0; b < 25; b++) {
                if (!bullets[b].active) continue;
                bullets[b].x += bullets[b].vx;
                bullets[b].y += bullets[b].vy;
                if (bullets[b].x < 20 || bullets[b].x > 615 || bullets[b].y < 45 || bullets[b].y > 425) {
                    bullets[b].active = 0; continue;
                }
                fntRenderString(0, (int)bullets[b].x, (int)bullets[b].y, ALIGN_LEFT, 0, 0, "*", GS_SETREG_RGBAQ(255, 230, 40, 128, 0));
            }

            // Atualiza Inimigos e Chefões
            for (int i = 0; i < 35; i++) {
                if (!enemies[i].active) continue;
                float dx = px - enemies[i].x, dy = py - enemies[i].y;
                float len = sqrtf(dx * dx + dy * dy);
                if (len > 1.0f) {
                    enemies[i].x += (dx / len) * enemies[i].speed;
                    enemies[i].y += (dy / len) * enemies[i].speed;
                }

                if (len < (enemies[i].isBoss ? 22.0f : 14.0f)) {
                    game.hp -= enemies[i].isBoss ? 2 : 1;
                    if (game.hp <= 0) { inMenu = 1; hasSave = loadVampGame(&game); }
                }

                for (int b = 0; b < 25; b++) {
                    if (!bullets[b].active) continue;
                    if (fabsf(bullets[b].x - enemies[i].x) < 16 && fabsf(bullets[b].y - enemies[i].y) < 16) {
                        bullets[b].active = 0;
                        enemies[i].hp -= (12 + game.level * 3);
                        if (enemies[i].hp <= 0) {
                            enemies[i].active = 0;
                            game.score += enemies[i].isBoss ? 100 : 10;
                            killsInWave++;

                            if (killsInWave >= 15) {
                                killsInWave = 0;
                                game.wave++;
                                game.level++;
                                if (game.fireRate > 6) game.fireRate -= 2;
                                game.hp = game.maxHp;
                                saveVampGame(&game);
                                hasSave = 1;
                                msgTimer = 90;
                                enemies[i] = (VampEnemy){320.0f, 70.0f, 120.0f * game.wave, 120.0f * game.wave, 0.85f, 1, 1};
                            }
                        }
                        break;
                    }
                }

                if (enemies[i].isBoss) {
                    rmDrawRect((int)enemies[i].x - 6, (int)enemies[i].y - 10, 36, 6, GS_SETREG_RGBAQ(200, 0, 255, 128, 0));
                    fntRenderString(0, (int)enemies[i].x, (int)enemies[i].y, ALIGN_LEFT, 0, 0, "[B]", GS_SETREG_RGBAQ(230, 80, 255, 128, 0));
                } else {
                    u64 eCol = (game.wave % 2 == 0) ? GS_SETREG_RGBAQ(255, 80, 80, 128, 0) : GS_SETREG_RGBAQ(80, 255, 100, 128, 0);
                    fntRenderString(0, (int)enemies[i].x, (int)enemies[i].y, ALIGN_LEFT, 0, 0, "z", eCol);
                }
            }

            // Desenha Jogador (@)
            rmDrawRect((int)px - 3, (int)py - 2, 18, 18, GS_SETREG_RGBAQ(0, 140, 255, 90, 0));
            fntRenderString(0, (int)px, (int)py, ALIGN_LEFT, 0, 0, "@", GS_SETREG_RGBAQ(255, 255, 255, 128, 0));

            // HUD Superior
            rmDrawRect(16, 12, 150, 16, GS_SETREG_RGBAQ(120, 20, 20, 128, 0));
            rmDrawRect(16, 12, (game.hp * 150) / game.maxHp, 16, GS_SETREG_RGBAQ(40, 220, 80, 128, 0));
            sprintf(hud, "ONDA:%d  NV:%d  PTS:%d  [START: Salvar/Sair]", game.wave, game.level, game.score);
            fntRenderString(0, 180, 10, ALIGN_LEFT, 0, 0, hud, GS_SETREG_RGBAQ(255, 255, 255, 128, 0));

            if (msgTimer > 0) {
                msgTimer--;
                fntRenderString(0, 200, 200, ALIGN_LEFT, 0, 0, "CHEFAO SURGIU! JOGO SALVO!", GS_SETREG_RGBAQ(255, 100, 255, 128, 0));
            }
        }

        rmEndFrame();
    }
}

int main(int argc, char *argv[]) {
    rmInit();
    fntInit();
    padInit(0);
    runVampireGame();
    return 0;
}
