# Joãozinho vai para a escola (Versão C + Raylib)

Reimplementação completa e fiel do jogo **"Joãozinho vai para a escola"** (originalmente desenvolvido em JavaScript com p5.js) utilizando a linguagem **C** e a biblioteca multimídia **Raylib**.

---

## 📖 Sinopse

Joãozinho estava indo para a escola presencial. No caminho pela floresta, o seu carro quebra e perde uma roda. Ele decide continuar o caminho a pé cortando caminho pela mata, mas uma onça-pintada o avista e inicia uma perseguição feroz. O jogador deve desviar de troncos, animais selvagens e poças d'água para sobreviver!

---

## 🎮 Controles

Inspirado nos clássicos estilo *one-button* e no clássico *Pitfall* do Atari 2600:
- **Pulo / Pulo Duplo / Ações nos Menus:**
  - Qualquer tecla do teclado (por exemplo: `Espaço`, `Seta para Cima`, `Enter`).
  - Botão esquerdo do mouse.

---

## 🛠️ Requisitos e Compilação

### Requisitos:
- Compilador C (`gcc` ou `clang`)
- `make`
- Biblioteca **Raylib 5.5** (os cabeçalhos necessários já estão inclusos na pasta `include/`)

### Como compilar:
```bash
make
```

### Como executar:
```bash
./joaozinho
# ou diretamente via Make:
make run
```

### Para limpar os binários compilados:
```bash
make clean
```

---

## 🕹️ Funcionalidades e Mecânicas Implementadas

1. **Estrutura de Cenas Completa:**
   - **Tela Presents:** Animação de fade-in e fade-out com o letreiro de apresentação e efeito sonoro.
   - **Tela de Título:** Cenário animado em parallax com a logo e texto piscante solicitando ação do jogador, com música de introdução em loop.
   - **Tela de História:** Apresentação em 6 quadros sequenciais da trama com textos originais e o rugido da onça.
   - **Tela de Jogo (Gameplay):** A corrida sem fim com todos os sistemas ativos.
   - **Tela Faleceu:** Interlúdio após a morte do personagem com voz e imagem temática.
   - **Tela Final:** Letreiro final com pontuação alcançada e música temática (Coffin Dance), permitindo reiniciar a partida imediatamente com um clique/tecla.

2. **Herói (Joãozinho):**
   - Animações completas: correndo, pulando, escorregando e morrendo.
   - Pulo duplo fluido com física de gravidade precisa.
   - Escorregão em poças d'água com atraso horizontal.
   - Efeito visual de invencibilidade piscante ao sofrer dano ou pegar power-up.
   - Animação de ascensão ao céu após ser derrotado.

3. **Perseguição da Onça-Pintada:**
   - Corre continuamente atrás do herói.
   - Pula obstáculos terrestres para não colidir.
   - Recua ao detectar obstáculos suspensos (como a roda saltitante).
   - Se o herói escorregar na poça e a onça o alcançar, é derrota imediata!

4. **10 Inimigos e Obstáculos Diferentes + Power-Ups:**
   - **Tronco Rolando (Deitado)**
   - **Tronco em Pé**
   - **Javali Selvagem**
   - **Cobra Rastejante**
   - **Urubu Voando**
   - **Macaco no Cipó** (com desenho dinâmico do cipó)
   - **Cobra Pronta para o Bote**
   - **Planta Carnívora** (com cadência de animação ajustada)
   - **Poça d'Água** (faz o jogador escorregar e atrasar)
   - **Roda Saltitante** (física saltitante com gravidade)
   - **Power-Ups (Frutas):** Banana, Maçã e Melancia gerados aleatoriamente, concedendo vida extra e invencibilidade temporária.

5. **Progressão Dinâmica de Fases e Dificuldade:**
   - **Nível 1 (0 a 99 pontos):** Obstáculos iniciais (tronco rolando e em pé). Velocidade base 10.
   - **Nível 2 (100 a 199 pontos):** Adiciona javali, cobra e urubu. Surge o primeiro power-up.
   - **Nível 3 (200 a 399 pontos):** Adiciona macaco, cobra de bote e planta carnívora. O céu escurece.
   - **Nível 4 (400 a 799 pontos):** Adiciona poça d'água e roda perdida. O cenário entra em tempestade com raios e chuva torrencial.
   - **Nível 5 (800+ pontos):** Todos os obstáculos ativos. Aceleração periódica progressiva.

6. **Áudio e Efeitos Visuais:**
   - Músicas de fundo completas para menu, história, gameplay e tela final.
   - Efeitos sonoros para pulo, impacto, deslize, rugido da onça, power-up e morte.
   - Iluminação ambiente retro: barras pretas estilo Atari/Pitfall e escurecimento gradual da tela por fase.
   - Sistema de colisão poligonal com detecção precisa (*Separating Axis / Ray Casting / Edge Intersection* equivalente ao `p5.collide2d`).
