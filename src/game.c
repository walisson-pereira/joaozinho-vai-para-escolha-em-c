#include "game.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const int animCorrendo[] = { 0, 1, 2, 3, 4, 5, 6, 7 };
static const int animPulando[] = { 4, 4, 4, 4, 4, 4, 4, 4 };
static const int animEscorregando[] = { 8, 8, 8, 8, 9, 9, 9, 9 };
static const int animMorrendo[] = { 10, 10, 10, 10, 10, 10, 11, 11, 11, 11, 11, 11 };

static const int enemyListPerStage[5][10] = {
    { ENEMY_TRONCO1, ENEMY_TRONCO2 },
    { ENEMY_TRONCO1, ENEMY_TRONCO2, ENEMY_JAVALI, ENEMY_COBRA_RASTEJANTE, ENEMY_URUBU },
    { ENEMY_TRONCO1, ENEMY_TRONCO2, ENEMY_JAVALI, ENEMY_COBRA_RASTEJANTE, ENEMY_URUBU, ENEMY_MACACO, ENEMY_COBRA_BOTE, ENEMY_PLANTA_CARNIVORA },
    { ENEMY_TRONCO1, ENEMY_TRONCO2, ENEMY_JAVALI, ENEMY_COBRA_RASTEJANTE, ENEMY_URUBU, ENEMY_MACACO, ENEMY_COBRA_BOTE, ENEMY_PLANTA_CARNIVORA, ENEMY_POCA, ENEMY_RODA },
    { ENEMY_TRONCO1, ENEMY_TRONCO2, ENEMY_JAVALI, ENEMY_COBRA_RASTEJANTE, ENEMY_URUBU, ENEMY_MACACO, ENEMY_COBRA_BOTE, ENEMY_PLANTA_CARNIVORA, ENEMY_POCA, ENEMY_RODA }
};
static const int enemyCountsPerStage[5] = { 2, 5, 8, 10, 10 };

static const char *storyTexts[6] = {
    "PELA ESTRADA A FORA\nJOÃOZINHO VAI BEM\nCONTENTE PARA UMA\nESCOLA PRESENCIAL\nQUALQUER.",
    "ENTÃO ELE ESCUTA UM\nBARULHO ESTREMECEDOR",
    "JOÃOZINHO PERCEBE QUE\nA RODA DO SEU CARRO\nSAIU SALTITANTE",
    "ELE DECIDE CONTINUAR\nO CAMINHO A PÉ.\nCORTANDO CAMINHO PELA\nFLORESTA",
    "ELE ESCUTA UM RUGIDO.\nUMA ONÇA APARECE E\nCORRE NO SENTIDO DE\nJOÃOZINHO",
    "JOÃOZINHO CORRE E CORRE\nCOMO SE NÃO HOUVESSE\nAMANHÃ."
};

static bool CheckUserAction(void) {
    if (GetKeyPressed() != 0) return true;
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return true;
    if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_ENTER)) return true;
    return false;
}

static void DrawMultilineCenteredText(Font font, const char *text, float centerX, float centerY, float fontSize, float spacing, Color color) {
    char buffer[512];
    strncpy(buffer, text, sizeof(buffer) - 1);
    buffer[sizeof(buffer) - 1] = '\0';

    int lineCount = 0;
    char *lines[16];
    char *token = strtok(buffer, "\n");
    while (token && lineCount < 16) {
        lines[lineCount++] = token;
        token = strtok(NULL, "\n");
    }

    float lineHeight = fontSize + 4.0f;
    float startY = centerY - (lineCount * lineHeight) / 2.0f;

    for (int i = 0; i < lineCount; i++) {
        Vector2 size = MeasureTextEx(font, lines[i], fontSize, spacing);
        Vector2 pos = { centerX - size.x / 2.0f, startY + i * lineHeight };
        DrawTextEx(font, lines[i], pos, fontSize, spacing, color);
    }
}

static Polygon GetHeroPolygon(const Heroi *h) {
    Polygon poly = {0};
    if (h->invencivel) return poly;

    float x = h->x;
    float y = h->y;
    float w = h->largura;
    float h_alt = h->altura;

    if (h->estado == HERO_CORRENDO) {
        poly.count = 4;
        poly.points[0] = (Vector2){ x + w / 3.0f, y + w / 5.0f };
        poly.points[1] = (Vector2){ x + w - w / 4.0f, y + w / 15.0f };
        poly.points[2] = (Vector2){ x + w - w / 3.0f, y + h_alt - h_alt / 6.0f };
        poly.points[3] = (Vector2){ x + w / 3.0f, y + h_alt - h_alt / 6.0f };
    } else if (h->estado == HERO_PULANDO) {
        poly.count = 4;
        poly.points[0] = (Vector2){ x + w / 3.0f, y };
        poly.points[1] = (Vector2){ x + w - w / 3.0f, y };
        poly.points[2] = (Vector2){ x + w - w / 5.0f, y + h_alt - h_alt / 3.0f };
        poly.points[3] = (Vector2){ x + w / 5.0f, y + h_alt - h_alt / 3.0f };
    } else if (h->estado == HERO_ESCORREGANDO) {
        poly.count = 4;
        poly.points[0] = (Vector2){ x + w - w / 8.0f, y + h_alt / 8.0f };
        poly.points[1] = (Vector2){ x + w, y + h_alt / 8.0f };
        poly.points[2] = (Vector2){ x + w / 3.0f, y + h_alt - h_alt / 8.0f };
        poly.points[3] = (Vector2){ x + w / 6.0f, y + h_alt - h_alt / 8.0f };
    }
    return poly;
}

static Polygon GetOncaPolygon(const Onca *o, bool onTopCheck) {
    Polygon poly = {0};
    float x = o->x;
    float y = o->y;
    float w = o->largura;
    float h_alt = o->altura;

    if (!onTopCheck) {
        poly.count = 4;
        poly.points[0] = (Vector2){ x + w / 6.0f, y + h_alt / 2.0f };
        poly.points[1] = (Vector2){ x + w, y + h_alt / 2.0f };
        poly.points[2] = (Vector2){ x + w, y + h_alt - h_alt / 9.0f };
        poly.points[3] = (Vector2){ x + w / 6.0f, y + h_alt - h_alt / 9.0f };
    } else {
        poly.count = 4;
        poly.points[0] = (Vector2){ x + w / 4.0f, y - h_alt };
        poly.points[1] = (Vector2){ x + w * 2.0f, y - h_alt };
        poly.points[2] = (Vector2){ x + w * 2.0f, y };
        poly.points[3] = (Vector2){ x + w / 4.0f, y };
    }
    return poly;
}

static Polygon GetInimigoPolygon(const Inimigo *e) {
    Polygon poly = {0};
    float x = e->x;
    float y = e->y;
    float w = e->largura;
    float h_alt = e->altura;

    switch (e->type) {
        case ENEMY_TRONCO1:
            poly.count = 4;
            poly.points[0] = (Vector2){ x + w / 1.7f, y + h_alt / 8.0f };
            poly.points[1] = (Vector2){ x + w, y + h_alt / 4.0f };
            poly.points[2] = (Vector2){ x + w / 1.7f, y + h_alt / 1.1f };
            poly.points[3] = (Vector2){ x, y + h_alt / 1.1f };
            break;
        case ENEMY_TRONCO2:
            poly.count = 4;
            poly.points[0] = (Vector2){ x + w / 4.0f, y + h_alt / 7.0f };
            poly.points[1] = (Vector2){ x + w - w / 4.0f, y + h_alt / 7.0f };
            poly.points[2] = (Vector2){ x + w - w / 4.0f, y + h_alt / 1.1f };
            poly.points[3] = (Vector2){ x + w / 4.0f, y + h_alt / 1.1f };
            break;
        case ENEMY_JAVALI:
            poly.count = 5;
            poly.points[0] = (Vector2){ x + w / 15.0f, y + h_alt / 1.8f };
            poly.points[1] = (Vector2){ x + w / 2.0f, y + h_alt / 4.0f };
            poly.points[2] = (Vector2){ x + w, y + h_alt / 2.0f };
            poly.points[3] = (Vector2){ x + w / 1.7f, y + h_alt / 1.1f };
            poly.points[4] = (Vector2){ x + w / 6.0f, y + h_alt / 1.5f };
            break;
        case ENEMY_COBRA_RASTEJANTE:
            poly.count = 5;
            poly.points[0] = (Vector2){ x, y + h_alt / 3.0f };
            poly.points[1] = (Vector2){ x + w / 4.3f, y + h_alt / 4.0f };
            poly.points[2] = (Vector2){ x + w, y + h_alt / 2.0f };
            poly.points[3] = (Vector2){ x + w, y + h_alt / 1.2f };
            poly.points[4] = (Vector2){ x + w / 5.0f, y + h_alt / 1.2f };
            break;
        case ENEMY_URUBU:
            poly.count = 4;
            poly.points[0] = (Vector2){ x, y + h_alt / 2.0f };
            poly.points[1] = (Vector2){ x + w / 2.0f, y + h_alt / 4.0f };
            poly.points[2] = (Vector2){ x + w, y + h_alt / 2.0f };
            poly.points[3] = (Vector2){ x + w / 1.7f, y + h_alt / 1.5f };
            break;
        case ENEMY_MACACO:
            poly.count = 5;
            poly.points[0] = (Vector2){ x + w / 6.0f, y + h_alt / 4.0f };
            poly.points[1] = (Vector2){ x + w / 2.0f, y + h_alt / 4.0f };
            poly.points[2] = (Vector2){ x + w / 1.6f, y + h_alt / 1.3f };
            poly.points[3] = (Vector2){ x + w / 3.0f, y + h_alt };
            poly.points[4] = (Vector2){ x + w / 6.0f, y + h_alt / 1.4f };
            break;
        case ENEMY_COBRA_BOTE:
            poly.count = 4;
            poly.points[0] = (Vector2){ x + w / 3.0f, y + w / 3.5f };
            poly.points[1] = (Vector2){ x + w - w / 3.0f, y + w / 3.5f };
            poly.points[2] = (Vector2){ x + w - w / 6.0f, y + h_alt };
            poly.points[3] = (Vector2){ x + w / 6.0f, y + h_alt };
            break;
        case ENEMY_PLANTA_CARNIVORA:
            poly.count = 4;
            poly.points[0] = (Vector2){ x + w / 4.0f, y + h_alt / 7.0f };
            poly.points[1] = (Vector2){ x + w - w / 4.0f, y + h_alt / 7.0f };
            poly.points[2] = (Vector2){ x + w - w / 4.0f, y + h_alt / 1.1f };
            poly.points[3] = (Vector2){ x + w / 4.0f, y + h_alt / 1.1f };
            break;
        case ENEMY_POCA:
            poly.count = 4;
            poly.points[0] = (Vector2){ x + w / 10.0f, y + h_alt / 2.0f };
            poly.points[1] = (Vector2){ x + w, y + h_alt / 2.0f };
            poly.points[2] = (Vector2){ x + w, y + h_alt };
            poly.points[3] = (Vector2){ x + w / 10.0f, y + h_alt };
            break;
        case ENEMY_RODA:
            poly.count = 8;
            poly.points[0] = (Vector2){ x + w / 4.0f, y + h_alt / 7.0f };
            poly.points[1] = (Vector2){ x + w / 2.0f, y };
            poly.points[2] = (Vector2){ x + w - w / 4.0f, y + h_alt / 7.0f };
            poly.points[3] = (Vector2){ x + w, y + h_alt / 2.0f };
            poly.points[4] = (Vector2){ x + w - w / 4.0f, y + h_alt / 1.1f };
            poly.points[5] = (Vector2){ x + w / 2.0f, y + h_alt };
            poly.points[6] = (Vector2){ x + w / 4.0f, y + h_alt / 1.1f };
            poly.points[7] = (Vector2){ x, y + h_alt / 2.0f };
            break;
        case ENEMY_POWERUP:
            poly.count = 4;
            poly.points[0] = (Vector2){ x, y + h_alt / 7.0f };
            poly.points[1] = (Vector2){ x + w, y + h_alt / 7.0f };
            poly.points[2] = (Vector2){ x + w, y + h_alt / 1.1f };
            poly.points[3] = (Vector2){ x, y + h_alt / 1.1f };
            break;
        default:
            poly.count = 4;
            poly.points[0] = (Vector2){ x, y };
            poly.points[1] = (Vector2){ x + w, y };
            poly.points[2] = (Vector2){ x + w, y + h_alt };
            poly.points[3] = (Vector2){ x, y + h_alt };
            break;
    }
    return poly;
}

static void Heroi_Init(Heroi *h) {
    h->largura = SCREEN_WIDTH / 6.0f;  // 96
    h->altura = SCREEN_HEIGHT / 6.0f;  // 80
    h->larguraSprite = 32;
    h->alturaSprite = 32;

    h->x = SCREEN_WIDTH / 6.0f;        // 96
    h->y = SCREEN_HEIGHT - h->altura - SCREEN_HEIGHT / 4.0f; // 280
    h->xInicial = h->x;
    h->yInicial = h->y;

    h->estado = HERO_CORRENDO;
    h->invencivel = false;
    h->invencivelTimer = 0;
    h->visivel = true;
    h->vivo = true;
    h->escorregando = false;

    h->indiceAtual = 0;
    h->frameAtual = 0;

    h->contaPulo = 0;
    h->puloMaximo = 2;
    h->velocidadeDoPulo = 0.0f;
    h->gravidade = 2.0f;

    h->velocidadeDoAtraso = 0.0f;
    h->velocidadeRelativa = 1.0f;
    h->atrasoMaximo = 1;
    h->contaAtraso = 0;
}

static void Onca_Init(Onca *o) {
    o->largura = SCREEN_WIDTH / 8.0f;  // 72
    o->altura = SCREEN_HEIGHT / 6.0f;  // 80
    o->larguraSprite = 32;
    o->alturaSprite = 32;

    o->x = 10.0f;
    o->y = SCREEN_HEIGHT - o->altura - SCREEN_HEIGHT / 4.0f; // 280
    o->xInicial = o->x;
    o->yInicial = o->y;

    o->parada = false;
    o->frameInicial = 0;
    o->frameFinal = 3;
    o->frameAtual = 0;

    o->velocidadeDoPulo = 0.0f;
    o->gravidade = 2.0f;
    o->puloMaximo = 1;
    o->contaPulo = 0;

    o->velocidadeDoAtraso = 0.0f;
    o->velocidadeRelativa = 1.0f;
    o->atrasoMaximo = 1;
    o->contaAtraso = 0;
}

static void Inimigos_Init(Game *game) {
    // 0: Tronco1 (Deitado)
    Inimigo *e = &game->inimigos[ENEMY_TRONCO1];
    memset(e, 0, sizeof(Inimigo));
    e->type = ENEMY_TRONCO1;
    e->texture = game->texTronco1;
    e->largura = SCREEN_WIDTH / 6.0f;
    e->altura = SCREEN_HEIGHT / 6.0f;
    e->x = SCREEN_WIDTH;
    e->y = SCREEN_HEIGHT - e->altura - SCREEN_HEIGHT / 6.0f; // 320
    e->xInicial = e->x;
    e->yInicial = e->y;
    e->larguraSprite = 32;
    e->alturaSprite = 32;
    e->totalDeFrames = 3;
    e->frameInicial = 0;
    e->frameFinal = 2;
    e->machuca = true;

    // 1: Tronco2 (Em pé)
    e = &game->inimigos[ENEMY_TRONCO2];
    memset(e, 0, sizeof(Inimigo));
    e->type = ENEMY_TRONCO2;
    e->texture = game->texTronco2;
    e->largura = SCREEN_WIDTH / 8.0f;
    e->altura = SCREEN_HEIGHT / 3.0f;
    e->x = SCREEN_WIDTH;
    e->y = SCREEN_HEIGHT - e->altura - SCREEN_HEIGHT / 5.0f; // 224
    e->xInicial = e->x;
    e->yInicial = e->y;
    e->larguraSprite = 32;
    e->alturaSprite = 64;
    e->totalDeFrames = 1;
    e->frameInicial = 0;
    e->frameFinal = 0;
    e->machuca = true;

    // 2: Javali
    e = &game->inimigos[ENEMY_JAVALI];
    memset(e, 0, sizeof(Inimigo));
    e->type = ENEMY_JAVALI;
    e->texture = game->texJavali;
    e->largura = SCREEN_WIDTH / 6.0f;
    e->altura = SCREEN_HEIGHT / 6.0f;
    e->x = SCREEN_WIDTH;
    e->y = SCREEN_HEIGHT - e->altura - SCREEN_HEIGHT / 4.0f; // 280
    e->xInicial = e->x;
    e->yInicial = e->y;
    e->larguraSprite = 32;
    e->alturaSprite = 32;
    e->totalDeFrames = 5;
    e->frameInicial = 0;
    e->frameFinal = 4;
    e->machuca = true;

    // 3: Cobra Rastejante
    e = &game->inimigos[ENEMY_COBRA_RASTEJANTE];
    memset(e, 0, sizeof(Inimigo));
    e->type = ENEMY_COBRA_RASTEJANTE;
    e->texture = game->texCobraRastejante;
    e->largura = SCREEN_WIDTH / 6.0f;
    e->altura = SCREEN_HEIGHT / 6.0f;
    e->x = SCREEN_WIDTH;
    e->y = SCREEN_HEIGHT - e->altura - SCREEN_HEIGHT / 4.2f;
    e->xInicial = e->x;
    e->yInicial = e->y;
    e->larguraSprite = 32;
    e->alturaSprite = 32;
    e->totalDeFrames = 4;
    e->frameInicial = 0;
    e->frameFinal = 3;
    e->machuca = true;

    // 4: Urubu
    e = &game->inimigos[ENEMY_URUBU];
    memset(e, 0, sizeof(Inimigo));
    e->type = ENEMY_URUBU;
    e->texture = game->texUrubu;
    e->largura = SCREEN_WIDTH / 6.0f;
    e->altura = SCREEN_HEIGHT / 6.0f;
    e->x = SCREEN_WIDTH;
    e->y = SCREEN_HEIGHT - e->altura - SCREEN_HEIGHT / 2.2f;
    e->xInicial = e->x;
    e->yInicial = e->y;
    e->larguraSprite = 32;
    e->alturaSprite = 32;
    e->totalDeFrames = 8;
    e->frameInicial = 0;
    e->frameFinal = 7;
    e->voando = true;
    e->machuca = true;

    // 5: Macaco
    e = &game->inimigos[ENEMY_MACACO];
    memset(e, 0, sizeof(Inimigo));
    e->type = ENEMY_MACACO;
    e->texture = game->texMacaco;
    e->largura = SCREEN_WIDTH / 6.0f;
    e->altura = SCREEN_HEIGHT / 6.0f;
    e->x = SCREEN_WIDTH;
    e->y = SCREEN_HEIGHT - e->altura - SCREEN_HEIGHT / 1.9f;
    e->xInicial = e->x;
    e->yInicial = e->y;
    e->larguraSprite = 32;
    e->alturaSprite = 32;
    e->totalDeFrames = 4;
    e->frameInicial = 0;
    e->frameFinal = 3;
    e->voando = true;
    e->machuca = true;

    // 6: Cobra Bote
    e = &game->inimigos[ENEMY_COBRA_BOTE];
    memset(e, 0, sizeof(Inimigo));
    e->type = ENEMY_COBRA_BOTE;
    e->texture = game->texCobraBote;
    e->largura = SCREEN_WIDTH / 6.0f;
    e->altura = SCREEN_HEIGHT / 6.0f;
    e->x = SCREEN_WIDTH;
    e->y = SCREEN_HEIGHT - e->altura - SCREEN_HEIGHT / 4.0f;
    e->xInicial = e->x;
    e->yInicial = e->y;
    e->larguraSprite = 32;
    e->alturaSprite = 64;
    e->totalDeFrames = 4;
    e->frameInicial = 0;
    e->frameFinal = 3;
    e->machuca = true;

    // 7: Planta Carnívora
    e = &game->inimigos[ENEMY_PLANTA_CARNIVORA];
    memset(e, 0, sizeof(Inimigo));
    e->type = ENEMY_PLANTA_CARNIVORA;
    e->texture = game->texPlantaCarnivora;
    e->largura = SCREEN_WIDTH / 8.0f;
    e->altura = SCREEN_HEIGHT / 3.0f;
    e->x = SCREEN_WIDTH;
    e->y = SCREEN_HEIGHT - e->altura - SCREEN_HEIGHT / 5.0f;
    e->xInicial = e->x;
    e->yInicial = e->y;
    e->larguraSprite = 32;
    e->alturaSprite = 64;
    e->totalDeFrames = 4;
    e->frameInicial = 0;
    e->frameFinal = 3;
    e->machuca = true;

    // 8: Poça
    e = &game->inimigos[ENEMY_POCA];
    memset(e, 0, sizeof(Inimigo));
    e->type = ENEMY_POCA;
    e->texture = game->texPoca;
    e->largura = SCREEN_WIDTH / 6.0f;
    e->altura = SCREEN_HEIGHT / 6.0f;
    e->x = SCREEN_WIDTH;
    e->y = SCREEN_HEIGHT - e->altura - SCREEN_HEIGHT / 5.0f;
    e->xInicial = e->x;
    e->yInicial = e->y;
    e->larguraSprite = 32;
    e->alturaSprite = 32;
    e->totalDeFrames = 1;
    e->frameInicial = 0;
    e->frameFinal = 0;
    e->deslizante = true;
    e->machuca = false;

    // 9: Roda
    e = &game->inimigos[ENEMY_RODA];
    memset(e, 0, sizeof(Inimigo));
    e->type = ENEMY_RODA;
    e->texture = game->texRoda;
    e->largura = SCREEN_WIDTH / 8.0f;
    e->altura = SCREEN_HEIGHT / 8.0f;
    e->x = SCREEN_WIDTH;
    e->y = SCREEN_HEIGHT - e->altura - SCREEN_HEIGHT / 4.0f;
    e->xInicial = e->x;
    e->yInicial = e->y;
    e->larguraSprite = 32;
    e->alturaSprite = 32;
    e->totalDeFrames = 3;
    e->frameInicial = 0;
    e->frameFinal = 2;
    e->saltitante = true;
    e->puloMaximo = 1;
    e->forcaDoPulo = 20.0f;
    e->gravidade = 1.0f;
    e->machuca = true;

    // 10: PowerUp
    e = &game->inimigos[ENEMY_POWERUP];
    memset(e, 0, sizeof(Inimigo));
    e->type = ENEMY_POWERUP;
    e->texture = game->texPowerUp;
    e->largura = SCREEN_WIDTH / 12.0f;
    e->altura = SCREEN_HEIGHT / 12.0f;
    e->x = SCREEN_WIDTH;
    e->y = SCREEN_HEIGHT - e->altura - SCREEN_HEIGHT / 1.5f;
    e->xInicial = e->x;
    e->yInicial = e->y;
    e->larguraSprite = 32;
    e->alturaSprite = 32;
    e->totalDeFrames = 1;
    e->frameInicial = 0;
    e->frameFinal = 0;
    e->souPowerUp = true;
    e->machuca = false;
}

static void LoadAllTextures(Game *game) {
    game->texHeroi = LoadTexture("assets/heroi.png");
    game->texOnca = LoadTexture("assets/inimigos/onca-pintada.png");
    game->texTronco1 = LoadTexture("assets/inimigos/tronco-deitado.png");
    game->texTronco2 = LoadTexture("assets/inimigos/tronco-pe.png");
    game->texJavali = LoadTexture("assets/inimigos/javali.png");
    game->texCobraRastejante = LoadTexture("assets/inimigos/cobra.png");
    game->texUrubu = LoadTexture("assets/inimigos/urubu.png");
    game->texMacaco = LoadTexture("assets/inimigos/macaco.png");
    game->texCobraBote = LoadTexture("assets/inimigos/cobra-bote.png");
    game->texPlantaCarnivora = LoadTexture("assets/inimigos/plantacarnivora.png");
    game->texPoca = LoadTexture("assets/inimigos/poca.png");
    game->texRoda = LoadTexture("assets/inimigos/roda.png");
    game->texPowerUp = LoadTexture("assets/powerup.png");
    game->texCeu = LoadTexture("assets/cenarios/cenario-trovoada.png");
    game->texAtras = LoadTexture("assets/cenarios/cenario-atras.png");
    game->texChao = LoadTexture("assets/cenarios/cenario-chao.png");
    game->texFrente = LoadTexture("assets/cenarios/cenario-frente.png");
    game->texChuva = LoadTexture("assets/cenarios/chuva.png");
    game->texTelaInicial = LoadTexture("assets/telas/telainicial.png");
    game->texTelaHistoria = LoadTexture("assets/telas/historia.png");
    game->texTelaFinal = LoadTexture("assets/telas/telafinal.png");
    game->texTelaMorreu = LoadTexture("assets/telas/faleceu.png");

    Texture2D textures[] = {
        game->texHeroi, game->texOnca, game->texTronco1, game->texTronco2,
        game->texJavali, game->texCobraRastejante, game->texUrubu, game->texMacaco,
        game->texCobraBote, game->texPlantaCarnivora, game->texPoca, game->texRoda,
        game->texPowerUp, game->texCeu, game->texAtras, game->texChao,
        game->texFrente, game->texChuva, game->texTelaInicial, game->texTelaHistoria,
        game->texTelaFinal, game->texTelaMorreu
    };
    int numTextures = sizeof(textures) / sizeof(textures[0]);
    for (int i = 0; i < numTextures; i++) {
        SetTextureFilter(textures[i], TEXTURE_FILTER_POINT);
    }
}

static void LoadAllAudio(Game *game) {
    game->sndPulo = LoadSound("assets/sons/pulo.mp3");
    game->sndBatida = LoadSound("assets/sons/hit.mp3");
    game->sndEscorrego = LoadSound("assets/sons/deslize.mp3");
    game->sndPowerUp = LoadSound("assets/sons/powerup.mp3");
    game->sndMorte = LoadSound("assets/sons/morte.mp3");
    game->sndOnca = LoadSound("assets/sons/onca.mp3");
    game->sndFaleceu = LoadSound("assets/sons/faleceu.mp3");

    game->musJogo = LoadMusicStream("assets/sons/jogo.mp3");
    game->musTitulo = LoadMusicStream("assets/sons/intro.mp3");
    game->musHistoria = LoadMusicStream("assets/sons/historia.mp3");
    game->musFuneral = LoadMusicStream("assets/sons/coffindance.mp3");

    game->musJogo.looping = true;
    game->musTitulo.looping = true;
    game->musHistoria.looping = true;
    game->musFuneral.looping = true;
}

void Game_Init(Game *game) {
    memset(game, 0, sizeof(Game));

    // Carregar fonte com suporte a caracteres latinos estendidos (acentos)
    int codepoints[512];
    int count = 0;
    for (int i = 32; i <= 126; i++) codepoints[count++] = i;
    for (int i = 160; i <= 383; i++) codepoints[count++] = i;
    game->font = LoadFontEx("assets/fonte.otf", 20, codepoints, count);
    if (game->font.texture.id != 0) {
        SetTextureFilter(game->font.texture, TEXTURE_FILTER_POINT);
    } else {
        game->font = GetFontDefault();
    }

    LoadAllTextures(game);
    LoadAllAudio(game);

    Game_ResetToScene(game, SCENE_PRESENTS);
}

void Game_ResetToScene(Game *game, GameScene scene) {
    StopMusicStream(game->musTitulo);
    StopMusicStream(game->musHistoria);
    StopMusicStream(game->musJogo);
    StopMusicStream(game->musFuneral);

    game->scene = scene;

    if (scene == SCENE_PRESENTS) {
        game->presentsR = 0.0f;
        game->presentsG = 0.0f;
        game->presentsB = 0.0f;
        game->presentsAumenta = true;
        game->presentsTocouSom = false;
    } else if (scene == SCENE_TITLE) {
        game->titleX1 = 0.0f;
        game->titleX2 = (float)SCREEN_WIDTH;
        game->titleContaTempo = 0;
        game->titleApertou = 0;
        game->titleR = 0.0f;
        game->titleG = 0.0f;
        game->titleAumenta = true;
        PlayMusicStream(game->musTitulo);
    } else if (scene == SCENE_STORY) {
        game->storyFrame = 0;
        game->storyContaTempo = 0;
        game->storyJaRugiu = false;
        PlayMusicStream(game->musHistoria);
    } else if (scene == SCENE_GAMEPLAY) {
        Game_StartGameplay(game);
    } else if (scene == SCENE_FINAL) {
        PlayMusicStream(game->musFuneral);
    }
}

void Game_StartGameplay(Game *game) {
    Heroi_Init(&game->heroi);
    Onca_Init(&game->onca);
    Inimigos_Init(game);

    game->vidas = 3;
    game->pontuacao = 0.0f;
    game->fase = 0;
    for (int i = 0; i < 5; i++) game->fasesAtivadas[i] = false;
    game->velocidadeBase = 10.0f;
    game->escuridao = 0;
    game->contaTempoFase4 = 0;
    game->horaDoPowerUp = false;
    game->totalDePowerUp = 5;
    game->gameOver = false;
    game->estavaColidindo = false;
    game->morreuTimer = 0;
    game->morreuFalou = false;

    // Cenários
    game->ceu.x1 = 0.0f;
    game->ceu.x2 = (float)SCREEN_WIDTH;
    game->ceu.velocidade = 0.0f;
    game->ceu.trovoada = false;
    game->ceu.sequencia[0] = 0;
    game->ceu.sequenciaLen = 1;
    game->ceu.frameAtual = 0;
    game->ceu.contaTempo = 0;
    game->ceu.momentoMudanca = 10;

    game->cenarioAtras.x1 = 0.0f;
    game->cenarioAtras.x2 = (float)SCREEN_WIDTH;
    game->cenarioAtras.velocidade = 1.0f;

    game->cenarioChao.x1 = 0.0f;
    game->cenarioChao.x2 = (float)SCREEN_WIDTH;
    game->cenarioChao.velocidade = 3.0f;

    game->cenarioFrente.x1 = 0.0f;
    game->cenarioFrente.x2 = (float)SCREEN_WIDTH;
    game->cenarioFrente.velocidade = 5.0f;

    game->chuva.x1 = 0.0f;
    game->chuva.x2 = (float)SCREEN_WIDTH;
    game->chuva.velocidade = 1.0f;
    game->chuva.frameAtual = 0;
    game->chuva.ativo = false;

    // Primeiro inimigo
    game->inimigoAtualIndex = ENEMY_TRONCO1;
    Inimigo *cur = &game->inimigos[game->inimigoAtualIndex];
    cur->velocidade = game->velocidadeBase;
    cur->x = (float)SCREEN_WIDTH;
    cur->emMovimento = true;

    PlayMusicStream(game->musJogo);
}

static void UpdateCurrentStage(Game *game) {
    float pontos = game->pontuacao;

    if (pontos < 100.0f) {
        if (game->totalDePowerUp == 5) {
            game->totalDePowerUp--;
            game->cenarioChao.velocidade += 1.0f;
            game->cenarioFrente.velocidade += 1.0f;
        }
        game->fase = 0;
        game->velocidadeBase = 10.0f;
        game->escuridao = 0;
    } else if (pontos < 200.0f) {
        if (game->totalDePowerUp == 4) {
            game->horaDoPowerUp = true;
            game->totalDePowerUp--;
            game->cenarioChao.velocidade += 1.0f;
            game->cenarioFrente.velocidade += 1.0f;
        }
        game->fase = 1;
        if (!game->fasesAtivadas[1]) {
            game->fasesAtivadas[1] = true;
            game->velocidadeBase = 12.0f;
            game->escuridao = 40;
            game->cenarioChao.velocidade += 1.0f;
            game->cenarioFrente.velocidade += 1.0f;
        }
    } else if (pontos < 400.0f) {
        if (game->totalDePowerUp == 3) {
            game->horaDoPowerUp = true;
            game->totalDePowerUp--;
            game->cenarioChao.velocidade += 1.0f;
            game->cenarioFrente.velocidade += 1.0f;
        }
        game->fase = 2;
        if (!game->fasesAtivadas[2]) {
            game->fasesAtivadas[2] = true;
            game->velocidadeBase = 14.0f;
            game->escuridao = 80;
            // setDark
            static const int darkSeq[] = {1, 1, 1, 1, 1, 1, 2, 1, 1, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1};
            memcpy(game->ceu.sequencia, darkSeq, sizeof(darkSeq));
            game->ceu.sequenciaLen = sizeof(darkSeq) / sizeof(darkSeq[0]);
            game->ceu.frameAtual = 0;

            game->ceu.velocidade += 1.0f;
            game->cenarioAtras.velocidade += 1.0f;
            game->cenarioChao.velocidade += 1.0f;
            game->cenarioFrente.velocidade += 1.0f;
        }
    } else if (pontos < 800.0f) {
        if (game->totalDePowerUp == 2) {
            game->horaDoPowerUp = true;
            game->totalDePowerUp--;
            game->cenarioChao.velocidade += 1.0f;
            game->cenarioFrente.velocidade += 1.0f;
        }
        game->fase = 3;
        if (!game->fasesAtivadas[3]) {
            game->fasesAtivadas[3] = true;
            game->velocidadeBase = 16.0f;
            game->escuridao = 120;
            // setThunderstorm
            static const int stormSeq[] = {
                1, 1, 1, 1, 1, 1, 2, 1, 2, 3, 1,
                1, 1, 1, 1, 1, 1, 2, 1, 2, 4, 1
            };
            memcpy(game->ceu.sequencia, stormSeq, sizeof(stormSeq));
            game->ceu.sequenciaLen = sizeof(stormSeq) / sizeof(stormSeq[0]);
            game->ceu.frameAtual = 0;
            game->ceu.trovoada = true;

            game->chuva.ativo = true;
            game->cenarioFrente.velocidade += 1.0f;
        }
    } else {
        if (game->totalDePowerUp == 1) {
            game->horaDoPowerUp = true;
            game->totalDePowerUp--;
        }
        game->fase = 4;
        if (!game->fasesAtivadas[4]) {
            game->fasesAtivadas[4] = true;
            game->velocidadeBase = 18.0f;
            game->escuridao = 160;
            game->cenarioFrente.velocidade += 3.0f;
        } else {
            game->contaTempoFase4++;
            if (game->contaTempoFase4 > 500) {
                game->contaTempoFase4 = 0;
                game->velocidadeBase += 2.0f;
            }
        }
    }
}

static void SpawnNextEnemy(Game *game) {
    UpdateCurrentStage(game);

    Inimigo *cur = &game->inimigos[game->inimigoAtualIndex];
    cur->emMovimento = false;
    cur->x = (float)SCREEN_WIDTH;

    if (game->horaDoPowerUp) {
        game->inimigoAtualIndex = ENEMY_POWERUP;
        game->horaDoPowerUp = false;
    } else {
        int count = enemyCountsPerStage[game->fase];
        int choice = rand() % count;
        game->inimigoAtualIndex = enemyListPerStage[game->fase][choice];
    }

    cur = &game->inimigos[game->inimigoAtualIndex];
    int extraSpeed = rand() % (game->fase + 5);
    cur->velocidade = game->velocidadeBase + extraSpeed;

    if (cur->type == ENEMY_POWERUP) {
        cur->tipoPowerUp = rand() % 3;
        cur->frameAtual = cur->tipoPowerUp;
    }

    cur->x = (float)SCREEN_WIDTH;
    cur->y = cur->yInicial;
    cur->emMovimento = true;
}

static void UpdateGameplay(Game *game) {
    bool actionPressed = CheckUserAction();

    // Pulo do herói
    if (actionPressed && game->heroi.vivo && !game->heroi.escorregando) {
        if (game->heroi.contaPulo < game->heroi.puloMaximo) {
            if (game->heroi.estado == HERO_CORRENDO) {
                game->heroi.estado = HERO_PULANDO;
                game->heroi.indiceAtual = 0;
            }
            game->heroi.contaPulo++;
            game->heroi.velocidadeDoPulo = -20.0f;
            PlaySound(game->sndPulo);
        }
    }

    // Scroll de cenários (apenas se não for game over)
    if (!game->gameOver) {
        // Céu
        game->ceu.x1 -= game->ceu.velocidade;
        game->ceu.x2 -= game->ceu.velocidade;
        if (game->ceu.x1 < -SCREEN_WIDTH) game->ceu.x1 = SCREEN_WIDTH;
        if (game->ceu.x2 < -SCREEN_WIDTH) game->ceu.x2 = SCREEN_WIDTH;

        game->ceu.contaTempo++;
        if (game->ceu.contaTempo > game->ceu.momentoMudanca) {
            game->ceu.contaTempo = 0;
            game->ceu.frameAtual = (game->ceu.frameAtual + 1) % game->ceu.sequenciaLen;
        }

        // Cenário Atrás
        game->cenarioAtras.x1 -= game->cenarioAtras.velocidade;
        game->cenarioAtras.x2 -= game->cenarioAtras.velocidade;
        if (game->cenarioAtras.x1 < -SCREEN_WIDTH) game->cenarioAtras.x1 = SCREEN_WIDTH;
        if (game->cenarioAtras.x2 < -SCREEN_WIDTH) game->cenarioAtras.x2 = SCREEN_WIDTH;

        // Cenário Chão
        game->cenarioChao.x1 -= game->cenarioChao.velocidade;
        game->cenarioChao.x2 -= game->cenarioChao.velocidade;
        if (game->cenarioChao.x1 < -SCREEN_WIDTH) game->cenarioChao.x1 = SCREEN_WIDTH;
        if (game->cenarioChao.x2 < -SCREEN_WIDTH) game->cenarioChao.x2 = SCREEN_WIDTH;

        // Cenário Frente
        game->cenarioFrente.x1 -= game->cenarioFrente.velocidade;
        game->cenarioFrente.x2 -= game->cenarioFrente.velocidade;
        if (game->cenarioFrente.x1 < -SCREEN_WIDTH) game->cenarioFrente.x1 = SCREEN_WIDTH;
        if (game->cenarioFrente.x2 < -SCREEN_WIDTH) game->cenarioFrente.x2 = SCREEN_WIDTH;

        // Chuva
        if (game->chuva.ativo) {
            game->chuva.x1 -= game->chuva.velocidade;
            game->chuva.x2 -= game->chuva.velocidade;
            if (game->chuva.x1 < -SCREEN_WIDTH) game->chuva.x1 = SCREEN_WIDTH;
            if (game->chuva.x2 < -SCREEN_WIDTH) game->chuva.x2 = SCREEN_WIDTH;
            game->chuva.frameAtual = (game->chuva.frameAtual + 1) % 4;
        }
    }

    // Atualização da Onça
    if (!game->onca.parada) {
        game->onca.frameAtual++;
        if (game->onca.frameAtual > game->onca.frameFinal) {
            game->onca.frameAtual = game->onca.frameInicial;
        }

        game->onca.y += game->onca.velocidadeDoPulo;
        game->onca.velocidadeDoPulo += game->onca.gravidade;
        if (game->onca.y > game->onca.yInicial) {
            game->onca.y = game->onca.yInicial;
            game->onca.contaPulo = 0;
            game->onca.frameInicial = 0;
            game->onca.frameFinal = 3;
        }

        game->onca.x += game->onca.velocidadeDoAtraso;
        game->onca.velocidadeDoAtraso += game->onca.velocidadeRelativa;
        if (game->onca.x > game->onca.xInicial) {
            game->onca.x = game->onca.xInicial;
            game->onca.contaAtraso = 0;
        }
    }

    // Inimigo atual move
    Inimigo *cur = &game->inimigos[game->inimigoAtualIndex];
    if (cur->emMovimento) {
        cur->x -= cur->velocidade;

        if (cur->saltitante) {
            if (cur->y >= cur->yInicial) {
                if (cur->contaPulo < cur->puloMaximo) {
                    cur->contaPulo++;
                    cur->velocidadeDoPulo = -cur->forcaDoPulo;
                }
            }
            cur->y += cur->velocidadeDoPulo;
            cur->velocidadeDoPulo += cur->gravidade;
            if (cur->y > cur->yInicial) {
                cur->y = cur->yInicial;
                cur->contaPulo = 0;
            }
        }

        if (cur->type == ENEMY_PLANTA_CARNIVORA) {
            cur->contaPasso++;
            if (cur->contaPasso > 5) {
                cur->contaPasso = 0;
                cur->frameAtual++;
                if (cur->frameAtual > cur->frameFinal) cur->frameAtual = cur->frameInicial;
            }
        } else if (cur->type != ENEMY_POWERUP) {
            cur->frameAtual++;
            if (cur->frameAtual > cur->frameFinal) cur->frameAtual = cur->frameInicial;
        }

        if (cur->x < -cur->largura) {
            SpawnNextEnemy(game);
            cur = &game->inimigos[game->inimigoAtualIndex];
        }
    }

    // Atualização do Herói
    Heroi *h = &game->heroi;
    int animLen = 8;
    const int *animSeq = animCorrendo;
    if (h->estado == HERO_PULANDO) {
        animSeq = animPulando;
        animLen = 8;
    } else if (h->estado == HERO_ESCORREGANDO) {
        animSeq = animEscorregando;
        animLen = 8;
    } else if (h->estado == HERO_MORRENDO) {
        animSeq = animMorrendo;
        animLen = 12;
    }

    if (h->indiceAtual >= animLen) h->indiceAtual = 0;
    h->frameAtual = animSeq[h->indiceAtual];

    if (h->invencivel) {
        h->visivel = (h->indiceAtual % 4 != 0);
        h->invencivelTimer--;
        if (h->invencivelTimer <= 0) {
            h->invencivel = false;
            h->visivel = true;
        }
    } else {
        h->visivel = true;
    }

    h->indiceAtual = (h->indiceAtual + 1) % animLen;

    if (h->vivo) {
        // Gravidade
        h->y += h->velocidadeDoPulo;
        h->velocidadeDoPulo += h->gravidade;
        if (h->y > h->yInicial) {
            h->y = h->yInicial;
            h->contaPulo = 0;
            if (h->estado == HERO_PULANDO) {
                h->estado = HERO_CORRENDO;
                h->indiceAtual = 0;
            }
        }

        // Aceleração / Recuperação de escorregão
        h->x += h->velocidadeDoAtraso;
        h->velocidadeDoAtraso += h->velocidadeRelativa;
        if (h->x > h->xInicial) {
            h->x = h->xInicial;
            h->contaAtraso = 0;
            if (h->escorregando) {
                h->escorregando = false;
                h->estado = HERO_CORRENDO;
                h->indiceAtual = 0;
            }
        }

        // Pontuação
        game->pontuacao += 0.2f;
    } else if (h->estado == HERO_MORRENDO) {
        if (h->y > -h->altura) {
            h->y -= 5.0f;
        }
    }

    // Colisões (apenas se vivo)
    if (h->vivo) {
        // 1. Colisão Herói com a Onça
        Polygon polyHero = GetHeroPolygon(h);
        Polygon polyOnca = GetOncaPolygon(&game->onca, false);

        if (CheckCollisionPolyPoly(polyHero.points, polyHero.count, polyOnca.points, polyOnca.count)) {
            game->onca.parada = true;
            game->gameOver = true;
            PlaySound(game->sndOnca);
            h->altura = (int)(h->altura * 1.3f);
            h->largura = (int)(h->largura * 1.3f);
            h->vivo = false;
            h->estado = HERO_MORRENDO;
            h->indiceAtual = 0;
            PlaySound(game->sndMorte);
        }

        // 2. Colisão Herói com Inimigo Atual
        Polygon polyEnemy = GetInimigoPolygon(cur);
        bool colidindoAgora = CheckCollisionPolyPoly(polyHero.points, polyHero.count, polyEnemy.points, polyEnemy.count);

        if (colidindoAgora) {
            if (!game->estavaColidindo) {
                game->estavaColidindo = true;

                if (cur->machuca) {
                    if (game->vidas < 2) {
                        game->vidas = 0;
                        game->gameOver = true;
                        h->altura = (int)(h->altura * 1.3f);
                        h->largura = (int)(h->largura * 1.3f);
                        h->vivo = false;
                        h->estado = HERO_MORRENDO;
                        h->indiceAtual = 0;
                        PlaySound(game->sndMorte);
                    } else {
                        PlaySound(game->sndBatida);
                        h->invencivel = true;
                        h->invencivelTimer = 30;
                        game->vidas--;
                    }
                } else if (cur->deslizante) {
                    if (!h->escorregando) {
                        h->escorregando = true;
                        h->estado = HERO_ESCORREGANDO;
                        h->indiceAtual = 0;
                        if (h->contaAtraso < h->atrasoMaximo) {
                            h->contaAtraso++;
                            h->velocidadeDoAtraso = -10.0f;
                            PlaySound(game->sndEscorrego);
                        }
                    }
                } else if (cur->souPowerUp) {
                    game->vidas++;
                    h->invencivel = true;
                    h->invencivelTimer = 30;
                    PlaySound(game->sndPowerUp);
                }
            }
        } else {
            if (game->estavaColidindo) {
                game->estavaColidindo = false;
            }
        }

        // 3. Colisões da Onça com Inimigo
        // Pulo se colidir pelo chão
        if (CheckCollisionPolyPoly(polyOnca.points, polyOnca.count, polyEnemy.points, polyEnemy.count)) {
            if (!game->onca.parada) {
                game->onca.frameInicial = 0;
                game->onca.frameFinal = 0;
                if (game->onca.contaPulo < game->onca.puloMaximo) {
                    game->onca.contaPulo++;
                    game->onca.velocidadeDoPulo = -25.0f;
                }
            }
        }

        // Recuo se colidir por cima (para escapar da roda saltitante)
        if (!cur->voando) {
            Polygon polyOncaTop = GetOncaPolygon(&game->onca, true);
            if (CheckCollisionPolyPoly(polyOncaTop.points, polyOncaTop.count, polyEnemy.points, polyEnemy.count)) {
                if (!game->onca.parada && game->onca.contaAtraso < game->onca.atrasoMaximo) {
                    game->onca.contaAtraso++;
                    game->onca.velocidadeDoAtraso = -20.0f;
                }
            }
        }
    }

    // Se GameOver, parar os elementos e esperar herói subir até o céu
    if (game->gameOver) {
        StopMusicStream(game->musJogo);
        game->onca.parada = true;
        cur->emMovimento = false;

        if (h->y <= -h->altura) {
            game->pontuacaoFinal = (int)game->pontuacao;
            Game_ResetToScene(game, SCENE_MORREU);
        }
    }
}

void Game_Update(Game *game) {
    switch (game->scene) {
        case SCENE_PRESENTS: {
            if (CheckUserAction()) {
                Game_ResetToScene(game, SCENE_TITLE);
                break;
            }

            if (game->presentsG > 255.0f) {
                game->presentsAumenta = false;
                if (!game->presentsTocouSom) {
                    PlaySound(game->sndPulo);
                    game->presentsTocouSom = true;
                }
            }

            if (!game->presentsAumenta && game->presentsG < 0.0f) {
                Game_ResetToScene(game, SCENE_TITLE);
                break;
            }

            if (game->presentsAumenta) {
                game->presentsG += 10.0f;
                game->presentsR += 10.0f;
            } else {
                game->presentsG -= 10.0f;
                game->presentsR -= 10.0f;
            }
            break;
        }

        case SCENE_TITLE: {
            UpdateMusicStream(game->musTitulo);

            game->titleX1 -= 10.0f;
            if (game->titleX1 < -SCREEN_WIDTH) game->titleX1 = SCREEN_WIDTH;
            game->titleX2 -= 10.0f;
            if (game->titleX2 < -SCREEN_WIDTH) game->titleX2 = SCREEN_WIDTH;

            if (game->titleContaTempo < 30) {
                game->titleContaTempo++;
            } else {
                if (game->titleG > 255.0f) game->titleAumenta = false;
                if (game->titleG < 0.0f) game->titleAumenta = true;

                if (game->titleAumenta) {
                    game->titleG += 10.0f;
                    game->titleR += 10.0f;
                } else {
                    game->titleG -= 10.0f;
                    game->titleR -= 10.0f;
                }
            }

            if (CheckUserAction()) {
                game->titleApertou++;
                if (game->titleApertou == 1 && game->titleContaTempo < 30) {
                    game->titleContaTempo = 30;
                } else {
                    Game_ResetToScene(game, SCENE_STORY);
                }
            }
            break;
        }

        case SCENE_STORY: {
            UpdateMusicStream(game->musHistoria);

            if (CheckUserAction()) {
                Game_ResetToScene(game, SCENE_GAMEPLAY);
                break;
            }

            if (game->storyContaTempo < 200) {
                game->storyContaTempo++;
            } else {
                game->storyContaTempo = 0;
                game->storyFrame++;
                if (game->storyFrame > 5) {
                    Game_ResetToScene(game, SCENE_GAMEPLAY);
                    break;
                }
            }

            if (game->storyFrame == 4 && !game->storyJaRugiu) {
                PlaySound(game->sndOnca);
                game->storyJaRugiu = true;
            }
            break;
        }

        case SCENE_GAMEPLAY: {
            UpdateMusicStream(game->musJogo);
            UpdateGameplay(game);
            break;
        }

        case SCENE_MORREU: {
            if (!game->morreuFalou) {
                PlaySound(game->sndFaleceu);
                game->morreuFalou = true;
            }

            game->morreuTimer++;
            if (game->morreuTimer >= 60) { // 2 segundos a 30 FPS
                Game_ResetToScene(game, SCENE_FINAL);
            }
            break;
        }

        case SCENE_FINAL: {
            UpdateMusicStream(game->musFuneral);

            if (CheckUserAction()) {
                Game_ResetToScene(game, SCENE_TITLE);
            }
            break;
        }
    }
}

void Game_Draw(Game *game) {
    BeginDrawing();

    switch (game->scene) {
        case SCENE_PRESENTS: {
            ClearBackground(BLACK);
            unsigned char r = (game->presentsR > 255.0f) ? 255 : (game->presentsR < 0.0f ? 0 : (unsigned char)game->presentsR);
            unsigned char g = (game->presentsG > 255.0f) ? 255 : (game->presentsG < 0.0f ? 0 : (unsigned char)game->presentsG);
            Color col = (Color){ r, g, 0, 255 };

            DrawMultilineCenteredText(
                game->font,
                "-WALISSON PEREIRA-\n&\n-IMERSÃO GAMEDEV JAVASCRIPT-\napresentam",
                SCREEN_WIDTH / 2.0f,
                SCREEN_HEIGHT / 2.0f,
                20.0f,
                2.0f,
                col
            );
            break;
        }

        case SCENE_TITLE: {
            ClearBackground(BLACK);

            // Cenário rolando
            Rectangle srcBg = { 0, 0, 192, 160 };
            Rectangle dstBg1 = { game->titleX1, 0, SCREEN_WIDTH, SCREEN_HEIGHT };
            Rectangle dstBg2 = { game->titleX2, 0, SCREEN_WIDTH, SCREEN_HEIGHT };
            DrawTexturePro(game->texTelaInicial, srcBg, dstBg1, (Vector2){0,0}, 0.0f, WHITE);
            DrawTexturePro(game->texTelaInicial, srcBg, dstBg2, (Vector2){0,0}, 0.0f, WHITE);

            if (game->titleContaTempo >= 30) {
                // Logo do título
                Rectangle srcLogo = { 192, 0, 192, 160 };
                Rectangle dstLogo = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT };
                DrawTexturePro(game->texTelaInicial, srcLogo, dstLogo, (Vector2){0,0}, 0.0f, WHITE);

                unsigned char r = (game->titleR > 255.0f) ? 255 : (game->titleR < 0.0f ? 0 : (unsigned char)game->titleR);
                unsigned char g = (game->titleG > 255.0f) ? 255 : (game->titleG < 0.0f ? 0 : (unsigned char)game->titleG);
                Color col = (Color){ r, g, 0, 255 };

                DrawMultilineCenteredText(
                    game->font,
                    "APERTE UMA TECLA\nCLIQUE NO MOUSE\nTOQUE NA TELA",
                    SCREEN_WIDTH / 2.0f,
                    SCREEN_HEIGHT - SCREEN_HEIGHT / 4.0f,
                    20.0f,
                    2.0f,
                    col
                );
            }
            break;
        }

        case SCENE_STORY: {
            ClearBackground(BLACK);

            if (game->storyFrame <= 5) {
                Rectangle src = { game->storyFrame * 192.0f, 0, 192, 160 };
                Rectangle dst = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT };
                DrawTexturePro(game->texTelaHistoria, src, dst, (Vector2){0,0}, 0.0f, WHITE);

                DrawMultilineCenteredText(
                    game->font,
                    storyTexts[game->storyFrame],
                    SCREEN_WIDTH / 2.0f,
                    SCREEN_HEIGHT - SCREEN_HEIGHT / 4.0f,
                    20.0f,
                    2.0f,
                    (Color){ 255, 255, 0, 255 }
                );
            }
            break;
        }

        case SCENE_GAMEPLAY: {
            if (game->gameOver) {
                ClearBackground(BLACK);
            } else {
                ClearBackground(BLACK);

                // Cenários do fundo
                // 1. Céu Animado
                int frameIdx = game->ceu.sequencia[game->ceu.frameAtual];
                Rectangle srcCeu = { frameIdx * 192.0f, 0, 192, 160 };
                Rectangle dstCeu1 = { game->ceu.x1, 0, SCREEN_WIDTH + 10, SCREEN_HEIGHT };
                Rectangle dstCeu2 = { game->ceu.x2, 0, SCREEN_WIDTH + 10, SCREEN_HEIGHT };
                DrawTexturePro(game->texCeu, srcCeu, dstCeu1, (Vector2){0,0}, 0.0f, WHITE);
                DrawTexturePro(game->texCeu, srcCeu, dstCeu2, (Vector2){0,0}, 0.0f, WHITE);

                // 2. Cenário Atrás
                Rectangle srcStatic = { 0, 0, 192, 160 };
                Rectangle dstAtras1 = { game->cenarioAtras.x1, 0, SCREEN_WIDTH + 10, SCREEN_HEIGHT };
                Rectangle dstAtras2 = { game->cenarioAtras.x2, 0, SCREEN_WIDTH + 10, SCREEN_HEIGHT };
                DrawTexturePro(game->texAtras, srcStatic, dstAtras1, (Vector2){0,0}, 0.0f, WHITE);
                DrawTexturePro(game->texAtras, srcStatic, dstAtras2, (Vector2){0,0}, 0.0f, WHITE);

                // 3. Cenário Chão
                Rectangle dstChao1 = { game->cenarioChao.x1, 0, SCREEN_WIDTH + 10, SCREEN_HEIGHT };
                Rectangle dstChao2 = { game->cenarioChao.x2, 0, SCREEN_WIDTH + 10, SCREEN_HEIGHT };
                DrawTexturePro(game->texChao, srcStatic, dstChao1, (Vector2){0,0}, 0.0f, WHITE);
                DrawTexturePro(game->texChao, srcStatic, dstChao2, (Vector2){0,0}, 0.0f, WHITE);
            }

            // Onça
            Rectangle srcOnca = { game->onca.frameAtual * 32.0f, 0, 32, 32 };
            Rectangle dstOnca = { game->onca.x, game->onca.y, game->onca.largura, game->onca.altura };
            DrawTexturePro(game->texOnca, srcOnca, dstOnca, (Vector2){0,0}, 0.0f, WHITE);

            // Inimigo atual
            Inimigo *cur = &game->inimigos[game->inimigoAtualIndex];
            if (cur->type == ENEMY_MACACO) {
                DrawLineEx(
                    (Vector2){ cur->x - cur->largura, 0 },
                    (Vector2){ cur->x + cur->largura / 2.0f, cur->y + cur->altura + cur->altura / 4.0f },
                    3.0f,
                    (Color){ 0, 55, 0, 255 }
                );
            }

            Rectangle srcInimigo = {
                cur->frameAtual * (float)cur->larguraSprite,
                0,
                (float)cur->larguraSprite,
                (float)cur->alturaSprite
            };
            Rectangle dstInimigo = { cur->x, cur->y, cur->largura, cur->altura };
            DrawTexturePro(cur->texture, srcInimigo, dstInimigo, (Vector2){0,0}, 0.0f, WHITE);

            // Herói
            if (game->heroi.visivel) {
                Rectangle srcHero = { game->heroi.frameAtual * 32.0f, 0, 32, 32 };
                Rectangle dstHero = { game->heroi.x, game->heroi.y, game->heroi.largura, game->heroi.altura };
                DrawTexturePro(game->texHeroi, srcHero, dstHero, (Vector2){0,0}, 0.0f, WHITE);
            }

            // Cenários da frente (se não for game over)
            if (!game->gameOver) {
                Rectangle srcStatic = { 0, 0, 192, 160 };
                Rectangle dstFrente1 = { game->cenarioFrente.x1, 0, SCREEN_WIDTH + 10, SCREEN_HEIGHT };
                Rectangle dstFrente2 = { game->cenarioFrente.x2, 0, SCREEN_WIDTH + 10, SCREEN_HEIGHT };
                DrawTexturePro(game->texFrente, srcStatic, dstFrente1, (Vector2){0,0}, 0.0f, WHITE);
                DrawTexturePro(game->texFrente, srcStatic, dstFrente2, (Vector2){0,0}, 0.0f, WHITE);

                if (game->chuva.ativo) {
                    Rectangle srcChuva = { game->chuva.frameAtual * 192.0f, 0, 192, 160 };
                    Rectangle dstChuva1 = { game->chuva.x1, 0, SCREEN_WIDTH + 10, SCREEN_HEIGHT };
                    Rectangle dstChuva2 = { game->chuva.x2, 0, SCREEN_WIDTH + 10, SCREEN_HEIGHT };
                    DrawTexturePro(game->texChuva, srcChuva, dstChuva1, (Vector2){0,0}, 0.0f, WHITE);
                    DrawTexturePro(game->texChuva, srcChuva, dstChuva2, (Vector2){0,0}, 0.0f, WHITE);
                }
            }

            // Barras pretas nostálgicas (old school / retro)
            DrawRectangle(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT / 8, BLACK);
            DrawRectangle(0, SCREEN_HEIGHT - SCREEN_HEIGHT / 8, SCREEN_WIDTH, SCREEN_HEIGHT / 8, BLACK);

            // Vidas (quadrados brancos)
            for (int i = 0; i < game->vidas; i++) {
                DrawRectangle(20 + i * 40, 20, 30, 30, WHITE);
            }

            // Pontuação
            char scoreStr[32];
            snprintf(scoreStr, sizeof(scoreStr), "%d", (int)game->pontuacao);
            Vector2 scoreSize = MeasureTextEx(game->font, scoreStr, 30.0f, 2.0f);
            DrawTextEx(game->font, scoreStr, (Vector2){ SCREEN_WIDTH - 20 - scoreSize.x, 20 }, 30.0f, 2.0f, WHITE);

            // Efeito de escuridão da fase
            if (game->escuridao > 0) {
                DrawRectangle(
                    0,
                    SCREEN_HEIGHT / 8,
                    SCREEN_WIDTH,
                    SCREEN_HEIGHT - SCREEN_HEIGHT / 8,
                    (Color){ 0, 0, 0, (unsigned char)game->escuridao }
                );
            }
            break;
        }

        case SCENE_MORREU: {
            ClearBackground(BLACK);
            Rectangle src = { 0, 0, 192, 160 };
            Rectangle dst = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT };
            DrawTexturePro(game->texTelaMorreu, src, dst, (Vector2){0,0}, 0.0f, WHITE);
            break;
        }

        case SCENE_FINAL: {
            ClearBackground(BLACK);
            Rectangle src = { 0, 0, 192, 160 };
            Rectangle dst = { 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT };
            DrawTexturePro(game->texTelaFinal, src, dst, (Vector2){0,0}, 0.0f, WHITE);

            char finalMsg[256];
            snprintf(
                finalMsg,
                sizeof(finalMsg),
                "SE O JOÃOZINHO ESTUDASSE\nNA ALURA, NADA DISSO\nTERIA ACONTECIDO.\nPONTUAÇÃO: %d",
                game->pontuacaoFinal
            );

            DrawMultilineCenteredText(
                game->font,
                finalMsg,
                SCREEN_WIDTH / 2.0f,
                SCREEN_HEIGHT - SCREEN_HEIGHT / 4.0f,
                20.0f,
                2.0f,
                (Color){ 255, 255, 0, 255 }
            );
            break;
        }
    }

    EndDrawing();
}

void Game_Unload(Game *game) {
    UnloadFont(game->font);

    UnloadTexture(game->texHeroi);
    UnloadTexture(game->texOnca);
    UnloadTexture(game->texTronco1);
    UnloadTexture(game->texTronco2);
    UnloadTexture(game->texJavali);
    UnloadTexture(game->texCobraRastejante);
    UnloadTexture(game->texUrubu);
    UnloadTexture(game->texMacaco);
    UnloadTexture(game->texCobraBote);
    UnloadTexture(game->texPlantaCarnivora);
    UnloadTexture(game->texPoca);
    UnloadTexture(game->texRoda);
    UnloadTexture(game->texPowerUp);
    UnloadTexture(game->texCeu);
    UnloadTexture(game->texAtras);
    UnloadTexture(game->texChao);
    UnloadTexture(game->texFrente);
    UnloadTexture(game->texChuva);
    UnloadTexture(game->texTelaInicial);
    UnloadTexture(game->texTelaHistoria);
    UnloadTexture(game->texTelaFinal);
    UnloadTexture(game->texTelaMorreu);

    UnloadSound(game->sndPulo);
    UnloadSound(game->sndBatida);
    UnloadSound(game->sndEscorrego);
    UnloadSound(game->sndPowerUp);
    UnloadSound(game->sndMorte);
    UnloadSound(game->sndOnca);
    UnloadSound(game->sndFaleceu);

    UnloadMusicStream(game->musJogo);
    UnloadMusicStream(game->musTitulo);
    UnloadMusicStream(game->musHistoria);
    UnloadMusicStream(game->musFuneral);
}
