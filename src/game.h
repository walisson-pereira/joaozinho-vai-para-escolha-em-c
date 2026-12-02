#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "collision.h"
#include <stdbool.h>

#define SCREEN_WIDTH 576
#define SCREEN_HEIGHT 480
#define TARGET_FPS 30

typedef enum {
    SCENE_PRESENTS,
    SCENE_TITLE,
    SCENE_STORY,
    SCENE_GAMEPLAY,
    SCENE_MORREU,
    SCENE_FINAL
} GameScene;

typedef enum {
    HERO_CORRENDO,
    HERO_PULANDO,
    HERO_ESCORREGANDO,
    HERO_MORRENDO
} HeroState;

typedef struct {
    float x, y;
    float xInicial, yInicial;
    float largura, altura;
    int larguraSprite, alturaSprite;
    HeroState estado;
    bool invencivel;
    int invencivelTimer;
    bool visivel;
    bool vivo;
    bool escorregando;

    int indiceAtual;
    int frameAtual;

    int contaPulo;
    int puloMaximo;
    float velocidadeDoPulo;
    float gravidade;

    float velocidadeDoAtraso;
    float velocidadeRelativa;
    int atrasoMaximo;
    int contaAtraso;
} Heroi;

typedef struct {
    float x, y;
    float xInicial, yInicial;
    float largura, altura;
    int larguraSprite, alturaSprite;
    bool parada;
    int frameAtual;
    int frameInicial, frameFinal;
    float velocidadeDoPulo;
    float gravidade;
    int puloMaximo;
    int contaPulo;
    float velocidadeDoAtraso;
    float velocidadeRelativa;
    int atrasoMaximo;
    int contaAtraso;
} Onca;

typedef enum {
    ENEMY_TRONCO1 = 0,
    ENEMY_TRONCO2 = 1,
    ENEMY_JAVALI = 2,
    ENEMY_COBRA_RASTEJANTE = 3,
    ENEMY_URUBU = 4,
    ENEMY_MACACO = 5,
    ENEMY_COBRA_BOTE = 6,
    ENEMY_PLANTA_CARNIVORA = 7,
    ENEMY_POCA = 8,
    ENEMY_RODA = 9,
    ENEMY_POWERUP = 10,
    ENEMY_TOTAL_COUNT = 11
} EnemyType;

typedef struct {
    EnemyType type;
    Texture2D texture;
    float x, y;
    float xInicial, yInicial;
    float largura, altura;
    int larguraSprite, alturaSprite;
    int totalDeFrames;
    int frameAtual;
    int frameInicial, frameFinal;
    float velocidade;
    bool emMovimento;
    bool machuca;
    bool voando;
    bool saltitante;
    bool deslizante;
    bool souPowerUp;
    int tipoPowerUp; // 0: banana, 1: macã, 2: melancia

    int contaPulo;
    int puloMaximo;
    float velocidadeDoPulo;
    float forcaDoPulo;
    float gravidade;

    int contaPasso; // Para animacão lenta da planta carnívora
} Inimigo;

typedef struct {
    float x1, x2;
    float velocidade;
    bool trovoada;
    int sequencia[32];
    int sequenciaLen;
    int frameAtual;
    int contaTempo;
    int momentoMudanca;
} CenarioCeu;

typedef struct {
    float x1, x2;
    float velocidade;
} CenarioCamada;

typedef struct {
    float x1, x2;
    float velocidade;
    int frameAtual;
    bool ativo;
} Chuva;

typedef struct {
    GameScene scene;
    Font font;

    // Texturas
    Texture2D texHeroi;
    Texture2D texOnca;
    Texture2D texTronco1;
    Texture2D texTronco2;
    Texture2D texJavali;
    Texture2D texCobraRastejante;
    Texture2D texUrubu;
    Texture2D texMacaco;
    Texture2D texCobraBote;
    Texture2D texPlantaCarnivora;
    Texture2D texPoca;
    Texture2D texRoda;
    Texture2D texPowerUp;
    Texture2D texCeu;
    Texture2D texAtras;
    Texture2D texChao;
    Texture2D texFrente;
    Texture2D texChuva;
    Texture2D texTelaInicial;
    Texture2D texTelaHistoria;
    Texture2D texTelaFinal;
    Texture2D texTelaMorreu;

    // Sons e Músicas
    Sound sndPulo;
    Sound sndBatida;
    Sound sndEscorrego;
    Sound sndPowerUp;
    Sound sndMorte;
    Sound sndOnca;
    Sound sndFaleceu;
    Music musJogo;
    Music musTitulo;
    Music musHistoria;
    Music musFuneral;

    // Estado da Tela Presents
    float presentsR, presentsG, presentsB;
    bool presentsAumenta;
    bool presentsTocouSom;

    // Estado da Tela Inicial
    float titleX1, titleX2;
    int titleContaTempo;
    int titleApertou;
    float titleR, titleG;
    bool titleAumenta;

    // Estado da Tela História
    int storyFrame;
    int storyContaTempo;
    bool storyJaRugiu;

    // Estado do Jogo
    Heroi heroi;
    Onca onca;
    Inimigo inimigos[ENEMY_TOTAL_COUNT];
    int inimigoAtualIndex;
    bool estavaColidindo;

    CenarioCeu ceu;
    CenarioCamada cenarioAtras;
    CenarioCamada cenarioChao;
    CenarioCamada cenarioFrente;
    Chuva chuva;

    int vidas;
    float pontuacao;
    int fase;
    bool fasesAtivadas[5];
    float velocidadeBase;
    int escuridao;
    int contaTempoFase4;
    bool horaDoPowerUp;
    int totalDePowerUp;
    bool gameOver;

    // Estado da Tela Morreu
    int morreuTimer;
    bool morreuFalou;

    // Pontuação final
    int pontuacaoFinal;
} Game;

void Game_Init(Game *game);
void Game_ResetToScene(Game *game, GameScene scene);
void Game_StartGameplay(Game *game);
void Game_Update(Game *game);
void Game_Draw(Game *game);
void Game_Unload(Game *game);

#endif // GAME_H
